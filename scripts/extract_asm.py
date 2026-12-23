#!/usr/bin/env python3
"""Move the original assembly of naked functions out of the C files, into src/original/asm.

    python3 scripts/extract_asm.py src/original/game/oil.c [more.c ...]   # files or directories
    python3 scripts/extract_asm.py --check src/original                   # only list what could still be moved
    python3 scripts/extract_asm.py --join src/original/game/oil.c         # the reverse: put it back

A function whose C does not match the original yet has two bodies: the C that players run and the original
assembly that the exact (matching) build compiles and reccmp scores. In one function they look like this:

    // FUNCTION: CARMA2_HW 0x004a7530                  #ifdef C2_USE_ASM
    void C2_NAKED C2_HOOK_FASTCALL F(int a) {          #include "asm/game/oil/004a7530_F.c"
    #ifndef CARPOCALYPSE2_MATCHING                     #else
        ...C...                                  =>    // FUNCTION: CARMA2_C 0x004a7530
    #else                                              void C2_HOOK_FASTCALL F(int a) {
        __asm { ... }                                      ...C...
    #endif                                             }
    }                                                  #endif

The assembly stays in the same translation unit, because Visual C++ 5 could otherwise inline the C body into
callers that match today. Every file is checked before it is written: --join of the result must give back the
original text, byte for byte. Tools that read both bodies use joined_source(), which does the same in memory.
A C2_FN(F) marker (src/original/include/c2_fn.h) stays on the C body only: the exact build has no mods.

Why some functions stay behind (KEEP): Visual C++ 5 numbers all symbols of a translation unit in one sequence,
and gives every included file that defines a function a symbol of its own. Each assembly file therefore raises
the numbers of everything after it by one, and the optimizer breaks ties between registers by those numbers.
Only the count matters, not which functions moved: two extra declarations in front of HasThisSuffix change its
code in the same way. A few original functions stop matching from some count on, so in those files enough
assembly stays in place, the shortest functions first. After moving functions, compare the reccmp report.
"""
import argparse
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
ORIGINAL = os.path.join(ROOT, "src", "original")
# source below src/original: functions that stay in place, all of them in front of the function named behind it
KEEP = {
    "brender/core/math/matrix4.c": "BrMatrix4Scale Determinant3 BrMatrix4Copy34",  # BrMatrix4Mul34
    "brender/drivers/softrend/faceops.c": "OpTriangleRelightTwoSided",  # OpLineClip
    "game/spark.c": "SetMaterialPrelitCB IsOnNonCarHalf StopCarBeingIt DisposeFlames "
                    "GetVelocitiesFromMatrices ConditionalSmokeColumn DisposeKevStuff DrMatrix34Rotate "
                    "LoadInKevStuff DoSmokeColumn DisposeKevStuffCar CreateSmokeColumn2 "
                    "AFEModelUpdate",  # RenderRecordedSmokeCircles
    "game/world2.c": "ProcessModelFaceMaterials2 SetCarStorageTexturingLevel FUN_004e5f10",  # HasThisSuffix
    "game/world3.c": "ClearMatertrialSetFromStorageSpace LoadPixelmapsFromListFile "
                     "LoadModelsFromListFile",  # GetAdditionalFileName
}
# UNLABELED marks a second copy of an original function: reccmp does not score it
MARKER = re.compile(r"// (?:FUNCTION|UNLABELED): CARMA2_HW +0x([0-9a-fA-F]{8})\s*$")
C2_FN = re.compile(r"\bC2_FN\((\w+)\)")
INCLUDE = re.compile(r'^#include "(asm/[^"]+)"$', re.M)
CONDITIONAL = re.compile(r"\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b")
HEADER = ("/* Original assembly of %s. %s includes this file in place of the C body when C2_USE_ASM is set\n"
          " * (the exact build); it is not compiled on its own. */")


def read(path):
    """Lines of a source file and its line ending. Latin-1 keeps every byte."""
    with open(path, encoding="latin-1", newline="") as f:
        text = f.read()
    eol = "\r\n" if "\r\n" in text else "\n"
    return text.split(eol), eol


def write(path, lines, eol):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="latin-1", newline="") as f:
        f.write(eol.join(lines))


def inside_original(path):
    """Path of a C file below src/original, with forward slashes. Its assembly is in asm/<that path without .c>/."""
    return os.path.relpath(os.path.abspath(path), ORIGINAL).replace(os.sep, "/")


def load_asm(include):
    """Lines of an assembly file, named as in its #include."""
    return read(os.path.join(ORIGINAL, *include.split("/")))[0]


def without_c2_fn(lines):
    """The lines with C2_FN(name) replaced by the bare name."""
    return [C2_FN.sub(r"\1", line) for line in lines]


def function_name(signature):
    """The declared name: the identifier in front of the parameter list."""
    return re.search(r"(\w+)\s*\(", " ".join(without_c2_fn(signature))).group(1)


def c_signature(signature):
    """The signature of the C body: the same function, but an ordinary one."""
    return [re.sub(r"\bC2_NAKED ", "", line) for line in signature]


def skip_comments(lines, i):
    """The first line from i on that is not part of a comment."""
    while i < len(lines):
        if lines[i].startswith("/*"):
            while "*/" not in lines[i]:
                i += 1
        elif not lines[i].startswith("//"):
            break
        i += 1
    return i


