#!/usr/bin/env python3
"""Score the C that players run against the original assembly, function by function.

    python3 scripts/score_c.py build-exact build-exact-c                 # summary and the lowest scores
    python3 scripts/score_c.py build-exact build-exact-c --show Foo      # the differences in one function
    python3 scripts/score_c.py build-exact build-exact-c --json new.json --compare old.json

Some 1,370 functions have two bodies (scripts/extract_asm.py): the original assembly, which the exact build compiles and
reccmp scores, and the C that every other build compiles. reccmp therefore never sees that C. This script does. It takes
two builds with Visual C++ 5, one with the assembly (cmake --preset exact) and one without (cmake --preset exact-c), and
compares the machine code of both bodies. It reads object files only, so it needs neither the original EXE nor reccmp.

The score is the one of reccmp: both bodies are disassembled to text, addresses become names, and the score is the ratio
of difflib's SequenceMatcher over the lines, 1.0 for identical text. What a low score means: the C does something else, or
it does the same in another way (other registers, another order, something inlined). Only reading the difference tells.

How operands become comparable, although the two bodies name things differently:
  * a variable or function: its original address, from the // GLOBAL: and // FUNCTION: comments or from a name that ends
    in the address (gINT_0079ec20). Without an address, its name.
  * a constant or a string: its value, since the compiler makes up names of its own for them
  * a label in the function and the table of a switch: "<label>". A table is left out, and the code ends in front of it.
  * a jump: its distance, as in reccmp

Needs capstone (pip install capstone).
"""
import argparse
import difflib
import json
import os
import re
import signal
import struct
import sys

import extract_asm

SRC = os.path.join(extract_asm.ROOT, "src")
C_MARKER = re.compile(r"// FUNCTION: CARMA2_C +0x([0-9a-fA-F]{8})\s*$")
ANY_MARKER = re.compile(r"// (?:FUNCTION|GLOBAL|LIBRARY|STUB): CARMA2_HW +(0x[0-9a-fA-F]+)\s*$")
RENAME = re.compile(r"#define (\w+) (\w+)\s*$")
ADDRESS_IN_NAME = re.compile(r"_(00[4-7][0-9a-f]{5}|[4-7][0-9a-f]{5})$")
RELOC_DIR32, RELOC_REL32 = 6, 20
TYPE_FUNCTION, CLASS_EXTERNAL = 0x20, 2
OPERAND_SIZE = {"byte": 1, "word": 2, "dword": 4, "qword": 8, "xword": 10}
# The .rdata section of the original EXE. The assembly names what is there by its address, the compiler by its value.
CONSTANTS = range(0x589000, 0x58F000)
ORIGINAL_DATA = range(0x589000, 0x7A2000)  # .rdata and .data of the original EXE
# Stands for the relocation number n in the bytes that are disassembled. No real operand is in this range.
PLACEHOLDER = 0x7E570000


def undecorated(symbol):
    """The C name of a symbol of Visual C++: _f, _f@8, @f@8, _v$S123 for a static variable, and _?v@?1??f@@9@9$S123 for one
    in a function."""
    m = re.match(r"_?\?(\w+)@\?", symbol) or re.match(r"[_@](\w+?)(?:@\d+|\$S\d+)?$", symbol)
    return m.group(1) if m else symbol


def the_string(data, strings):
    """Which of strings the bytes stand for, None when they are something else. matching_globals.c has only the first bytes
    of some strings, without the 0 at the end."""
    text, end, _ = data.partition(b"\0")
    if end:
        return text if text and text in strings else None
    return next((s for s in sorted(strings) if len(text) >= 4 and s.startswith(text)), None)


