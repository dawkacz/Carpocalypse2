"""Pull the original asm of ported functions out of a source file into a compilable .c file.

    python asm_extract.py src\\original\\game\\physics.c FUN_004c3b60 FUN_004c4850 -o asm_solver.c
    python asm_extract.py src\\original\\game\\network.c ReceivedMessage --mode listing -o rm_listing.c

The original assembly of a function (what the exact build compiles) is read from src/original/asm when the
source file includes it from there, or from an `#else __asm { ... }` block next to the C. It becomes `__declspec(naked) void ASM_<name>(void)`. Calls between the
extracted functions are renamed to ASM_* too, so the asm only ever calls asm.

--mode harness (default): data symbols the asm touches are declared `extern char g...[]` so the
  file links against the real native-build globals (c2_common.lib). Calls to functions you did
  not extract are reported: they will hit the native cdecl versions with fastcall register
  arguments, so either extract them too or make sure the call takes no register arguments.
  Symbols that only exist in the matching build (e.g. gTooManyLoopsText, gMatchData_*) fail to
  link: define them in your driver. With --closure every callee that has an asm body is pulled
  in, so only C-only callees remain; those need a fastcall->cdecl thunk named like the callee
  (see the SKILL.md section on shadow tests).

--mode listing: everything referenced is declared, nothing needs to link. Compile it with
  /FAc to get exact byte offsets for the asm (the matching asm assembles to the original
  bytes), e.g. to find where jump-table targets or raw `_emit 0xe8` calls land:
  python ../carpocalypse2-runtime-debugging/scripts/listing.py . rm_listing.c ASM_ReceivedMessage 0x2c4 --plain
  Original address = function address + listing offset.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "..", "scripts"))
from extract_asm import joined_source  # noqa: E402

SKIP_CALLS = {"_ftol", "_CIsqrt", "_CIfmod", "_CIatan2"}
# CRT functions MSVC treats as intrinsics: inline asm may `call` them only after a real prototype and
# `#pragma function` (a `void floor(void);` declaration fails with C2420 on VS 2019).
INTRINSIC_DECLS = {
    "floor": "double __cdecl floor(double);",
    "memmove": "void* __cdecl memmove(void*, const void*, unsigned int);",
}
ORIG_ADDR = {}  # function name -> original address, from the `// FUNCTION: CARMA2_HW 0x...` marker
JUMP_TABLE = re.compile(r"^(\s*)jmp dword ptr \[(\w+)\*4 \+ (0x[0-9a-fA-F]+)\]\s*$")


JUMP_TABLES = []  # (table symbol, function, offset of the table inside it, original start, entries)


def relocate_jump_table(line, fn, prev_lines):
    """`jmp [reg*4 + 0x422fcc]` reads a table of ORIGINAL absolute addresses, stored as _emit bytes at
    the end of the function. Point the jmp at a relocated copy instead: same 7-byte encoding, so the
    byte layout (and with it the table's offset inside ASM_fn) is unchanged. ASM_RelocateJumpTables()
    fills the copies; call it once before running any ASM_ function."""
    m = JUMP_TABLE.match(line)
    if not m:
        return line
    ind, reg, table = m.group(1), m.group(2), int(m.group(3), 16)
    start = ORIG_ADDR.get(fn)
    count = None
    for prev in reversed(prev_lines[-10:]):
        c = re.match(r"\s*cmp %s, (0x[0-9a-fA-F]+|\d+)\s*$" % reg, prev)
        if c:
            count = int(c.group(1), 0) + 1
            break
    if start is None or count is None or not 0 <= table - start < 0x10000:
        print("warning: %s: jump table 0x%x not relocated (function address, entry count, or table "
              "position unknown); calling it will crash" % (fn, table), file=sys.stderr)
        return line
    sym = "JT_%s_%x" % (fn, table)
    JUMP_TABLES.append((sym, fn, table - start, start, count))
    return ind + "jmp dword ptr [%s*4 + %s]" % (reg, sym)


def jump_table_code():
    """ASM_RelocateJumpTables() returns how many tables did not hold addresses inside their function
    (i.e. the byte layout drifted from the original): a non-zero result means do not run the asm."""
    out = ["void* %s[%d];" % (sym, n) for sym, _, _, _, n in JUMP_TABLES]
    out.append("int ASM_RelocateJumpTables(void) {")
    out.append("    int i, bad = 0;")
    out.append("    unsigned* t;")
    for sym, fn, off, start, n in JUMP_TABLES:
        out.append("    t = (unsigned*)((char*)ASM_%s + 0x%x);" % (fn, off))
        out.append("    for (i = 0; i < %d; i++) {" % n)
        out.append("        if (t[i] - 0x%xu >= 0x%xu) { bad++; break; }" % (start, off))
        out.append("        %s[i] = (char*)ASM_%s + (t[i] - 0x%xu);" % (sym, fn, start))
        out.append("    }")
    out.append("    return bad;")
    out.append("}")
    return out


def load_globals(src_dir):
    """original address -> symbol, from `// GLOBAL: CARMA2_HW 0x...` markers in every .c file."""
    out = {}
    for name in os.listdir(src_dir):
        if not name.endswith(".c"):
            continue
        lines = open(os.path.join(src_dir, name), encoding="latin-1").read().split("\n")
        for i, line in enumerate(lines[:-1]):
            m = re.match(r"\s*// GLOBAL: CARMA2_HW (0x[0-9a-fA-F]+)", line)
            if m:
                d = re.search(r"\b(g\w+)\s*(\[|=|;)", lines[i + 1])
                if d:
                    out[int(m.group(1), 16)] = d.group(1)
    return out


USED_GLOBALS = set()  # symbols introduced by symbolize_globals; they need extern declarations
RAW_IMM = re.compile(r"(?<![\w$])0x([0-9a-fA-F]{6,8})\b")


def symbolize_globals(line, fn, globals_by_addr):
    """The asm sometimes holds a global's ORIGINAL address as a plain number
    (e.g. `mov [esp + 0x7e4], 0x58f7f0`). That only works in the matching build; replace it with
    `offset gName` (same imm32 encoding, so the layout is unchanged)."""
    if "_emit" in line or not globals_by_addr:
        return line

    def sub(m):
        v = int(m.group(1), 16)
        if v in globals_by_addr:
            USED_GLOBALS.add(globals_by_addr[v])
            # inside a memory operand (`[0x673a50]`) the address is the operand itself, not an immediate
            in_memory = line.count("[", 0, m.start()) > line.count("]", 0, m.start())
            return ("" if in_memory else "offset ") + globals_by_addr[v]
        if 0x589000 <= v < 0x800000:
            print("warning: %s: raw address 0x%x is not a known GLOBAL; check it: %s" % (fn, v, line.strip()),
                  file=sys.stderr)
        return m.group(0)
    return RAW_IMM.sub(sub, line)


ORIG_SPAN = 0x800  # bytes copied on each side of an original data address (see --exe)
ORIG_USED = {}  # original address -> bytes copied from the exe around it


class OriginalExe:
    """The original CARMA2_HW.EXE, for data the asm addresses by its ORIGINAL absolute address."""

    def __init__(self, path):
        import pefile
        self.pe = pefile.PE(path, fast_load=True)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase

    def contains(self, va):
        rva = va - self.base
        return any(s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData)
                   for s in self.pe.sections) and va >= 0x580000

    def around(self, va):
        """2*ORIG_SPAN bytes centred on va (zeros where the image has none)."""
        out = bytearray()
        for a in range(va - ORIG_SPAN, va + ORIG_SPAN):
            try:
                out += self.pe.get_data(a - self.base, 1) or b"\0"
            except Exception:
                out += b"\0"
        return bytes(out)


class HarvestedImage:
    """Stand-in for CARMA2_HW.EXE built from the `ORIG_<addr>` byte windows that earlier `--exe` runs
    embedded in the committed asm_*.c files. Only addresses whose first 8 bytes fall inside a harvested
    window resolve; any other original address is reported (it stays raw, so that asm is not usable
    until the bench is regenerated with the real exe). Bytes of a window the harvest does not cover
    are zero, so a table walked further than the harvested span reads zeros here but not with --exe."""

    WINDOW = re.compile(r"static const unsigned char ORIG_([0-9a-f]{8})\[(\d+)\] = \{([0-9,]*)\};")

    MATCH_DATA = re.compile(r"const unsigned char gMatch\w+?_([0-9a-f]{8})\[(\d+)\] = \{([^}]*)\};")

    def __init__(self, paths, exclude=(), globals_file=None):
        import glob
        self.bytes, self.source, self.missing = {}, {}, set()
        skipped = {os.path.abspath(f) for pattern in exclude for f in glob.glob(pattern)}
        for pattern in paths:
            for path in sorted(glob.glob(pattern)):
                if os.path.abspath(path) in skipped:
                    continue
                text = open(path, encoding="latin-1").read()
                for m in self.WINDOW.finditer(text):
                    data = [int(b) for b in m.group(3).split(",")]
                    self.add(int(m.group(1), 16) - len(data) // 2, data, path)
        if globals_file and os.path.exists(globals_file):
            # matching_globals.c holds the original bytes of every gMatch* symbol: exact data, not windows
            for m in self.MATCH_DATA.finditer(open(globals_file, encoding="latin-1").read()):
                data = [int(b, 16) for b in m.group(3).replace(" ", "").split(",") if b]
                self.add(int(m.group(1), 16), data, globals_file)

    def add(self, start, data, path):
        for k, b in enumerate(data):
            old = self.bytes.setdefault(start + k, b)
            self.source.setdefault(start + k, path)
            if old != b:
                hint = ""
                if 0 in (old, b):
                    hint = ("; a zero on one side usually means that harvest had no data there (its "
                            "windows are zero-filled): leave the bad bench out with --orig-exclude '<file>'")
                sys.exit("harvested exe bytes disagree at 0x%x: 0x%02x in %s, 0x%02x in %s%s"
                         % (start + k, old, self.source[start + k], b, path, hint))

    def extent(self, va):
        """How many consecutive original bytes from va the harvest knows (the rest reads as zeros)."""
        n = 0
        while va + n in self.bytes:
            n += 1
        return n

    def covered(self, va, width=8):
        return all(a in self.bytes for a in range(va, va + width))

    def require(self, va, width=8):
        """Note that the asm reads `width` bytes at va; an address outside every harvested window would
        otherwise be copied as zeros (around() fills what the harvest lacks), so it is recorded in
        `missing` and the run fails."""
        if not self.covered(va, width):
            self.missing.add(va)

    def contains(self, va):
        # the exe image spans 0x400000..0x800000; anything else is a float bit pattern or a size
        if not 0x580000 <= va < 0x800000:
            return False
        if self.covered(va):
            return True
        self.missing.add(va)
        return False

    def around(self, va):
        return bytes(self.bytes.get(a, 0) for a in range(va - ORIG_SPAN, va + ORIG_SPAN))


def orig_ref(exe, va, width=8):
    """Symbol expression standing for original address va: the middle of a copy of the exe's bytes
    there, so the asm can index forwards and backwards from it (tables addressed through an interior
    pointer, e.g. `[eax*4 + 0x6610c8]` = sine table - 180 entries)."""
    if hasattr(exe, "require"):
        exe.require(va, width)
    ORIG_USED.setdefault(va, exe.around(va))
    return "ORIG_%08x + 0x%x" % (va, ORIG_SPAN)


def decode_emits(lines, fn, exe):
    """Runs of `_emit` bytes that encode an absolute memory operand (mod=00 rm=101 disp32, e.g.
    `dc 0d 18 b2 58 00` = fmul qword ptr [0x58b218]) read ORIGINAL addresses; rewrite those
    instructions as text pointing at copied exe bytes. This changes the byte layout, so it is only
    safe in functions without relocated jump tables (warned about)."""
    md = None
    out, i = [], 0
    while i < len(lines):
        if not re.match(r"\s*_emit 0x", lines[i]):
            out.append(lines[i])
            i += 1
            continue
        run = []
        while i < len(lines) and re.match(r"\s*_emit 0x", lines[i]):
            run.append(lines[i])
            i += 1
        data = bytes(int(l.split()[1], 16) for l in run)
        if md is None:
            # Capstone is only needed once a function actually contains an `_emit` run, so extraction of
            # asm without them (and the portable ctest suite that exercises it) works without capstone.
            try:
                from capstone import Cs, CS_ARCH_X86, CS_MODE_32
            except ImportError:
                sys.exit("%s: the asm contains `_emit` byte runs, which need the capstone module to decode "
                         "(pip install capstone)" % fn)
            md = Cs(CS_ARCH_X86, CS_MODE_32)
        insns = list(md.disasm(data, 0))
        if sum(x.size for x in insns) != len(data) or not any(
                re.search(r"\[0x[0-9a-f]{6,8}\]|\+ 0x[0-9a-f]{6,8}\]", x.op_str) for x in insns):
            out += run
            continue
        if any(re.match(r"\s*jmp dword ptr \[\w+\*4 \+ ", l) for l in lines):
            print("note: %s: rewrote an _emit with an absolute address in a function with a jump table; "
                  "check ASM_RelocateJumpTables() returns 0 (same-length rewrites keep the layout)" % fn, file=sys.stderr)
        ind = re.match(r"\s*", run[0]).group(0)
        for x in insns:
            # a --raw mapping wins here too: it is how a caller names an address the harvest lacks
            text = re.sub(r"0x([0-9a-f]{6,8})(?=\])",
                          lambda m: original_memory(exe, int(m.group(1), 16)) or m.group(0), x.op_str)
            out.append("%s%s %s" % (ind, x.mnemonic, text))
    return out


def original_memory(exe, va):
    """What a memory operand at original address va becomes: the --raw symbol when one was given (e.g. a CRT
    variable such as _pctype, whose exe bytes are a pointer that means nothing natively), else the middle
    of a copy of the exe's bytes; None when va is not in the exe."""
    if va in RAW_MAP:
        return RAW_MAP[va]
    return orig_ref(exe, va) if exe.contains(va) else None


MATCH_SYM = re.compile(r"\bgMatch([A-Za-z]*)_([0-9a-fA-F]{8})\b")
DEFAULT_GLOBALS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "..",
                               "src", "original", "game", "matching_globals.c")
