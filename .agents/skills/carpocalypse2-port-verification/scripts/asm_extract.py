"""Pull the original asm of ported functions out of a source file into a compilable .c file.

    python asm_extract.py src\\carma2\\common\\physics.c FUN_004c3b60 FUN_004c4850 -o asm_solver.c
    python asm_extract.py src\\carma2\\common\\network.c ReceivedMessage --mode listing -o rm_listing.c

Each function's `#else __asm { ... }` block (the CARPOCALYPSE2_MATCHING version, i.e. the
original game's code) becomes `__declspec(naked) void ASM_<name>(void)`. Calls between the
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

SKIP_CALLS = {"_ftol", "_CIsqrt", "_CIfmod", "_CIatan2"}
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
            return "offset " + globals_by_addr[v]
        if 0x589000 <= v < 0x800000:
            print("warning: %s: raw address 0x%x is not a known GLOBAL; check it: %s" % (fn, v, line.strip()),
                  file=sys.stderr)
        return m.group(0)
    return RAW_IMM.sub(sub, line)


PAD_LEA = re.compile(r"^(\s*)lea (e[abcd]x|esi|edi), \[\2\]\s*$")
REG_NUM = {"eax": 0, "ecx": 1, "edx": 2, "ebx": 3, "esi": 6, "edi": 7}


def original_padding(line):
    """Alignment padding `lea ecx, [ecx]` was `8d 49 00` (disp8 0) in the original; a modern MSVC
    assembles it to 2 bytes, which moves everything after it (e.g. a jump table) by one byte."""
    m = PAD_LEA.match(line)
    if not m:
        return line
    r = REG_NUM[m.group(2)]
    ind = m.group(1)
    return "%s_emit 0x8d\n%s_emit 0x%02x\n%s_emit 0x00" % (ind, ind, 0x40 | r << 3 | r, ind)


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
    return out - SKIP_CALLS


def thunks(thunk_specs, entry_specs):
    """Calling-convention bridges between the original fastcall asm and native cdecl C.
    Copying the N stack args: each `push [esp + k]` moves esp by 4, so the same k reaches the next one."""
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
        n = int(n)
        out += ["__declspec(naked) int CALL_ASM_%s(void) {" % name, "__asm {",
                "    mov ecx, dword ptr [esp + 4]", "    mov edx, dword ptr [esp + 8]"]
        out += ["    push dword ptr [esp + %d]" % (8 + 4 * n)] * n
        out += ["    call ASM_%s" % name, "    ret", "}", "}"]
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
    ap.add_argument("--raw", action="append", default=[], metavar="0xADDR=NAME",
                    help="map a raw original data address the asm uses as a number (one with no "
                         "// GLOBAL marker, e.g. a string) to a symbol you define in your driver")
    ap.add_argument("--entry", action="append", default=[], metavar="NAME=N",
                    help="generate cdecl `int CALL_ASM_NAME(a1, a2, s1..sN)` that calls ASM_NAME with "
                         "a1/a2 in ECX/EDX and N stack dwords, so C code can call the original asm")
    a = ap.parse_args()

    srcs = [open(f, encoding="latin-1").read().split("\n") for f in a.source.split(",")]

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
    tnames = [t.split("=")[0] for t in a.thunk]
    thunked = re.compile(r"(\b(?:call|offset)\s+)(%s)\b" % "|".join(map(re.escape, tnames))) if tnames else None
    bodies, external_calls = [], set()
    data = set(spec.split("=")[1] for spec in a.raw)
    for fn in names:
        external_calls |= calls_in(raw[fn]) - set(names)
        body = []
        for line in raw[fn]:
            if not re.match(r"\s*call\s", line):
                data.update(re.findall(r"\b(g[A-Za-z_0-9]+)\b", line))
            line = original_padding(rename.sub(lambda m: "ASM_" + m.group(1), line))
            if a.mode == "harness":
                line = symbolize_globals(line, fn, globals_by_addr)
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
    out += ["void %s(void);" % c for c in sorted(external_calls | used_crt | (SKIP_CALLS if a.mode == "listing" else set()))]
    for d in sorted(data | USED_GLOBALS):
        out.append("extern char %s[];" % d)
    jt = jump_table_code()
    out += [l for l in jt if l.startswith("void* JT_")]
    for fn, body in bodies:
        out += ["__declspec(naked) void ASM_%s(void) {" % fn, "__asm {"] + body + ["}", "}"]
    out += thunks(a.thunk, a.entry)
    if a.mode == "harness" and JUMP_TABLES:  # no tables: no function, so two harnesses can link together
        out += [l for l in jt if not l.startswith("void* JT_")]
    open(a.output, "w", encoding="latin-1", newline="\r\n").write("\n".join(out) + "\n")

    print("wrote %s: %d functions, %d data symbols" % (a.output, len(names), len(data)))
    if external_calls and a.mode == "harness":
        print("calls to functions not extracted (check their calling convention): " + ", ".join(sorted(external_calls)))


if __name__ == "__main__":
    main()
