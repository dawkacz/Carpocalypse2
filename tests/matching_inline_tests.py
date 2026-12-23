"""Plain `inline` check for the sources the matching build compiles (ctest: matching_inline_tests).

Invariant: no function in these directories is declared with C99 `inline`; they use `__inline`, which
Visual C++ 5, gcc and clang all accept. The matching build is the only one that rejects `inline`, and few
people can run it locally. Regression: `static inline` in `zsrmacro.h` broke the exact build of
`heap.c` in December 2026.

Port-only code (`#ifndef CARPOCALYPSE2_MATCHING`) is held to the same rule, so a helper keeps compiling
when it moves out of such a block.

Runs without game data or a compiler: a line-based scan for declarations that start with `inline`,
`static inline` or `extern inline`.
"""
import glob
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
DIRECTORIES = [
    "src/original/game",
    "src/original/include",
    "src/original/win32",
    "src/original/s3",
    "src/original/brender/core",
    "src/original/brender/include",
    "src/original/brender/drivers/d3d",
    "src/original/brender/drivers/ddi",
    "src/original/brender/drivers/softrend",
]
PLAIN_INLINE = re.compile(r"^\s*(?:(?:static|extern)\s+)?inline\b")


def main():
    # The pattern itself: catches the regression, accepts the spelling the sources use.
    assert PLAIN_INLINE.match("static inline int SoftrendOrderTableBucket(br_scalar pDepth) {")
    assert not PLAIN_INLINE.match("static __inline int SoftrendOrderTableBucket(br_scalar pDepth) {")

    failures = 0
    for directory in DIRECTORIES:
        paths = [path for extension in ("c", "h")
                 for path in glob.glob(os.path.join(ROOT, directory, "**", "*." + extension), recursive=True)]
        if not paths:
            print("FAIL: no sources in %s; source layout changed?" % directory)
            failures += 1
        for path in sorted(paths):
            with open(path, errors="ignore") as handle:
                for number, line in enumerate(handle, 1):
                    if PLAIN_INLINE.match(line):
                        failures += 1
                        print("FAIL: %s:%d: use __inline, Visual C++ 5 has no inline: %s"
                              % (os.path.relpath(path, ROOT), number, line.strip()))
    if failures:
        return 1
    print("OK: no plain inline in %d directories" % len(DIRECTORIES))
    return 0


if __name__ == "__main__":
    sys.exit(main())