MATCH_WIDTH = {"Float": 4, "Double": 8}  # bytes the asm reads through a gMatch<Kind>_ symbol (else 1)
RAW_MEM = re.compile(r"(\[[^\]]*?)(?<![\w$])0x([0-9a-fA-F]{6,8})(?=\s*\])")


INDEXED_MATCH = re.compile(r"\[[^\]]*\b(?:e[abcd]x|e[sd]i|ebp)\b[^\]]*\bgMatch[A-Za-z]*_([0-9a-fA-F]{8})\b"
                           r"|\[[^\]]*\bgMatch[A-Za-z]*_([0-9a-fA-F]{8})\b[^\]]*\b(?:e[abcd]x|e[sd]i|ebp)\b")
RAW_MAP = {}  # original address -> native symbol expression, from --raw (wins over copied exe bytes)


def warn_indexed_harvest(line, fn, exe):
    """`[esi + gMatchData_X]` walks a table whose length the asm does not state. A harvest only knows the
    bytes of matching_globals.c's gMatch array and the bench windows around X; past them the copy is
    zeros, so a bench can fail (or pass) for reasons that are not in the port. The exe has the table."""
    if not isinstance(exe, HarvestedImage):
        return
    m = INDEXED_MATCH.search(line)
    if m:
        va = int(m.group(1) or m.group(2), 16)
        if va not in RAW_MAP:
            print("warning: %s: indexed read of the table at 0x%x, of which only %d bytes are known from the "
                  "harvest (the rest is zero-filled): %s; use --exe, or --raw 0x%x=<native table>"
                  % (fn, va, exe.extent(va), line.strip(), va), file=sys.stderr)


