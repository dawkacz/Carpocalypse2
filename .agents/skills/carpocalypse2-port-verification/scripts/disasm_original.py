"""Disassemble a function of the original CARMA2_HW.EXE (repo root, never committed).

Prefer carpocalypse2-capstone-lift/scripts/capstone_disasm.py: it also reports register
arguments, the ret pop, calls and jump tables. This script is the raw listing only.
Needs: pip install capstone pefile. usage: python disasm_original.py 0xADDR
Call-target names come from reccmp-report and can be wrong: check the address in the source."""
import json
import os
import re
import sys

import capstone
import pefile

repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..'))
pe = pefile.PE(os.path.join(repo, 'CARMA2_HW.EXE'))
base = pe.OPTIONAL_HEADER.ImageBase
report = json.load(open(os.path.join(repo, r'reccmp-report\report.json')))
data = report['data'] if 'data' in report else report
funcs = {int(e['address'], 16): e['name'] for e in data if 'address' in e}
starts = sorted(funcs)

names = dict(funcs)
for root, _, files in os.walk(os.path.join(repo, r'src\original')):
    for f in files:
        if not f.endswith('.c'):
            continue
        lines = open(os.path.join(root, f), encoding='latin-1').read().split('\n')
        for i, l in enumerate(lines):
            m = re.match(r'\s*// GLOBAL: CARMA2_HW (0x[0-9a-fA-F]+)', l)
            if m and i + 1 < len(lines):
                n = re.findall(r'([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])*\s*(?:=|;)', lines[i + 1])
                if n:
                    names.setdefault(int(m.group(1), 16), n[0])

addr = int(sys.argv[1], 16)
end = next((s for s in starts if s > addr), addr + 0x400)
rva = addr - base
code = pe.get_data(rva, end - addr)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
print('; %s 0x%x..0x%x' % (funcs.get(addr, '?'), addr, end))
for ins in md.disasm(code, addr):
    op = ins.op_str

    def sub(m):
        v = int(m.group(0), 16)
        if v in names:
            return names[v]
        for k in (v - 4, v - 8, v - 0xc):
            if k in names and k != v:
                return '%s+%d' % (names[k], v - k)
        return m.group(0)
    op = re.sub(r'0x[0-9a-f]{6,8}', sub, op)
    print('%08x  %-6s %s' % (ins.address, ins.mnemonic, op))
