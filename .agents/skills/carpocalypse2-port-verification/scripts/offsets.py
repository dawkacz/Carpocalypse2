"""Print struct sizes and field offsets as the 32-bit compiler lays them out.

    python offsets.py tRace_list_spec.count_opponents tRace_list_spec.group sizeof:tRace_list_spec
    python offsets.py "tPhysics_object.transform_matrix" "tCar_spec.car_crush_spec" --x64

C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET is a no-op outside the matching build, so a wrong field
name silently compiles. Use this to check every offset you read out of the asm
(e.g. `mov eax, [ecx + 0x18d4]`) against the field you wrote in C. Nested fields work
(a.b.c); array elements do not (offsetof with [i] is not a constant in MSVC) - take the
array's offset and add i * element size yourself.
"""
import argparse
import os
import subprocess
import sys
import tempfile

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
VCVARS32 = r"C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars32.bat"
VCVARS64 = r"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
INCLUDES = ["src/carma2/include", "src/brender/include", "src/carma2/hooks", "src/carma2/s3/include",
            "src/carma2/common"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("items", nargs="+", help="Type.field[.sub] or sizeof:Type")
    ap.add_argument("--x64", action="store_true", help="64-bit layout instead")
    ap.add_argument("--vcvars")
    ap.add_argument("--repo", default=REPO)
    a = ap.parse_args()

    lines = ['#include "carpocalypse2_types.h"', "#include <stdio.h>", "#include <stddef.h>", "int main(void) {"]
    for it in a.items:
        if it.startswith("sizeof:"):
            t = it[7:]
            lines.append('printf("sizeof(%s) = 0x%%x\\n", (unsigned)sizeof(%s));' % (t, t))
        else:
            t, _, field = it.partition(".")
            lines.append('printf("%s = 0x%%x\\n", (unsigned)offsetof(%s, %s));' % (it, t, field))
    lines += ["return 0;", "}"]
    tmp = tempfile.mkdtemp(prefix="c2offsets_")
    open(os.path.join(tmp, "o.c"), "w").write("\n".join(lines) + "\n")
    inc = " ".join('/I"%s"' % os.path.join(a.repo, p) for p in INCLUDES)
    vcvars = a.vcvars or (VCVARS64 if a.x64 else VCVARS32)
    bat = os.path.join(tmp, "b.bat")
    open(bat, "w").write('@call "%s" >nul\ncd /d "%s"\ncl /nologo %s o.c\n' % (vcvars, tmp, inc))
    r = subprocess.run(["cmd", "/c", bat], capture_output=True, text=True, errors="replace")
    exe = os.path.join(tmp, "o.exe")
    if not os.path.exists(exe):
        sys.exit("compile failed:\n" + r.stdout[-3000:])
    sys.stdout.write(subprocess.run([exe], capture_output=True, text=True).stdout)


if __name__ == "__main__":
    main()