def resolve_original_data(line, fn, exe):
    """Matching-only gMatch*_ADDR symbols are dummy arrays in the native build, and raw original
    addresses mean nothing there: point both at copied exe bytes (or at the --raw symbol)."""
    if "_emit" in line:
        return line
    warn_indexed_harvest(line, fn, exe)
    line = MATCH_SYM.sub(lambda m: RAW_MAP.get(int(m.group(2), 16)) or
                         orig_ref(exe, int(m.group(2), 16), MATCH_WIDTH.get(m.group(1), 1)), line)
    line = RAW_MEM.sub(lambda m: m.group(1) + (original_memory(exe, int(m.group(2), 16)) or "0x" + m.group(2)),
                       line)

    def imm(m):
        v = int(m.group(1), 16)
        return "offset " + orig_ref(exe, v) if exe.contains(v) and 0x589000 <= v < 0x800000 else m.group(0)
    if re.match(r"\s*(mov|push|cmp|add|sub|lea)\b", line) and "[" not in line.split(",")[-1]:
        head, sep, tail = line.rpartition(",") if "," in line else ("", "", line)
        if re.match(r"\s*push\b", line):
            line = RAW_IMM.sub(imm, line)
        elif sep:
            line = head + sep + RAW_IMM.sub(imm, tail)
    return line


