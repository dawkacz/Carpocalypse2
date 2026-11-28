"""Map Function+offset (from a crash or a hang sample) to the C source line.

    python listing.py build32 src\\carma2\\common\\world3.c MungeTrackModel 0x2d8 [0x2c0 ...]

Recompiles that one source file with exactly the flags build32's build.ninja uses, writing an
MSVC listing (/FAc), then prints the source line and the instructions around each offset.
Offsets only line up if the build you crashed in is the build you list (rebuild first if the
source changed since). Needs MSVC: --vcvars points at vcvars32.bat for 32-bit builds.

Also works for any .c file containing naked asm (e.g. a generated harness): pass --plain to
compile with no project flags, and use the function name as the listing shows it.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile

DEFAULT_VCVARS32 = r"C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars32.bat"


def ninja_flags(build_dir, source):
    """DEFINES/FLAGS/INCLUDES of the build edge that compiles `source`."""
    lines = open(os.path.join(build_dir, "build.ninja"), encoding="latin-1").read().split("\n")
    want = os.path.normcase(os.path.abspath(source))
    for i, line in enumerate(lines):
        if not line.startswith("build ") or ".obj:" not in line:
            continue
        parts = line.split(" ")
        if len(parts) < 4:
            continue
        src = parts[3].replace("$:", ":").replace("$ ", " ")
        if os.path.normcase(os.path.abspath(src)) != want:
            continue
        flags = []
        for var in lines[i + 1:i + 12]:
            m = re.match(r"\s+(DEFINES|FLAGS|INCLUDES) = (.*)", var)
            if m:
                flags.append(m.group(2))
            elif var and not var.startswith(" "):
                break
        return " ".join(flags)
    sys.exit("no build edge for %s in %s/build.ninja" % (source, build_dir))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("build_dir")
    ap.add_argument("source")
    ap.add_argument("function", help="C name, e.g. MungeTrackModel")
    ap.add_argument("offsets", nargs="+", help="hex offsets inside the function")
    ap.add_argument("--vcvars", default=DEFAULT_VCVARS32)
    ap.add_argument("--plain", action="store_true", help="compile without project flags")
    ap.add_argument("--context", type=int, default=3, help="instructions shown around each offset")
    a = ap.parse_args()

    source = os.path.abspath(a.source)
    flags = "/O2" if a.plain else ninja_flags(a.build_dir, source)
    tmp = tempfile.mkdtemp(prefix="c2listing_")
    cod = os.path.join(tmp, "out.cod")
    bat = os.path.join(tmp, "build.bat")
    with open(bat, "w") as f:
        f.write('@call "%s" >nul\n' % a.vcvars)
        f.write('cd /d "%s"\n' % tmp)
        f.write('cl /nologo /c %s /FAc /Fa"%s" /Fo"%s" "%s"\n' % (flags, cod, os.path.join(tmp, "out.obj"), source))
    r = subprocess.run(["cmd", "/c", bat], capture_output=True, text=True, errors="replace")
    if not os.path.exists(cod):
        sys.exit("compile failed:\n" + r.stdout[-3000:] + r.stderr[-2000:])

    src_lines = open(source, encoding="latin-1").read().split("\n")
    lst = open(cod, encoding="latin-1").read().split("\n")
    start = next((i for i, l in enumerate(lst) if re.match(r"_?%s(@\d+)? PROC" % re.escape(a.function), l)), None)
    if start is None:
        sys.exit("function %s not found in listing" % a.function)
    ins = []  # (offset, source_line, text)
    cur = None
    for l in lst[start:]:
        m = re.match(r"; Line (\d+)", l)
        if m:
            cur = int(m.group(1))
            continue
        m = re.match(r"^  ([0-9a-f]{5})\t[0-9a-f ]*\t\s*(.*)$", l)
        if m:
            ins.append((int(m.group(1), 16), cur, m.group(2).strip()))
        if re.match(r"_?%s(@\d+)? ENDP" % re.escape(a.function), l):
            break
    for off_s in a.offsets:
        off = int(off_s, 16)
        idx = max((i for i, (o, _, _) in enumerate(ins) if o <= off), default=None)
        if idx is None:
            print("+0x%x: before the first instruction" % off)
            continue
        line = ins[idx][1]
        print("+0x%x -> %s:%s   %s" % (off, os.path.basename(source), line,
                                       src_lines[line - 1].strip() if line else "?"))
        for o, l, t in ins[max(0, idx - a.context):idx + a.context + 1]:
            print("    %s %05x  %-50s (line %s)" % (">>" if o == ins[idx][0] else "  ", o, t[:50], l))


if __name__ == "__main__":
    main()
