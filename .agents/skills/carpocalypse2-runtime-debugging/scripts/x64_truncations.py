"""List the places where a c2_common source truncates a pointer on x64 (or rebuilds one from a 32-bit int):
compiles the file with build64's own flags plus warnings C4311 / C4312 / C4302 / C4305 / C4047.
Use it when something crashes or misbehaves only in build64.

    python x64_truncations.py pedestrn.c powerups.c      (file names in src/carma2/common)

Not every hit is a bug. Address comparisons and random seeds cut both sides the same way. Values later used
as pointers (struct walks with hard-coded 4-byte-pointer strides, pointers kept in int / undefined4) are.
Needs build64 configured (it reads build64/build.ninja) and VS 18 (vcvars64)."""
import os
import re
import subprocess
import sys
import tempfile

repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..'))
ninja = open(os.path.join(repo, 'build64', 'build.ninja'), encoding='utf-8', errors='ignore').read()
vcvars = r'C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat'
scratch = tempfile.mkdtemp()
for f in sys.argv[1:]:
    m = re.search(r'build src\\carma2\\common\\CMakeFiles\\c2_common\.dir\\' + re.escape(f) + r'\.obj: .*?\n((?:  .*\n)+)', ninja)
    if m is None:
        print('%s: not in build64/build.ninja' % f)
        continue
    block = m.group(1)

    def get(k):
        g = re.search(r'  ' + k + r' = (.*)', block)
        return g.group(1) if g else ''
    src = os.path.join(repo, 'src', 'carma2', 'common', f)
    cmd = 'cl /nologo /c %s %s %s /w14311 /w14312 /w14302 /w14305 /w14047 /Fo%s "%s"' % (
        get('DEFINES'), get('INCLUDES'), get('FLAGS'), os.path.join(scratch, 'x.obj'), src)
    bat = os.path.join(scratch, 'x64trunc.bat')
    open(bat, 'w').write('@call "%s" >nul\r\n%s\r\n' % (vcvars, cmd))
    out = subprocess.run(['cmd', '/c', bat], capture_output=True, text=True, errors='ignore').stdout
    for line in out.splitlines():
        hit = re.search(r'(\w+\.c)\((\d+)\): warning (C4(311|312|302|305|047))', line)
        if hit:
            print('%s:%s %s' % (hit.group(1), hit.group(2), hit.group(3)))