PAD_LEA = re.compile(r"^(\s*)lea (e[abcd]x|esi|edi), \[\2\]\s*$")
REG_NUM = {"eax": 0, "ecx": 1, "edx": 2, "ebx": 3, "ebp": 5, "esi": 6, "edi": 7}


def original_padding(line):
    """Alignment padding `lea ecx, [ecx]` was `8d 49 00` (disp8 0) in the original; a modern MSVC
    assembles it to 2 bytes, which moves everything after it (e.g. a jump table) by one byte."""
    m = PAD_LEA.match(line)
    if not m:
        return line
    r = REG_NUM[m.group(2)]
    ind = m.group(1)
    return "%s_emit 0x8d\n%s_emit 0x%02x\n%s_emit 0x00" % (ind, ind, 0x40 | r << 3 | r, ind)


ESP_MOV = re.compile(r"^(\s*)mov (?:dword ptr \[esp\], (e[abcd]x|esi|edi|ebp)|(e[abcd]x|esi|edi|ebp), dword ptr \[esp\])\s*$")


def original_esp_operand(line):
    """`mov [esp], reg` / `mov reg, [esp]` were `89/8b 44+r*8 24 00` (disp8 0) in the original; a
    modern MSVC assembles the 3-byte form, which moves everything after it (e.g. a jump table)."""
    m = ESP_MOV.match(line)
    if not m:
        return line
    ind = m.group(1)
    store = m.group(2) is not None
    r = REG_NUM.get(m.group(2) or m.group(3))
    if r is None:
        return line
    op = 0x89 if store else 0x8B
    return "\n".join("%s_emit 0x%02x" % (ind, v) for v in (op, 0x44 | r << 3, 0x24, 0x00))


