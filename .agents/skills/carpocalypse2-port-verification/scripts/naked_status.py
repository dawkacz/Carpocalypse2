"""Which naked (C2_NAKED) functions have a C body that no C-vs-asm bench covers yet.

    python .agents/skills/carpocalypse2-port-verification/scripts/naked_status.py            # per-file summary
    python .agents/skills/carpocalypse2-port-verification/scripts/naked_status.py physics.c  # one file, leaves first

A naked function keeps the original asm for the matching build and a C body for every other build,
so the C is what the game runs, while reccmp scores only the asm. A function counts as covered when
an `ASM_<name>` appears in any `tests/asm_*.c`. For one file it lists the uncovered
functions sorted by how many distinct callees their asm has (leaves first: the cheapest to bench),
with the asm length and the callees.
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from extract_asm import joined_source  # noqa: E402

SKIP = {"_ftol", "_CIsqrt", "_CIfmod", "_CIatan2", "_chkstk"}


def covered_names():
    names = set()
    for path in glob.glob(os.path.join(ROOT, "tests", "asm_*.c")):
        names |= set(re.findall(r"ASM_(\w+)", open(path, encoding="latin-1").read()))
    return names


def naked_functions(path):
    """(name, asm line count, callees) for each C2_NAKED function with an asm body."""
    lines = joined_source(path)
    out, i = [], 0
    while i < len(lines):
        m = re.match(r"^[^\n]*C2_NAKED[^\n]*?(\w+)\([^\n]*\)\s*\{\s*$", lines[i])
        if not m:
            i += 1
            continue
        j = i
        while j < len(lines) and "__asm {" not in lines[j]:
            j += 1
        k = j
        while k < len(lines) and lines[k].strip() != "#endif":
            k += 1
        body = "\n".join(lines[j:k])
        calls = sorted(set(re.findall(r"call\s+([A-Za-z_]\w*)", body)) - SKIP)
        # `call L<addr>` is the function calling its own entry label (recursion)
        calls = [c for c in calls if not re.match(r"L[0-9a-f]{6,8}$", c)]
        out.append((m.group(1), k - j, calls))
        i = k + 1
    return out


def main():
    covered = covered_names()
    files = sorted(glob.glob(os.path.join(ROOT, "src", "original", "game", "*.c")))
    if len(sys.argv) > 1:
        path = next((f for f in files if os.path.basename(f) == sys.argv[1]), None)
        if path is None:
            sys.exit("no such file in src/original/game: %s" % sys.argv[1])
        rows = [r for r in naked_functions(path) if r[0] not in covered]
        for name, size, calls in sorted(rows, key=lambda r: (len(r[2]), r[1])):
            print("%-44s asm %5d  calls %s" % (name, size, ", ".join(calls) or "-"))
        print("%d uncovered" % len(rows))
        return
    total = done = 0
    for path in files:
        rows = naked_functions(path)
        if not rows:
            continue
        n_done = sum(1 for r in rows if r[0] in covered)
        total += len(rows)
        done += n_done
        print("%-24s %4d naked, %4d covered" % (os.path.basename(path), len(rows), n_done))
    print("total %d naked, %d covered by C-vs-asm benches" % (total, done))


if __name__ == "__main__":
    main()