class ObjectFile:
    """What one .obj file holds: sections (name, bytes, relocations) and symbols (name, value, section, type, class)."""

    def __init__(self, path):
        with open(path, "rb") as f:
            data = f.read()
        _, section_count, _, symbols_at, symbol_count, optional, _ = struct.unpack_from("<HHIIIHH", data, 0)
        strings = symbols_at + symbol_count * 18
        self.symbols, i = {}, 0
        while i < symbol_count:
            at = symbols_at + i * 18
            raw = data[at:at + 8]
            if raw[:4] == b"\0\0\0\0":
                raw = data[strings + struct.unpack_from("<I", raw, 4)[0]:].split(b"\0", 1)[0]
            value, section, kind, storage, more = struct.unpack_from("<IhHBB", data, at + 8)
            self.symbols[i] = (raw.rstrip(b"\0").decode("latin-1"), value, section, kind, storage)
            i += 1 + more
        self.sections = {}
        for number in range(1, section_count + 1):
            at = 20 + optional + (number - 1) * 40
            size, raw_at, relocs_at, _, reloc_count = struct.unpack_from("<IIIIH", data, at + 16)
            relocs = [struct.unpack_from("<IIH", data, relocs_at + n * 10) for n in range(reloc_count)]
            body = data[raw_at:raw_at + size] if raw_at else b"\0" * size
            self.sections[number] = (data[at:at + 8].rstrip(b"\0").decode("latin-1"), body, relocs)

    def functions(self):
        """{C name: (section, start, end)}. The end is the next function of the section, or the end of the section."""
        starts = {}
        for name, value, section, kind, _ in self.symbols.values():
            if section > 0 and kind == TYPE_FUNCTION and self.sections[section][0].startswith(".text"):
                starts.setdefault(section, []).append((value, undecorated(name)))
        found = {}
        for section, items in starts.items():
            items.sort()
            for n, (value, name) in enumerate(items):
                end = items[n + 1][0] if n + 1 < len(items) else len(self.sections[section][1])
                found[name] = (section, value, end)
        return found

    def data(self, symbol):
        """The bytes from a symbol on that this file has for it, None for a function and for what is in another file."""
        _, value, section, kind, _ = symbol
        return self.sections[section][1][value:] if section > 0 and kind != TYPE_FUNCTION else None

    def strings(self):
        """The contents of the string literals of this file."""
        return {self.data(s).split(b"\0")[0] for s in self.symbols.values() if s[0].startswith(("??_C@", "$SG")) and s[2] > 0}

    def is_constant(self, symbol):
        """Whether the compiler put the symbol where constants or strings are."""
        name, _, section, _, _ = symbol
        return section > 0 and (self.sections[section][0].startswith(".rdata") or name.startswith("??_C@"))


class Build:
    """The object files of one build directory, by the source they come from."""

    def __init__(self, path):
        self.paths, self.files, self.known_data = {}, {}, None
        for folder, _, names in os.walk(path):
            for name in names:
                if name.endswith(".c.obj"):
                    full = os.path.join(folder, name)
                    inside = os.path.relpath(full, path).replace(os.sep, "/")
                    self.paths[re.sub(r"CMakeFiles/[^/]+\.dir/", "", inside)[:-len(".obj")]] = full
        if not self.paths:
            sys.exit("%s: no object files of a CMake build" % path)

    def object_file(self, source):
        """The object file of a source below src/original, None when the build has none."""
        key = "src/original/" + source
        if key not in self.files:
            self.files[key] = ObjectFile(self.paths[key]) if key in self.paths else None
        return self.files[key]

    def data(self, name):
        """The bytes of a variable or constant that another file defines, by its symbol name or by the original address that
        its name ends in, else None."""
        if self.known_data is None:
            self.known_data = {}
            for key in self.paths:
                if key.startswith("src/original/"):
                    file = self.object_file(key[len("src/original/"):])
                    for symbol in file.symbols.values():
                        if symbol[4] == CLASS_EXTERNAL and (data := file.data(symbol)) is not None:
                            self.known_data[symbol[0]] = data
                            if m := ADDRESS_IN_NAME.search(undecorated(symbol[0])):
                                self.known_data[int(m.group(1), 16)] = data
        return self.known_data.get(name)


def two_body_functions(folder=extract_asm.ORIGINAL):
    """(source below src/original, function, original address) of every function with a C body and an assembly body. The
    name is the one that the compiler sees: win32.c renames functions with #define."""
    for path in extract_asm.sources([folder]):
        lines, _ = extract_asm.read(path)
        renamed = dict(m.groups() for m in map(RENAME.match, lines) if m)
        for i, line in enumerate(lines[:-2]):
            m = extract_asm.INCLUDE.match(line)
            if m and lines[i - 1] == "#ifdef C2_USE_ASM" and (c := C_MARKER.match(lines[i + 2])):
                name = os.path.basename(m.group(1))[len("004a7530_"):-len(".c")]
                yield extract_asm.inside_original(path), renamed.get(name, name), int(c.group(1), 16)


def original_addresses(folder=SRC):
    """{name: original address} from the // GLOBAL: and // FUNCTION: comments."""
    found = {}
    for path, _, names in os.walk(folder):
        for name in names:
            if not name.endswith((".c", ".h")):
                continue
            lines, _ = extract_asm.read(os.path.join(path, name))
            for i, line in enumerate(lines[:-1]):
                m = ANY_MARKER.match(line.strip())
                if not m:
                    continue
                after = lines[min(extract_asm.skip_comments(lines, i + 1), len(lines) - 1)].split("//")[0]
                if "FUNCTION" in line or "STUB" in line or "LIBRARY" in line:
                    word = re.search(r"C2_FN\((\w+)\)", after) or re.search(r"(\w+)\)?\s*\(", after)
                else:
                    word = re.search(r"\(\s*\*\s*(\w+)", after) or re.search(r"(\w+)\s*(?:\[[^=]*)?(?:=.*|;.*|$)", after)
                if word:
                    found.setdefault(word.group(1), int(m.group(1), 16))
    return found


