"""Compare every `// GLOBAL: CARMA2_HW 0x...` float/double constant in the C sources with the bytes
at that address in the original exe.

    python .agents/skills/carpocalypse2-port-verification/scripts/check_constants.py [CARMA2_HW.EXE]

A wrong constant is invisible to reccmp's function scores, yet the C reads it directly, and the
asm in differential tests links the native symbol too (found: gUNK_0058a038 = -0.002f where the
original holds -0.005). Doubles that differ only in the last digit of a shortened literal are
ignored; floats must match bit for bit. Exit code 1 if anything differs.
"""
import glob
import os
import re
import struct
import sys

import pefile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
PATTERN = re.compile(r"//\s*GLOBAL: CARMA2_HW (0x[0-9a-fA-F]+)\s*\n\s*(?:static\s+)?(?:const\s+)?"
                     r"(float|double|br_scalar|tF32)\s+(\w+)\s*=\s*([^;]+);")


def main():
    exe = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "CARMA2_HW.EXE")
    pe = pefile.PE(exe, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    checked = bad = 0
    for path in glob.glob(os.path.join(ROOT, "src", "original", "**", "*.c"), recursive=True):
        text = open(path, encoding="utf-8", errors="replace").read()
        for m in PATTERN.finditer(text):
            addr, typ, name, literal = int(m.group(1), 16), m.group(2), m.group(3), m.group(4).strip()
            try:
                value = float(eval(re.sub(r"(?<=[0-9.])[fF]\b", "", literal), {}))
            except Exception:
                continue  # not a plain numeric literal
            size, fmt = (8, "<d") if typ == "double" else (4, "<f")
            raw = pe.get_data(addr - base, size).ljust(size, b"\0")
            checked += 1
            if struct.pack(fmt, value) == raw:
                continue
            original = struct.unpack(fmt, raw)[0]
            if size == 8 and abs(original - value) <= abs(original) * 1e-15:
                continue
            bad += 1
            print("%s: %s @0x%x %s: port %s, original %r" % (os.path.relpath(path, ROOT), name, addr, typ,
                                                             literal, original))
    print("checked %d constants, %d differ" % (checked, bad))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