def find_function(lines, i):
    """(signature, #ifndef, #else, #endif) line numbers of the two-body function marked on line i, or None."""
    start = j = skip_comments(lines, i + 1)
    while j < len(lines) and "{" not in lines[j]:
        if lines[j].startswith("#") or ";" in lines[j]:
            return None
        j += 1
    if j + 1 >= len(lines) or not lines[j].rstrip().endswith("{"):
        return None
    if lines[j + 1].strip() != "#ifndef CARPOCALYPSE2_MATCHING":
        return None
    depth, other = 0, None
    for k in range(j + 1, len(lines)):
        m = CONDITIONAL.match(lines[k])
        if not m:
            continue
        if m.group(1).startswith("if"):
            depth += 1
        elif depth == 1 and m.group(1) in ("else", "elif"):
            if other is not None or m.group(1) == "elif":
                return None
            other = k
        elif m.group(1) == "endif":
            depth -= 1
            if depth == 0:
                break
    else:
        return None
    # the closing brace has to follow directly: no code shared by both bodies
    if other is None or k + 1 >= len(lines) or lines[k + 1].rstrip() != "}":
        return None
    if not any("__asm" in line for line in lines[other:k]):
        return None
    return start, j + 1, other, k


def split(path, lines):
    """New lines of the C file, {include path: lines} of its assembly files, and the names of functions kept."""
    out, files, kept, i = [], {}, [], 0
    keep = KEEP.get(inside_original(path), "").split()
    directory = "asm/" + os.path.splitext(inside_original(path))[0]
    source = os.path.basename(path)
    while i < len(lines):
        m = MARKER.match(lines[i])
        found = find_function(lines, i) if m else None
        if not found:
            out.append(lines[i])
            i += 1
            continue
        start, first, other, last = found
        signature = lines[start:first]
        name = function_name(signature)
        if name in keep:
            kept.append(name)
            out += lines[i:last + 2]
            i = last + 2
            continue
        include = "%s/%s_%s.c" % (directory, m.group(1).lower(), name)
        assert include not in files, include
        files[include] = (HEADER % (name, source)).split("\n") + [lines[i]] + without_c2_fn(signature) + lines[other + 1:last] + ["}", ""]
        out += ["#ifdef C2_USE_ASM", '#include "%s"' % include, "#else", lines[i].replace("CARMA2_HW", "CARMA2_C")]
        out += lines[i + 1:start]  # comments between the marker and the function stay with the C
        out += c_signature(signature) + lines[first + 1:other] + ["}", "#endif"]
        i = last + 2
    return out, files, kept


def join(lines, load=load_asm):
    """The reverse of split. load(include path) returns the lines of an assembly file."""
    out, i = [], 0
    while i < len(lines):
        m = INCLUDE.match(lines[i + 1]) if lines[i] == "#ifdef C2_USE_ASM" else None
        if not m:
            out.append(lines[i])
            i += 1
            continue
        asm = load(m.group(1))
        start = next(n for n, line in enumerate(asm) if MARKER.match(line))
        brace = next(n for n in range(start, len(asm)) if asm[n].rstrip().endswith("{"))
        signature = asm[start + 1:brace + 1]
        begin = skip_comments(lines, i + 4)
        c_body = begin + len(signature)
        assert without_c2_fn(lines[begin:c_body]) == c_signature(signature), m.group(1)
        if lines[begin:c_body] != c_signature(signature):
            name = function_name(signature)
            signature = [re.sub(r"\b%s(?=\s*\()" % name, "C2_FN(%s)" % name, line) for line in signature]
        depth = 0
        for k in range(i, len(lines)):
            c = CONDITIONAL.match(lines[k])
            depth += 0 if not c else 1 if c.group(1).startswith("if") else -1 if c.group(1) == "endif" else 0
            if depth == 0:
                break
        assert asm[-2:] == ["}", ""] and lines[k - 1] == "}", m.group(1)
        out += [asm[start]] + lines[i + 4:begin] + signature + ["#ifndef CARPOCALYPSE2_MATCHING"] + lines[c_body:k - 1]
        out += ["#else"] + asm[brace + 1:-2] + ["#endif", "}"]
        i = k + 1
    return out


def joined_source(path):
    """Lines of a C file with both bodies of every function in place, wherever the assembly is kept, and every
    function under its plain name."""
    return without_c2_fn(join(read(path)[0]))


def sources(paths):
    """The C files among paths and below them, without the assembly files."""
    for path in paths:
        if os.path.isfile(path):
            yield path
        for folder, _, names in sorted(os.walk(path)):
            if not os.path.relpath(os.path.abspath(folder), ORIGINAL).startswith("asm"):
                yield from (os.path.join(folder, name) for name in sorted(names) if name.endswith(".c"))


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("paths", nargs="+")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true", help="only list what would be moved")
    mode.add_argument("--join", action="store_true", help="put the assembly back into the C files and delete its own files")
    args = parser.parse_args()
    total = 0
    for path in sources(args.paths):
        lines, eol = read(path)
        if args.join:
            joined = join(lines)
            if joined != lines:
                write(path, joined, eol)
                for include in INCLUDE.findall("\n".join(lines)):
                    os.remove(os.path.join(ORIGINAL, *include.split("/")))
                print("%s: joined" % path)
            continue
        out, files, kept = split(path, lines)
        total += len(files)
        if files or kept:
            print("%-50s %3d functions%s" % (path, len(files), ", kept: " + ", ".join(kept) if kept else ""))
        if args.check or not files:
            continue
        if join(out, lambda include: files.get(include) or load_asm(include)) != join(lines):
            sys.exit("%s: putting the assembly back does not give the original text; nothing written" % path)
        for include, text in files.items():
            write(os.path.join(ORIGINAL, *include.split("/")), text, eol)
        write(path, out, eol)
    if not args.join:
        print("%d functions %s" % (total, "can be moved" if args.check else "moved"))


if __name__ == "__main__":
    main()