class Disassembler:
    """Turns the machine code of a function into comparable lines of text."""

    def __init__(self, addresses):
        import capstone  # here, so that the rest of this file works without it
        self.capstone = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.capstone.skipdata = True
        self.addresses, self.known = addresses, set(addresses.values())

    def operand(self, build, file, section, symbol, addend, size, strings):
        """The text for a symbol plus addend. size: bytes that the instruction reads there, 0 when it takes the address,
        None when it adds a register."""
        name, _, where, _, _ = symbol
        if where == section:
            return "<label>"
        plain = undecorated(name)
        m = ADDRESS_IN_NAME.search(plain)
        address = int(m.group(1), 16) if m else self.addresses.get(plain)
        if address is not None and addend:
            data = build.data(address + addend)  # what follows a symbol in the object file is not what followed it in the EXE
            address, addend = address + addend, 0
        else:
            data = file.data(symbol) or build.data(name)
        if size is not None and data is not None and 0 <= addend < len(data):
            text = the_string(data, strings)
            if text is None and size == 1 and plain.startswith("gMatch") and data[0] == 0 and b"" in strings:
                text = b""  # otherwise an empty string is not told apart from a variable that is 0
            if text is not None:
                data = text + b"\0"
                if size == 0:
                    return repr(text[addend:].decode("latin-1"))
            if size and (text is not None or (file.is_constant(symbol) if address is None else address in CONSTANTS)):
                return "<%s>" % data[addend:addend + size].hex()
        if address is not None:
            return "<%06x>" % (address + addend & 0xFFFFFFFF)
        return "<%s%+d>" % (plain, addend) if addend else "<%s>" % plain

    def lines(self, build, file, function, original_address, strings, assembly):
        """The lines of a function: (section, start, end) as ObjectFile.functions() gives them. strings: those of the C.
        assembly: this is the original assembly, which has some addresses as plain numbers."""
        section, start, end = function
        body = bytearray(file.sections[section][1][start:end])
        relocs = [r for r in file.sections[section][2] if start <= r[0] < end]
        targets, at_offset = [], {}
        for n, (at, index, kind) in enumerate(relocs):
            offset, symbol = at - start, file.symbols[index]
            addend = struct.unpack_from("<i", body, offset)[0]
            targets.append((symbol, addend))
            at_offset[offset] = n
            if kind == RELOC_DIR32:
                struct.pack_into("<I", body, offset, PLACEHOLDER + n)
        out, tables = [], []  # tables: where in the function the switch tables start that its instructions read

        def table_of_assembly(m):
            """An address inside the function, which the assembly has as a number: that of a table in the original EXE."""
            offset = int(m.group(1), 16) - original_address
            if not 0 <= offset < end - start:
                return m.group(0)
            tables.append(offset)
            return "<label>"

        for i in self.capstone.disasm(bytes(body), 0):
            if tables and i.address >= min(tables):
                break  # the compiler puts all tables behind the code
            text, op = i.mnemonic, i.op_str
            used = [at_offset[o] for o in range(i.address, i.address + i.size) if o in at_offset]
            plain = re.fullmatch(r"0x[0-9a-f]+|\d+", op)
            if plain and used and targets[used[0]][0][1:3] != (start, section):  # a call, a jump to a function, or push offset
                symbol, addend = targets[used[0]]
                op = self.operand(build, file, section, symbol, addend, 0, strings)
            elif plain and used or op == "0x%x" % original_address:
                op = "<itself>"
            elif plain and (text[0] == "j" or text in ("call", "loop", "loope", "loopne")):
                distance = int(op, 16) - (i.address + i.size)
                op = "<itself>" if text == "call" and int(op, 16) == 0 else "0x%x" % distance if distance >= 0 else "-0x%x" % -distance
            else:
                for n in used:
                    symbol, addend = targets[n]
                    word = "0x%x" % (PLACEHOLDER + n)
                    m = re.search(r"(\w+) ptr (?:\w\w:)?\[%s\]" % word, op)
                    inside = re.search(r"\[[^]]*%s\]" % word, op)
                    size = OPERAND_SIZE.get(m.group(1)) if m else None if inside else 0
                    op = op.replace(word, self.operand(build, file, section, symbol, addend, size, strings))
                    if symbol[2] == section and "[" in op:
                        tables.append(symbol[1] + addend - start)
                op = re.sub(r"(?<=\+ )0x([0-9a-f]+)(?=\])", table_of_assembly, op)
                # an address that the assembly has as a number
            if assembly and not used and (m := re.search(r"\b0x([4-7][0-9a-f]{5})(?=\]?$)", op)):
                address = int(m.group(1), 16)
                if address in ORIGINAL_DATA or address in self.known:
                    there = the_string(build.data(address) or b"", strings)
                    op = op.replace(m.group(0), "<%06x>" % address if there is None else repr(there.decode("latin-1")))
            out.append((text + " " + op).strip())
        while out and out[-1] in ("nop", "int3"):
            out.pop()
        return out


