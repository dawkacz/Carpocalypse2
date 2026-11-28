"""Find decompiler-port locals that are separate scalars but used as one vector/array.

    python scalar_triples.py src/carma2/common/*.c

Ghidra-style ports often declare `float local_114; float local_110; float local_10c;` and then
pass `&local_114` (or `(br_vector3*)&local_114`) to a function that reads three floats. That only
worked because the original compiler put them next to each other on the stack. A modern
compiler may place them anywhere, so the callee reads unrelated values (this broke ground
contacts in FUN_00424270: cars were launched off bumps).

Reports every function where a scalar float/int local has its address cast to a vector/matrix/
array pointer, or is passed as `&local_X` where `local_X` is the first of a run of 2+ adjacent
scalar declarations. Each hit needs a look: a single `&t` output parameter is fine.
"""
import re
import sys

FUNC_START = re.compile(r"^[A-Za-z_][\w \t\*]*\b(\w+)\s*\([^;]*\)\s*\{\s*$")
SCALAR_DECL = re.compile(r"^\s*(?:float|br_scalar|int|tU32|tS32|undefined4|double)\s+(local_\w+|[a-z]Var\d+|v\w+)\s*;")
VECTOR_CAST = re.compile(r"\(\s*(?:br_vector[234]|br_matrix\d+|float|br_scalar|tVector3|br_vector3)\s*\*\s*\)\s*&\s*(\w+)\b(?!\s*\[)")
ADDR_ARG = re.compile(r"[(,]\s*&\s*(\w+)\b(?!\s*[\[.])")


def scan(path):
    lines = open(path, encoding="latin-1").read().split("\n")
    hits = []
    i = 0
    while i < len(lines):
        m = FUNC_START.match(lines[i])
        if not m:
            i += 1
            continue
        name = m.group(1)
        depth, j = 0, i
        scalars, order = {}, []
        body = []
        while j < len(lines):
            line = lines[j]
            if line.startswith("#else"):  # matching-build asm follows: stop at the C body
                break
            depth += line.count("{") - line.count("}")
            d = SCALAR_DECL.match(line)
            if d:
                scalars[d.group(1)] = j
                order.append(d.group(1))
            body.append((j, line))
            j += 1
            if depth == 0 and j > i + 1:
                break
        # first-of-a-run: a scalar declared directly before another scalar
        run_heads = {a for a, b in zip(order, order[1:]) if scalars[b] == scalars[a] + 1}
        for ln, line in body:
            for v in VECTOR_CAST.findall(line):
                if v in scalars:
                    hits.append((ln + 1, name, v, "address of scalar cast to a pointer type", line.strip()))
            for v in ADDR_ARG.findall(line):
                if v in run_heads and not VECTOR_CAST.search(line):
                    hits.append((ln + 1, name, v, "address of first scalar of an adjacent run passed", line.strip()))
        i = j + 1
    return hits


def main():
    total = 0
    for path in sys.argv[1:]:
        for ln, fn, var, why, text in scan(path):
            print("%s:%d: %s: %s (%s)\n    %s" % (path, ln, fn, var, why, text[:160]))
            total += 1
    print("%d candidate(s)" % total)


if __name__ == "__main__":
    main()
