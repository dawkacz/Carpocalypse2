"""Cross-file extern declaration check for the game core (ctest: extern_decl_tests).

Invariant: a global that is defined or declared as a pointer anywhere in `src/original/game`,
`src/original/s3/src` or `src/mods` is never declared with an integer type in another file. Decompiled code often
re-declares globals locally as `int`/`tU32`/`undefined4`; on 32-bit that is harmless, but on 64-bit
the pointer is cut to 32 bits on every use. Regression: `interface-changecar.c` declared
`extern int gEffects_outlet;` (a `tS3_outlet*`), so clicking "next car" in the Change Car menu crashed
in S3AllocateChannel on 64-bit builds.

Runs without game data or a compiler: a line-based scan of declarations of the form
`[extern] <type> [*...] g<Name>[...];`.
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
SOURCES = ["src/original/game/*.c", "src/original/game/*.h", "src/original/s3/src/*.c", "src/mods/*/*.c", "src/mods/*/*.h"]
INTEGER_TYPES = {"int", "tU32", "tS32", "undefined4", "br_uint_32", "br_int_32", "long", "unsigned"}

EXTERN = re.compile(r"^\s*extern\s+(?:const\s+)?([A-Za-z_]\w*)\s*(\**)\s*(g[A-Za-z0-9_]+)\s*(\[[^\]]*\])?\s*;")
DEFINITION = re.compile(r"^(?:static\s+)?([A-Za-z_]\w*)\s*(\**)\s*(g[A-Za-z0-9_]+)\s*(\[[^\]]*\])?\s*(=|;)")


def collect():
    """Return {global name: {(type, 'file:line')}} for every top-level declaration found."""
    decls = collections.defaultdict(set)
    for pattern in SOURCES:
        for path in sorted(glob.glob(os.path.join(ROOT, pattern))):
            with open(path, errors="ignore") as handle:
                for number, line in enumerate(handle, 1):
                    match = EXTERN.match(line)
                    if match is None and not line.lstrip().startswith(("return", "extern", "typedef")):
                        match = DEFINITION.match(line)
                    if match is None:
                        continue
                    kind = match.group(1) + match.group(2) + ("[]" if match.group(4) else "")
                    decls[match.group(3)].add((kind, "%s:%d" % (os.path.basename(path), number)))
    return decls


def main():
    decls = collect()
    if len(decls) < 100:
        print("FAIL: scanned only %d globals; source layout changed?" % len(decls))
        return 1
    failures = 0
    for name, seen in sorted(decls.items()):
        kinds = {kind for kind, _ in seen}
        if any("*" in kind for kind in kinds) and any(kind in INTEGER_TYPES for kind in kinds):
            failures += 1
            print("FAIL: %s is a pointer but declared as an integer: %s" % (name, sorted(seen)))
    if failures:
        return 1
    print("OK: %d globals, no pointer declared as an integer" % len(decls))
    return 0


if __name__ == "__main__":
    sys.exit(main())
