"""Shared helpers: linker-map symbols and reading a running 32-bit game's memory.

Used by the other scripts; also handy for one-off probes:

    from memlib import Map, Process
    m = Map(r"build32\\carpocalypse2.map")
    p = Process(pid)
    head = p.u32(p.addr(m.sym("_gList_collision_infos")))

Addresses in the map assume the preferred base 0x400000; the exe is ASLR-relocated,
so always go through Process.addr() (static map address -> live address) and
Process.static() (live address -> map address).
"""
import bisect
import ctypes
import ctypes.wintypes as wt
import re
import struct

PREFERRED_BASE = 0x400000

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
k32.OpenProcess.restype = wt.HANDLE
k32.OpenThread.restype = wt.HANDLE
k32.CreateToolhelp32Snapshot.restype = wt.HANDLE
for _name in ("Module32First", "Module32Next", "Thread32First", "Thread32Next"):
    getattr(k32, _name).argtypes = [wt.HANDLE, ctypes.c_void_p]


class Map:
    """Symbols from an MSVC /MAP file (the 'Publics by Value' table)."""

    def __init__(self, path):
        self.by_addr = []
        self.by_name = {}
        line_re = re.compile(r"\s*([0-9a-f]{4}):[0-9a-f]+\s+(\S+)\s+([0-9a-f]{8})\s+(f?)", re.I)
        for line in open(path, encoding="latin-1"):
            m = line_re.match(line)
            if not m:
                continue
            addr = int(m.group(3), 16)
            name = m.group(2)
            self.by_name.setdefault(name, addr)
            if m.group(1) == "0001":  # code section
                self.by_addr.append((addr, name))
        self.by_addr.sort()
        self._keys = [a for a, _ in self.by_addr]
        self.text_lo = self._keys[0] if self._keys else 0
        self.text_hi = (self._keys[-1] + 0x10000) if self._keys else 0

    def sym(self, name):
        """Static address of a symbol. Accepts 'gFoo' or '_gFoo'."""
        for candidate in (name, "_" + name):
            if candidate in self.by_name:
                return self.by_name[candidate]
        raise KeyError(name)

    def lookup(self, static_addr):
        """'Function+0xoff' for a static code address, or None outside the exe's code."""
        if not (self.text_lo <= static_addr < self.text_hi):
            return None
        i = bisect.bisect_right(self._keys, static_addr) - 1
        if i < 0:
            return None
        addr, name = self.by_addr[i]
        return "%s+0x%x" % (name, static_addr - addr)


class MODULEENTRY32(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("th32ModuleID", wt.DWORD), ("th32ProcessID", wt.DWORD),
                ("GlblcntUsage", wt.DWORD), ("ProccntUsage", wt.DWORD), ("modBaseAddr", ctypes.c_void_p),
                ("modBaseSize", wt.DWORD), ("hModule", wt.HMODULE), ("szModule", ctypes.c_char * 256),
                ("szExePath", ctypes.c_char * 260)]


class THREADENTRY32(ctypes.Structure):
    _fields_ = [("dwSize", wt.DWORD), ("cntUsage", wt.DWORD), ("th32ThreadID", wt.DWORD),
                ("th32OwnerProcessID", wt.DWORD), ("tpBasePri", wt.LONG), ("tpDeltaPri", wt.LONG),
                ("dwFlags", wt.DWORD)]


def module_base(pid, module_name=b"carpocalypse2.exe"):
    snap = k32.CreateToolhelp32Snapshot(0x8 | 0x10, pid)  # 32-bit modules of a WOW64 process too
    me = MODULEENTRY32()
    me.dwSize = ctypes.sizeof(me)
    ok = k32.Module32First(snap, ctypes.byref(me))
    base = None
    while ok:
        if me.szModule.lower() == module_name.lower():
            base = me.modBaseAddr
        ok = k32.Module32Next(snap, ctypes.byref(me))
    k32.CloseHandle(snap)
    if base is None:
        raise RuntimeError("module %s not found in pid %d" % (module_name, pid))
    return base


def thread_ids(pid):
    snap = k32.CreateToolhelp32Snapshot(0x4, 0)
    te = THREADENTRY32()
    te.dwSize = ctypes.sizeof(te)
    ids = []
    ok = k32.Thread32First(snap, ctypes.byref(te))
    while ok:
        if te.th32OwnerProcessID == pid:
            ids.append(te.th32ThreadID)
        ok = k32.Thread32Next(snap, ctypes.byref(te))
    k32.CloseHandle(snap)
    return ids


class Process:
    """Read-only view of a running 32-bit process."""

    def __init__(self, pid, module_name=b"carpocalypse2.exe"):
        self.pid = pid
        self.base = module_base(pid, module_name)
        self.delta = self.base - PREFERRED_BASE
        self.handle = k32.OpenProcess(0x0410, False, pid)  # QUERY_INFORMATION | VM_READ
        if not self.handle:
            raise RuntimeError("OpenProcess failed: %d" % ctypes.get_last_error())

    def addr(self, static_addr):
        return static_addr + self.delta

    def static(self, live_addr):
        return live_addr - self.delta

    def read(self, addr, size):
        buf = ctypes.create_string_buffer(size)
        got = ctypes.c_size_t()
        if not k32.ReadProcessMemory(self.handle, ctypes.c_void_p(addr), buf, size, ctypes.byref(got)):
            return None
        return buf.raw[:got.value]

    def u8(self, addr):
        b = self.read(addr, 1)
        return b[0] if b else None

    def u32(self, addr):
        b = self.read(addr, 4)
        return struct.unpack("<I", b)[0] if b else None

    def i32(self, addr):
        b = self.read(addr, 4)
        return struct.unpack("<i", b)[0] if b else None

    def f32(self, addr):
        b = self.read(addr, 4)
        return struct.unpack("<f", b)[0] if b else None

    def cstr(self, addr, limit=64):
        if not addr:
            return ""
        b = self.read(addr, limit) or b""
        return b.split(b"\0")[0].decode("latin-1")


# WOW64_CONTEXT field offsets (x86 CONTEXT as seen from a 64-bit debugger)
WOW64_CONTEXT_SIZE = 716
WOW64_CONTEXT_FULL = 0x10007
CTX_REGS = 156   # edi esi ebx edx ecx eax ebp eip (8 dwords)
CTX_ESP = 196


def thread_context(thread_handle):
    """(regs dict) of a suspended/stopped 32-bit thread."""
    ctx = ctypes.create_string_buffer(WOW64_CONTEXT_SIZE)
    struct.pack_into("<I", ctx, 0, WOW64_CONTEXT_FULL)
    if not k32.Wow64GetThreadContext(thread_handle, ctx):
        return None
    edi, esi, ebx, edx, ecx, eax, ebp, eip = struct.unpack_from("<8I", ctx.raw, CTX_REGS)
    esp, = struct.unpack_from("<I", ctx.raw, CTX_ESP)
    return dict(eax=eax, ebx=ebx, ecx=ecx, edx=edx, esi=esi, edi=edi, ebp=ebp, esp=esp, eip=eip)


def stack_candidates(read, esp, sym_of_live, limit=30, span=0x2000):
    """Return-address candidates: dwords on the stack that land in the exe's code.
    Heuristic (no frame pointers in release builds), so expect a few stale entries."""
    data = read(esp, span) or b""
    out = []
    for off in range(0, len(data) - 3, 4):
        v, = struct.unpack_from("<I", data, off)
        s = sym_of_live(v)
        if s:
            out.append((off, v, s))
            if len(out) >= limit:
                break
    return out
