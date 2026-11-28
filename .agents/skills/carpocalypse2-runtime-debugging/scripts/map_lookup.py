"""Translate between addresses and symbols using the linker map.

    python map_lookup.py build32\\carpocalypse2.map 0xdc753          # crash offset (RVA) from the event log
    python map_lookup.py build32\\carpocalypse2.map --static 0x4dc753 # static address (base 0x400000)
    python map_lookup.py build32\\carpocalypse2.map --sym gList_collision_infos

Windows' Application log (event 1000) reports the fault as an offset from the module base,
i.e. an RVA: pass it as the first form.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from memlib import Map, PREFERRED_BASE  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("map")
    ap.add_argument("rva", nargs="?", help="offset from module base, e.g. 0xdc753")
    ap.add_argument("--static", help="static address, e.g. 0x4dc753")
    ap.add_argument("--sym", help="symbol name, with or without leading underscore")
    a = ap.parse_args()
    m = Map(a.map)
    if a.sym:
        addr = m.sym(a.sym)
        print("%s = 0x%08x (rva 0x%x)" % (a.sym, addr, addr - PREFERRED_BASE))
    else:
        addr = int(a.static, 16) if a.static else int(a.rva, 16) + PREFERRED_BASE
        print(m.lookup(addr) or "0x%08x is not in the exe's code" % addr)


if __name__ == "__main__":
    main()