def extract(src_lines, name):
    """Lines of the matching asm body of `name`, or None if it has no asm body here."""
    sig = re.compile(r"\b%s\s*\(" % re.escape(name))
    for i, line in enumerate(src_lines):
        if sig.search(line) and "C2_HOOK" in line and not line.rstrip().endswith(";")                 and not line.lstrip().startswith(("//", "/*", "*")):
            break
    else:
        return None
    # a function with an asm body opens with `#ifndef CARPOCALYPSE2_MATCHING` (C) ... `#else __asm {`
    if "CARPOCALYPSE2_MATCHING" not in "".join(src_lines[i + 1:i + 3]):
        return None
    for a in range(i, len(src_lines)):
        if "__asm {" in src_lines[a]:
            break
    else:
        return None
    if src_lines[a - 1].strip() != "#else":
        print("warning: %s: the asm block is not directly after #else; check it is the matching body" % name,
              file=sys.stderr)
    for b in range(a + 1, len(src_lines) - 1):
        if src_lines[b].strip() == "}" and src_lines[b + 1].strip() == "#endif":
            for back in src_lines[max(0, i - 3):i]:
                m = re.search(r"CARMA2_HW (0x[0-9a-fA-F]+)", back)
                if m:
                    ORIG_ADDR[name] = int(m.group(1), 16)
            return src_lines[a + 1:b]
    sys.exit("end of asm block for %s not found" % name)


