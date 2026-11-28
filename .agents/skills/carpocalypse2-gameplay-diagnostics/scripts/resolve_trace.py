"""Annotate a c2_trace.log (from assets/c2_trace.h) with the function each caller RVA belongs to.

    python resolve_trace.py build32\\c2_trace.log build32\\carpocalypse2.map [--grep powerup]

Each "rva 0010c4f1" becomes "rva 0010c4f1 (MungeKeyboardPowerup+0x51)". Rebuilding changes the
addresses, so resolve against the map of the build that wrote the log.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                "..", "..", "carpocalypse2-runtime-debugging", "scripts"))
from memlib import Map, PREFERRED_BASE  # noqa: E402

RVA = re.compile(r"\brva ([0-9a-fA-F]{8})\b")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("map")
    ap.add_argument("--grep", help="only lines containing this text")
    a = ap.parse_args()

    m = Map(a.map)
    cache = {}

    def name(match):
        rva = int(match.group(1), 16)
        if rva not in cache:
            cache[rva] = m.lookup(PREFERRED_BASE + rva) or "?"
        return "%s (%s)" % (match.group(0), cache[rva])

    for line in open(a.log, encoding="latin-1"):
        if a.grep and a.grep not in line:
            continue
        sys.stdout.write(RVA.sub(name, line))


if __name__ == "__main__":
    main()
