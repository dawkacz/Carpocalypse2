"""Run the 32-bit game under the Windows debug API and report where it crashes.

    python crashdbg.py build32\\carpocalypse2.exe --map build32\\carpocalypse2.map
    python crashdbg.py ... --first-chance           # stop on the first AV, even if it would be handled
    python crashdbg.py ... --env C2_WHEEL_DEBUG=1  # extra environment for the game
    python crashdbg.py ... --args "tool.exe 50"     # full command line (argv[0] included)

Prints the faulting instruction as Function+offset, the registers, and return-address
candidates from the stack. Waits indefinitely, so run it in the background while the user
plays. Note: the game runs slower and window focus behaves as usual; if the user closes
the game, it reports 'process exited'.
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from memlib import Map, k32, thread_context, stack_candidates, PREFERRED_BASE  # noqa: E402

DBG_CONTINUE = 0x00010002
DBG_EXCEPTION_NOT_HANDLED = 0x80010001
BENIGN = (0x80000003, 0x4000001F, 0x4000001E, 0x80000004, 0x406D1388)  # breakpoints, single step, thread names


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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("exe")
    ap.add_argument("--map", required=True)
    ap.add_argument("--cwd", help="working directory (default: the exe's folder)")
    ap.add_argument("--args", help="full command line, argv[0] included")
    ap.add_argument("--env", action="append", default=[], help="NAME=VALUE, repeatable")
    ap.add_argument("--first-chance", action="store_true", help="report the first access violation even if handled")
    a = ap.parse_args()

    exe = os.path.abspath(a.exe)
    cwd = os.path.abspath(a.cwd) if a.cwd else os.path.dirname(exe)
    m = Map(a.map)
    for kv in a.env:
        k, _, v = kv.partition("=")
        os.environ[k] = v  # inherited by the child

    si = STARTUPINFO()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()
    if not k32.CreateProcessW(exe, a.args, None, None, False, 0x2, None, cwd, ctypes.byref(si), ctypes.byref(pi)):
        sys.exit("CreateProcess failed: %d" % ctypes.get_last_error())

    delta = 0
    ev = ctypes.create_string_buffer(256)  # DEBUG_EVENT (x64 layout)
    while True:
        if not k32.WaitForDebugEvent(ev, 0xFFFFFFFF):
            print("WaitForDebugEvent failed")
            break
        code, pid, tid = struct.unpack_from("<III", ev.raw, 0)
        cont = DBG_CONTINUE
        if code == 3:  # CREATE_PROCESS: lpBaseOfImage tells us the ASLR shift
            base, = struct.unpack_from("<Q", ev.raw, 40)
            delta = base - PREFERRED_BASE
            print("image base 0x%x" % base, flush=True)
        elif code == 1:  # EXCEPTION
            exc_code, = struct.unpack_from("<I", ev.raw, 16)
            exc_addr, = struct.unpack_from("<Q", ev.raw, 32)
            first, = struct.unpack_from("<I", ev.raw, 16 + 152)
            in_exe = m.lookup(exc_addr - delta) is not None
            report = exc_code not in BENIGN and (first == 0 or (a.first_chance and in_exe))
            if report and exc_code in (0xC0000005, 0xC0000094, 0xC0000096, 0xC00000FD, 0xC0000409):
                h = k32.OpenThread(0x1FFFFF, False, tid)
                regs = thread_context(h) or {}
                where = m.lookup(exc_addr - delta) or "outside exe (0x%x)" % exc_addr
                print("EXCEPTION 0x%08x at %s (first chance=%d)" % (exc_code, where, first))
                print("  " + " ".join("%s=%08x" % (r, regs[r]) for r in
                                      ("eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp") if r in regs))

                def read(addr, size):
                    buf = ctypes.create_string_buffer(size)
                    got = ctypes.c_size_t()
                    k32.ReadProcessMemory(pi.hProcess, ctypes.c_void_p(addr), buf, size, ctypes.byref(got))
                    return buf.raw[:got.value]
                print("  stack (return-address candidates, nearest first):")
                for off, v, s in stack_candidates(read, regs.get("esp", 0), lambda x: m.lookup(x - delta)):
                    print("    [esp+0x%04x] %s" % (off, s))
                sys.stdout.flush()
                k32.TerminateProcess(pi.hProcess, 1)
                break
            if exc_code not in BENIGN:
                cont = DBG_EXCEPTION_NOT_HANDLED
        elif code == 5:  # EXIT_PROCESS
            print("process exited", flush=True)
            break
        k32.ContinueDebugEvent(pid, tid, cont)


if __name__ == "__main__":
    main()