def calls_in(body):
    out = set()
    for line in body:
        m = re.match(r"\s*call\s+([A-Za-z_]\w*)", line)
        if m:
            out.add(m.group(1))
        out.update(r for r in re.findall(r"\boffset\s+([A-Za-z_]\w*)", line) if not r.startswith("g"))
    # `call edi` and `call dword ptr [...]` are indirect: declaring `void dword(void);` is junk
    return out - SKIP_CALLS - {"eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "dword"}


def ret_operands(body):
    """Stack bytes popped by each `ret` of an asm body, in source order: 0 for a bare `ret` (the caller
    cleans up: cdecl), N for `ret N` (the callee pops N bytes: stdcall / fastcall). `_emit 0xc3` /
    `_emit 0xc2 lo hi` count too. A body can hold the code of a neighbouring original function after
    its own (see FUN_004227a0), so the list may mix forms."""
    out, emit = [], []
    for line in body:
        m = re.match(r"\s*ret(?:\s+(0x[0-9a-fA-F]+|\d+))?\s*$", line)
        if m:
            out.append(int(m.group(1), 0) if m.group(1) else 0)
        e = re.match(r"\s*_emit (0x[0-9a-fA-F]{1,2})\s*$", line)
        emit = emit + [int(e.group(1), 16)] if e else []
        if emit[-1:] == [0xc3] and len(emit) == 1:
            out.append(0)
        elif len(emit) == 3 and emit[0] == 0xc2:
            out.append(emit[1] | emit[2] << 8)
    return out


def entry_convention(name, n, body, forced=None):
    """Who removes the n stack dwords that CALL_ASM_<name> pushes before calling ASM_<name>?
    Returns "callee" (the asm ends in `ret 4n`: stdcall or fastcall, both pop their own arguments) or
    "cdecl" (bare `ret`: the generated thunk must `add esp, 4n` itself, or every call leaks 4n bytes of
    stack and the cdecl caller's own cleanup then lands in the wrong place). Inferred from the asm's
    `ret`s unless forced (`NAME=N:cdecl` / `NAME=N:callee`); exits when the asm contradicts n."""
    rets = ret_operands(body)
    shown = ", ".join("ret" + (" %d" % r if r else "") for r in rets) or "no ret"
    if forced:
        if forced == "cdecl" and rets and any(r for r in rets) and 0 not in rets:
            sys.exit("--entry %s=%d:cdecl, but the asm pops its arguments (%s)" % (name, n, shown))
        if forced == "callee" and n and rets and 4 * n not in rets:
            sys.exit("--entry %s=%d:callee, but the asm does not `ret %d` (%s)" % (name, n, 4 * n, shown))
        return forced
    if n == 0:
        if any(rets):
            sys.exit("--entry %s=0 pushes no stack arguments, but the asm pops some (%s): give the real "
                     "number of stack dwords" % (name, shown))
        return "callee"
    callee, cdecl = 4 * n in rets, 0 in rets
    if callee and cdecl:
        first = next(r for r in rets if r in (0, 4 * n))
        print("warning: %s: the asm has both `ret` and `ret %d` (%s); using the first, %s"
              % (name, 4 * n, shown, "ret" if first == 0 else "ret %d" % first), file=sys.stderr)
        return "cdecl" if first == 0 else "callee"
    if callee:
        return "callee"
    if cdecl:
        print("note: %s: the asm ends in a bare `ret` (cdecl): CALL_ASM_%s cleans its %d stack dwords"
              % (name, name, n), file=sys.stderr)
        return "cdecl"
    sys.exit("--entry %s=%d: the asm returns with %s, which is neither `ret` nor `ret %d`; fix N, or say "
             "who cleans the stack with %s=%d:cdecl / :callee" % (name, n, shown, 4 * n, name, n))


def thunks(thunk_specs, entry_specs, bodies):
    """Calling-convention bridges between the original fastcall asm and native cdecl C.
    Copying the N stack args: each `push [esp + k]` moves esp by 4, so the same k reaches the next one.
    `bodies` maps each extracted function to its asm lines (entry_convention reads the `ret`s)."""
    out = []
    for spec in thunk_specs:
        name, n = spec.split("=")
        n = int(n)
        out += ["void %s(void);" % name,
                "__declspec(naked) void FC_%s(void) {" % name, "__asm {"]
        out += ["    push dword ptr [esp + %d]" % (4 * n)] * n
        out += ["    push edx", "    push ecx", "    call %s" % name,
                "    add esp, %d" % (4 * (n + 2)), "    ret %d" % (4 * n) if n else "    ret", "}", "}"]
    for spec in entry_specs:
        name, n = spec.split("=")
        forced = None
        if ":" in n:
            n, forced = n.split(":")
            if forced not in ("cdecl", "callee"):
                sys.exit("--entry %s: unknown convention %r (use cdecl or callee)" % (spec, forced))
        n = int(n)
        if name not in bodies:
            sys.exit("--entry %s: no asm was extracted for it" % name)
        conv = entry_convention(name, n, bodies[name], forced)
        out += ["__declspec(naked) int CALL_ASM_%s(void) {" % name, "__asm {",
                "    mov ecx, dword ptr [esp + 4]", "    mov edx, dword ptr [esp + 8]"]
        out += ["    push dword ptr [esp + %d]" % (8 + 4 * n)] * n
        out += ["    call ASM_%s" % name]
        if conv == "cdecl" and n:
            out += ["    add esp, %d" % (4 * n)]
        out += ["    ret", "}", "}"]
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("source", help="source file, or several separated by commas (searched in order)")
    ap.add_argument("functions", nargs="+")
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("--mode", choices=("harness", "listing"), default="harness")
    ap.add_argument("--closure", action="store_true",
                    help="also extract every callee that has an asm body in the given sources")
    ap.add_argument("--thunk", action="append", default=[], metavar="NAME=N",
                    help="C-only fastcall callee taking ECX, EDX and N stack dwords: the asm calls a generated "
                         "FC_NAME bridge to the native cdecl NAME(ecx, edx, stack...)")
    ap.add_argument("--raw", action="append", default=[], metavar="0xADDR=NAME[+K]",
                    help="map an original data address (a raw number with no // GLOBAL marker, e.g. a "
                         "string, or a gMatch*_ADDR symbol) to a native symbol, optionally plus a byte "
                         "offset, that you or the port define: use it for a table the harvest cannot "
                         "supply in full")
    ap.add_argument("--orig-exclude", metavar="GLOB", action="append", default=[],
                    help="with --orig-from-benches: leave these benches out of the harvest (one that holds "
                         "zero-filled bytes where its own harvest had no data contradicts the others)")
    ap.add_argument("--orig-globals", metavar="FILE", default=DEFAULT_GLOBALS,
                    help="with --orig-from-benches: also take the original bytes of the gMatch* symbols from "
                         "this file (default: src/original/game/matching_globals.c)")
    ap.add_argument("--exe", metavar="PATH",
                    help="original CARMA2_HW.EXE: resolve original absolute data addresses (raw numbers, "
                         "_emit-encoded operands, matching-only gMatch*_ADDR symbols) to copies of its bytes")
    ap.add_argument("--orig-from-benches", metavar="GLOB", action="append",
                    help="no exe at hand: take original bytes from the ORIG_ windows already embedded in "
                         "committed benches (e.g. '../../../tests/asm_*.c'); addresses outside them are listed "
                         "and left raw. Prefer --exe whenever the exe is available")
    ap.add_argument("--entry", action="append", default=[], metavar="NAME=N[:cdecl|:callee]",
                    help="generate cdecl `int CALL_ASM_NAME(a1, a2, s1..sN)` that calls ASM_NAME with "
                         "a1/a2 in ECX/EDX and N stack dwords, so C code can call the original asm. "
                         "The thunk cleans the N dwords itself when the asm is cdecl (bare `ret`) and "
                         "leaves them to the asm when it ends in `ret 4N` (stdcall/fastcall); which one "
                         "is read from the asm, or forced with the :cdecl / :callee suffix")
    a = ap.parse_args()

    srcs = [joined_source(f) for f in a.source.split(",")]

    def find(fn):
        return next((b for b in (extract(s, fn) for s in srcs) if b is not None), None)

    raw, todo = {}, list(dict.fromkeys(a.functions))
    while todo:
        fn = todo.pop(0)
        if fn in raw:
            continue
        body = find(fn)
        if body is None:
            if fn in a.functions:
                sys.exit("no asm body for %s" % fn)
            continue
        raw[fn] = body
        if a.closure:
            todo += sorted(calls_in(body) - set(raw))
    names = list(raw)
    rename = re.compile(r"\b(%s)\b" % "|".join(map(re.escape, names)))
    globals_by_addr = load_globals(os.path.dirname(os.path.abspath(a.source.split(",")[0]))) \
        if a.mode == "harness" else {}
    for spec in a.raw:
        addr, name = spec.split("=")
        globals_by_addr[int(addr, 16)] = name
        RAW_MAP[int(addr, 16)] = name
    exe = None
    if a.mode == "harness":
        if a.exe:
            exe = OriginalExe(a.exe)
        elif a.orig_from_benches:
            exe = HarvestedImage(a.orig_from_benches, a.orig_exclude, a.orig_globals)
    tnames = [t.split("=")[0] for t in a.thunk]
    thunked = re.compile(r"(\b(?:call|offset)\s+)(%s)\b" % "|".join(map(re.escape, tnames))) if tnames else None
    bodies, external_calls = [], set()
    data = set(re.split(r"[+-]", spec.split("=")[1])[0] for spec in a.raw)
    for fn in names:
        # a recursive call is `call L<own original address>`; MSVC resolves it to the function's entry
        # label, clang's MS inline asm does not (undefined symbol), so call ASM_<fn> by name instead
        own = "L%08x" % ORIG_ADDR[fn] if fn in ORIG_ADDR else None
        external_calls |= calls_in(raw[fn]) - set(names) - {own}
        body = []
        src_lines = decode_emits(raw[fn], fn, exe) if exe else raw[fn]
        for line in src_lines:
            if not re.match(r"\s*call\s", line):
                data.update(re.findall(r"\b(g[A-Za-z_0-9]+)\b", line))
            if own:
                line = re.sub(r"(\bcall\s+)%s\b" % own, lambda m: m.group(1) + fn, line)
            line = original_esp_operand(original_padding(rename.sub(lambda m: "ASM_" + m.group(1), line)))
            if a.mode == "harness":
                line = symbolize_globals(line, fn, globals_by_addr)
                if exe:
                    line = resolve_original_data(line, fn, exe)
            if thunked:
                line = thunked.sub(lambda m: m.group(1) + "FC_" + m.group(2), line)
            if a.mode == "harness":
                line = relocate_jump_table(line, fn, body)
            body.append(line)
        bodies.append((fn, body))

    out = ["/* generated by asm_extract.py from %s (%s mode) */" % (a.source, a.mode)]
    out.append(" ".join("void ASM_%s(void);" % fn for fn in names))
    out += ["void FC_%s(void);" % t for t in tnames]
    # CRT helpers the asm calls (_ftol, _CIsqrt...) link to the CRT, but still need a declaration
    used_crt = {c for _, body in bodies for line in body for c in SKIP_CALLS if re.search(r"\bcall\s+%s\b" % c, line)}
    for c in sorted(external_calls | used_crt | (SKIP_CALLS if a.mode == "listing" else set())):
        out += [INTRINSIC_DECLS[c], "#pragma function(%s)" % c] if c in INTRINSIC_DECLS else ["void %s(void);" % c]
    for d in sorted(data | USED_GLOBALS):
        if exe and MATCH_SYM.match(d):
            continue  # replaced by a copy of the original bytes
        out.append("extern char %s[];" % d)
    for va, blob in sorted(ORIG_USED.items()):
        out.append("/* original bytes 0x%x +/- 0x%x (copied from the exe: constants only) */" % (va, ORIG_SPAN))
        out.append("static const unsigned char ORIG_%08x[%d] = {%s};" % (va, len(blob), ",".join(str(b) for b in blob)))
    jt = jump_table_code()
    out += [l for l in jt if l.startswith("void* JT_")]
    for fn, body in bodies:
        out += ["__declspec(naked) void ASM_%s(void) {" % fn, "__asm {"] + body + ["}", "}"]
    out += thunks(a.thunk, a.entry, dict(raw))
    if a.mode == "harness" and JUMP_TABLES:  # no tables: no function, so two harnesses can link together
        out += [l for l in jt if not l.startswith("void* JT_")]
    if isinstance(exe, HarvestedImage) and exe.missing:
        # nothing is written: a file with zero-filled constants would link and run, quietly wrong
        sys.exit("error: original addresses not in any harvested window (%s not written; regenerate with "
                 "--exe): %s" % (a.output, ", ".join("0x%x" % v for v in sorted(exe.missing))))
    open(a.output, "w", encoding="latin-1", newline="\r\n").write("\n".join(out) + "\n")

    print("wrote %s: %d functions, %d data symbols" % (a.output, len(names), len(data)))
    if external_calls and a.mode == "harness":
        print("calls to functions not extracted (check their calling convention): " + ", ".join(sorted(external_calls)))


if __name__ == "__main__":
    main()