def score(original, compiled):
    """1.0 for identical lines, else how much of both is the same, always below 1."""
    if original == compiled:
        return 1.0
    return min(difflib.SequenceMatcher(None, original, compiled, False).ratio(), 0.9999)


def score_all(exact, c_only, disassembler, only=None):
    """[{source, name, address, score, lines}] for every function with two bodies, or the one named only."""
    found = []
    for source, name, address in two_body_functions():
        if only and name != only:
            continue
        files = [build.object_file(source) for build in (exact, c_only)]
        if None in files:
            continue  # a file that this configuration does not build
        parts = [file.functions().get(name) for file in files]
        if None in parts:
            sys.exit("%s: %s is not in the object files" % (source, name))
        strings = files[1].strings()
        lines = [disassembler.lines(build, file, part, address, strings, build is exact)
                 for build, file, part in zip((exact, c_only), files, parts)]
        found.append(dict(source=source, name=name, address="0x%08x" % address, score=round(score(*lines), 4), lines=lines))
    return found


def report(results, worst):
    """Prints the summary and the lowest scores."""
    exact = [r for r in results if r["score"] == 1]
    print("%d functions with a C body and an original assembly body" % len(results))
    print("  the C gives the original's code: %d" % len(exact))
    for low, high in ((0.9, 1), (0.7, 0.9), (0.5, 0.7), (0.3, 0.5), (0, 0.3)):
        print("  from %.1f to below %.1f: %d" % (low, high, sum(low <= r["score"] < high for r in results)))
    print("  average: %.4f" % (sum(r["score"] for r in results) / max(len(results), 1)))
    if exact:
        print("\nThese may need no assembly any more. They are the original's code as long as all others are C too: in the exact build\n"
              "the compiler may put them into their callers, or no longer put others into them (docs/source-layout-plan.md).")
        for r in exact:
            print("  %s %s %s" % (r["address"], r["source"], r["name"]))
    if worst:
        print("\nLowest scores:\n  score   lines original/C   function")
        for r in sorted(results, key=lambda r: (r["score"], r["address"]))[:worst]:
            print("  %.4f  %5d / %-5d      %s %s" % (r["score"], len(r["lines"][0]), len(r["lines"][1]), r["source"], r["name"]))


def compare(old, new):
    """Prints which scores changed from old to new, both {address: [name, score]}. Returns the addresses that got worse."""
    changed = [(new[a][1] - old[a][1], a) for a in new if a in old and new[a][1] != old[a][1]]
    print("\nAgainst the results given with --compare: %d changed, %d new, %d gone"
          % (len(changed), len(set(new) - set(old)), len(set(old) - set(new))))
    for delta, address in sorted(changed):
        print("  %.4f -> %.4f  %s %s" % (old[address][1], new[address][1], address, new[address][0]))
    return [a for delta, a in changed if delta < 0]


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("exact", help="build directory of the preset exact")
    parser.add_argument("c_only", help="build directory of the preset exact-c")
    parser.add_argument("--worst", type=int, default=40, help="how many of the lowest scores to list (default 40)")
    parser.add_argument("--show", metavar="FUNCTION", help="print the differences of one function")
    parser.add_argument("--json", metavar="FILE", help="write {address: [name, score]} to a file")
    parser.add_argument("--compare", metavar="FILE", help="a file from --json: list what changed since")
    args = parser.parse_args()
    if hasattr(signal, "SIGPIPE"):
        signal.signal(signal.SIGPIPE, signal.SIG_DFL)  # end quietly when the reader does, as with | head
    disassembler = Disassembler(original_addresses())
    results = score_all(Build(args.exact), Build(args.c_only), disassembler, args.show)
    if args.show:
        for r in results:
            print("%s %s %s: %.4f" % (r["address"], r["source"], r["name"], r["score"]))
            print("\n".join(difflib.unified_diff(*r["lines"], "original", "C", lineterm="", n=3)))
        return 0 if results else "no function with two bodies is called " + args.show
    if not results:
        return "no function with two bodies is in both builds"
    scores = {r["address"]: [r["name"], r["score"]] for r in sorted(results, key=lambda r: r["address"])}
    if args.json:
        with open(args.json, "w", newline="\n") as f:
            f.write("{\n" + ",\n".join(' "%s": %s' % (a, json.dumps(s)) for a, s in scores.items()) + "\n}\n")
    report(results, args.worst)
    if args.compare:
        with open(args.compare) as f:
            compare(json.load(f), scores)
    return 0


if __name__ == "__main__":
    sys.exit(main())
