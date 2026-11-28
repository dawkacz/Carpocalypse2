"""Run the 64-bit game (build64) under the Windows debug API and report where it crashes.

    python crashdbg64.py build64\\carpocalypse2.exe --map build64\\carpocalypse2.map
    python crashdbg64.py ... --env NAME=VALUE

The x64 counterpart of crashdbg.py: prints the faulting instruction as Function+offset (from the
MSVC x64 .map), RIP/RSP and the main integer registers, and return-address candidates found on the
stack (every qword that points into the exe's code). Waits until the game crashes or exits.
"""
import argparse
import bisect
import ctypes
import ctypes.wintypes as wt
import os
import re
import struct
import sys

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.OpenThread.restype = wt.HANDLE
k32.GetThreadContext.argtypes = [wt.HANDLE, ctypes.c_void_p]

DBG_CONTINUE = 0x00010002
DBG_EXCEPTION_NOT_HANDLED = 0x80010001
BENIGN = (0x80000003, 0x4000001F, 0x4000001E, 0x80000004, 0x406D1388)
PREFERRED_BASE = 0x140000000


class Map64:
    """MSVC x64 .map: 'sect:off  name  0000000140001000 f  obj'."""

    def __init__(self, path):
        syms = []
        for line in open(path, errors="ignore"):
            m = re.match(r"\s*\w{4}:\w+\s+(\S+)\s+([0-9a-fA-F]{16})\s+(\S*)\s*(\S+)?", line)
            if m:
                syms.append((int(m.group(2), 16) - PREFERRED_BASE, m.group(1)))
        syms.sort()
        self.rvas = [s[0] for s in syms]
        self.names = [s[1] for s in syms]
        self.end = self.rvas[-1] + 0x10000 if syms else 0

    def lookup(self, rva):
        if rva < 0x1000 or rva > self.end:
            return None
        i = bisect.bisect_right(self.rvas, rva) - 1
        return None if i < 0 else "%s+0x%x" % (self.names[i], rva - self.rvas[i])


class STARTUPINFO(ctypes.Structure):
    _fields_ = [("cb", wt.DWORD), ("lpReserved", wt.LPWSTR), ("lpDesktop", wt.LPWSTR), ("lpTitle", wt.LPWSTR),
                ("dwX", wt.DWORD), ("dwY", wt.DWORD), ("dwXSize", wt.DWORD), ("dwYSize", wt.DWORD),
                ("dwXCountChars", wt.DWORD), ("dwYCountChars", wt.DWORD), ("dwFillAttribute", wt.DWORD),
                ("dwFlags", wt.DWORD), ("wShowWindow", wt.WORD), ("cbReserved2", wt.WORD),
                ("lpReserved2", ctypes.c_void_p), ("hStdInput", wt.HANDLE), ("hStdOutput", wt.HANDLE),
                ("hStdError", wt.HANDLE)]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [("hProcess", wt.HANDLE), ("hThread", wt.HANDLE), ("dwProcessId", wt.DWORD),
                ("dwThreadId", wt.DWORD)]


def context64(h):
    """x64 CONTEXT (1232 bytes, 16-aligned); CONTEXT_FULL = 0x10000B."""
    raw = ctypes.create_string_buffer(1232 + 16)
    addr = (ctypes.addressof(raw) + 15) & ~15
    off = addr - ctypes.addressof(raw)
    struct.pack_into("<I", raw, off + 0x30, 0x10000B)
    if not k32.GetThreadContext(h, ctypes.c_void_p(addr)):
        return {}
    names = ["rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"]
    regs = dict(zip(names, struct.unpack_from("<16Q", raw, off + 0x78)))
    regs["rip"], = struct.unpack_from("<Q", raw, off + 0xF8)
    return regs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("exe")
    ap.add_argument("--map", required=True)
    ap.add_argument("--env", action="append", default=[], help="NAME=VALUE, repeatable")
    a = ap.parse_args()
    exe = os.path.abspath(a.exe)
    m = Map64(a.map)
    for kv in a.env:
        k, _, v = kv.partition("=")
        os.environ[k] = v
    si = STARTUPINFO()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()
    if not k32.CreateProcessW(exe, None, None, None, False, 0x2, None, os.path.dirname(exe), ctypes.byref(si), ctypes.byref(pi)):
        sys.exit("CreateProcess failed: %d" % ctypes.get_last_error())
    base = PREFERRED_BASE
    ev = ctypes.create_string_buffer(256)
    while True:
        if not k32.WaitForDebugEvent(ev, 0xFFFFFFFF):
            print("WaitForDebugEvent failed")
            break
        code, pid, tid = struct.unpack_from("<III", ev.raw, 0)
        cont = DBG_CONTINUE
        if code == 3:
            base, = struct.unpack_from("<Q", ev.raw, 40)
            print("image base 0x%x" % base, flush=True)
        elif code == 1:
            exc_code, = struct.unpack_from("<I", ev.raw, 16)
            exc_addr, = struct.unpack_from("<Q", ev.raw, 32)
            first, = struct.unpack_from("<I", ev.raw, 16 + 152)
            if exc_code not in BENIGN and first == 0:
                h = k32.OpenThread(0x1FFFFF, False, tid)
                regs = context64(h)
                where = m.lookup(exc_addr - base) or "outside exe (0x%x)" % exc_addr
                print("EXCEPTION 0x%08x at %s" % (exc_code, where))
                print("  " + " ".join("%s=%016x" % (r, regs[r]) for r in
                                      ("rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rbp", "rsp", "r8", "r9") if r in regs))
                buf = ctypes.create_string_buffer(0x2000)
                got = ctypes.c_size_t()
                k32.ReadProcessMemory(pi.hProcess, ctypes.c_void_p(regs.get("rsp", 0)), buf, 0x2000, ctypes.byref(got))
                print("  stack (return-address candidates, nearest first):")
                shown = 0
                for off in range(0, got.value - 7, 8):
                    v, = struct.unpack_from("<Q", buf.raw, off)
                    s = m.lookup(v - base) if base <= v < base + m.end else None
                    if s:
                        print("    [rsp+0x%04x] %s" % (off, s))
                        shown += 1
                        if shown >= 24:
                            break
                sys.stdout.flush()
                k32.TerminateProcess(pi.hProcess, 1)
                break
            if exc_code not in BENIGN:
                cont = DBG_EXCEPTION_NOT_HANDLED
        elif code == 5:
            print("process exited", flush=True)
            break
        k32.ContinueDebugEvent(pid, tid, cont)


if __name__ == "__main__":
    main()
