"""Disassemble one function of an original Carmageddon II exe with Capstone.

The exe (CARMA2_HW.EXE by default) sits untracked in the repo root. Never commit it.
Addresses are the original virtual addresses from // FUNCTION: CARMA2_HW comments
and reccmp-report. Capstone is given those VAs; the bytes are read at
RVA = VA - ImageBase.

    python capstone_disasm.py 0x41ff20
    python capstone_disasm.py 0x41ff20 --detail
    python capstone_disasm.py 0x41ff20 --summary

Needs: pip install capstone pefile
Call-target names come from reccmp-report and can be wrong: check the address
in the source before trusting one. A name on a call is a hint, not a prototype.
"""
import argparse
import json
import os
import re
import struct
import sys

import capstone
import capstone.x86
import pefile

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..'))
HEX_IMM = re.compile(r'0x[0-9a-fA-F]{5,8}')
# mov/lea/pop overwrite a register. xor reg, reg and sub reg, reg do too.
OVERWRITE = {'mov', 'lea', 'pop'}


def parse_va(text):
    text = text.strip().lower()
    if text.startswith('0x'):
        return int(text, 16)
    return int(text, 16)


def load_names(repo):
    """Function VAs from reccmp-report, globals from // GLOBAL markers, import VA from the IAT."""
    names = {}
    report_path = os.path.join(repo, 'reccmp-report', 'report.json')
    if os.path.isfile(report_path):
        report = json.load(open(report_path, encoding='utf-8'))
        data = report['data'] if isinstance(report, dict) and 'data' in report else report
        for entry in data:
            if 'address' in entry and 'name' in entry:
                names[int(entry['address'], 16)] = entry['name']
    else:
        print('warning: reccmp-report/report.json missing; calls stay numeric', file=sys.stderr)
    src = os.path.join(repo, 'src', 'original')
    if os.path.isdir(src):
        for root, _, files in os.walk(src):
            for filename in files:
                if not filename.endswith('.c'):
                    continue
                lines = open(os.path.join(root, filename), encoding='latin-1').read().split('\n')
                for i, line in enumerate(lines):
                    match = re.match(r'\s*// GLOBAL: CARMA2_HW (0x[0-9a-fA-F]+)', line)
                    if match and i + 1 < len(lines):
                        found = re.findall(r'([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])*\s*(?:=|;)', lines[i + 1])
                        if found:
                            names.setdefault(int(match.group(1), 16), found[0])
    return names


def add_imports(pe, names):
    if not hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
        return
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        for imp in entry.imports:
            if imp.address and imp.name:
                names.setdefault(imp.address, imp.name.decode('ascii', 'replace'))


def lookup(names, value):
    if value in names:
        return names[value]
    for delta in (4, 8, 0xc):
        if value - delta in names:
            return '%s+%d' % (names[value - delta], delta)
    return None


def substitute(names, op_str):
    def repl(match):
        value = int(match.group(0), 16)
        name = lookup(names, value)
        return name if name else match.group(0)
    return HEX_IMM.sub(repl, op_str)


def regs_of_mem(op):
    regs = []
    if op.mem.base:
        regs.append(op.mem.base)
    if op.mem.index:
        regs.append(op.mem.index)
    return regs


def reads_and_writes(ins):
    """Intel syntax: operand 0 is the destination, except for compares, pushes and branches."""
    reads, writes = [], []
    if not ins.operands:
        return reads, writes
    mnem = ins.mnemonic
    writes_dest = (
        mnem not in ('cmp', 'test', 'push', 'call', 'jmp')
        and not mnem.startswith('j')
        and not mnem.startswith('ret')
        and not mnem.startswith('f')
        and not mnem.startswith('loop')
    )
    for index, op in enumerate(ins.operands):
        if op.type == capstone.x86.X86_OP_REG:
            if index == 0 and writes_dest:
                writes.append(op.reg)
                overwritten = mnem in OVERWRITE or (
                    mnem in ('xor', 'sub')
                    and len(ins.operands) == 2
                    and ins.operands[1].type == capstone.x86.X86_OP_REG
                    and ins.operands[1].reg == op.reg
                )
                if not overwritten:
                    reads.append(op.reg)
            else:
                reads.append(op.reg)
        elif op.type == capstone.x86.X86_OP_MEM:
            reads.extend(regs_of_mem(op))
            if index == 0 and writes_dest:
                pass
    return reads, writes


def mem_text(ins, op, md):
    base = md.reg_name(op.mem.base) if op.mem.base else None
    index = md.reg_name(op.mem.index) if op.mem.index else None
    parts = []
    if base:
        parts.append('base=' + base)
    if index:
        parts.append('index=%s*%d' % (index, op.mem.scale))
    parts.append('disp=' + hex(op.mem.disp))
    return ' '.join(parts)


def table_count(insns, jmp_index, index_reg):
    """Entries implied by the cmp just before `jmp [reg*4 + table]`.

    `cmp reg, N` / `ja default` takes N+1 slots (0..N). `jae` takes N slots (0..N-1).
    """
    window = insns[max(0, jmp_index - 12):jmp_index]
    for index, ins in enumerate(window):
        if ins.mnemonic != 'cmp' or len(ins.operands) < 2:
            continue
        reg, imm = ins.operands[0], ins.operands[1]
        if reg.type != capstone.x86.X86_OP_REG or reg.reg != index_reg:
            continue
        if imm.type != capstone.x86.X86_OP_IMM or not 0 <= imm.imm <= 64:
            continue
        branch = next((item.mnemonic for item in window[index + 1:] if item.mnemonic.startswith('j')), None)
        if branch in ('jae', 'jge', 'jnb', 'jnl'):
            return imm.imm
        return imm.imm + 1
    return None


def read_table(pe, base, image_end, table_va, count, fn_lo, fn_hi):
    raw = pe.get_data(table_va - base, (count or 64) * 4)
    entries = []
    limit = count if count else 64
    for i in range(limit):
        if i * 4 + 4 > len(raw):
            break
        target = struct.unpack_from('<I', raw, i * 4)[0]
        inside = fn_lo <= target < fn_hi
        in_image = base <= target < image_end
        if count is None and not inside and not (in_image and i == 0):
            break
        if count is None and not inside:
            break
        entries.append(target)
    return entries


def disassemble(md, code, va):
    """Linear sweep that resumes after a byte Capstone refuses, instead of stopping the function."""
    insns = []
    offset = 0
    while offset < len(code):
        chunk = list(md.disasm(code[offset:], va + offset))
        if not chunk:
            offset += 1
            continue
        insns.extend(chunk)
        consumed = (chunk[-1].address + chunk[-1].size) - (va + offset)
        if consumed <= 0:
            break
        offset += consumed
    return insns


def incoming(insns, md, reg_id):
    """'arg' if reg is read before anything overwrites it, else 'unused' or 'written'."""
    for ins in insns[:40]:
        reads, writes = reads_and_writes(ins)
        if reg_id in reads:
            return 'arg'
        if reg_id in writes:
            return 'written'
    return 'unused'


def uses_frame_pointer(insns):
    """True when the prologue is `mov ebp, esp`. Otherwise ebp is a local or a saved pointer."""
    for ins in insns[:24]:
        if ins.mnemonic != 'mov' or len(ins.operands) != 2:
            continue
        dest, src = ins.operands
        if dest.type != capstone.x86.X86_OP_REG or src.type != capstone.x86.X86_OP_REG:
            continue
        if ins.reg_name(dest.reg) == 'ebp' and ins.reg_name(src.reg) == 'esp':
            return True
    return False


def frame_bytes(insns):
    for ins in insns[:24]:
        if ins.mnemonic == 'sub' and len(ins.operands) == 2:
            dest, imm = ins.operands
            if dest.type == capstone.x86.X86_OP_REG and imm.type == capstone.x86.X86_OP_IMM:
                if ins.reg_name(dest.reg) == 'esp':
                    return imm.imm
    return None


def stack_slots(insns):
    slots = []
    for ins in insns:
        for op in ins.operands:
            if op.type != capstone.x86.X86_OP_MEM or not op.mem.base:
                continue
            if ins.reg_name(op.mem.base) != 'ebp':
                continue
            if op.mem.disp not in slots:
                slots.append(op.mem.disp)
    return slots


def main():
    parser = argparse.ArgumentParser(description='Disassemble one original-exe function with Capstone.')
    parser.add_argument('address', help='virtual address, e.g. 0x41ff20 (// FUNCTION: CARMA2_HW)')
    parser.add_argument('--detail', action='store_true', help='print base/index/disp for every memory operand')
    parser.add_argument('--summary', action='store_true', help='print only the header: args, frame, calls, tables')
    parser.add_argument('--exe', default='CARMA2_HW.EXE', help='exe in the repo root (default CARMA2_HW.EXE)')
    parser.add_argument('--end', help='stop VA, instead of the next function in reccmp-report')
    args = parser.parse_args()

    exe_path = os.path.join(REPO, args.exe)
    if not os.path.isfile(exe_path):
        sys.exit('missing %s (untracked, repo root; do not commit it)' % exe_path)

    pe = pefile.PE(exe_path)
    base = pe.OPTIONAL_HEADER.ImageBase
    image_end = base + pe.OPTIONAL_HEADER.SizeOfImage
    names = load_names(REPO)
    add_imports(pe, names)
    starts = sorted(va for va in names if base <= va < image_end)

    va = parse_va(args.address)
    if not (base <= va < image_end):
        sys.exit('0x%x is outside %s (ImageBase 0x%x, size 0x%x)' % (va, args.exe, base, image_end - base))
    if args.end:
        end = parse_va(args.end)
    else:
        end = next((start for start in starts if start > va), va + 0x400)
    if end <= va:
        sys.exit('--end must be above the start')

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    code = pe.get_data(va - base, end - va)
    insns = disassemble(md, code, va)

    ecx = capstone.x86.X86_REG_ECX
    edx = capstone.x86.X86_REG_EDX
    tables = []
    for index, ins in enumerate(insns):
        if ins.mnemonic != 'jmp' or not ins.operands:
            continue
        op = ins.operands[0]
        if op.type != capstone.x86.X86_OP_MEM or not op.mem.index or op.mem.scale != 4:
            continue
        table_va = op.mem.disp & 0xffffffff
        if not (base <= table_va < image_end):
            continue
        count = table_count(insns, index, op.mem.index)
        entries = read_table(pe, base, image_end, table_va, count, va, end)
        tables.append((table_va, ins.reg_name(op.mem.index), entries))

    def table_at(addr):
        for table_va, _, entries in tables:
            if entries and table_va <= addr < table_va + len(entries) * 4:
                return table_va
        return None

    calls = []
    call_counts = {}
    for ins in insns:
        if ins.mnemonic != 'call' or not ins.operands:
            continue
        op = ins.operands[0]
        if op.type != capstone.x86.X86_OP_IMM:
            continue
        target = op.imm & 0xffffffff
        if target not in call_counts:
            calls.append(target)
        call_counts[target] = call_counts.get(target, 0) + 1

    ret_pop = None
    for ins in insns:
        if not ins.mnemonic.startswith('ret'):
            continue
        pop = ins.operands[0].imm if ins.operands else 0
        ret_pop = pop if ret_pop is None else max(ret_pop, pop)

    name = names.get(va, '?')
    file_off = pe.get_offset_from_rva(va - base)
    print('; %s  VA 0x%x..0x%x  RVA 0x%x  file+0x%x  %s' % (name, va, end, va - base, file_off, args.exe))
    print('; ImageBase 0x%x. The C prototype in the source wins over the register guess.' % base)
    print('; incoming: ecx=%s edx=%s' % (incoming(insns, md, ecx), incoming(insns, md, edx)))
    frame = frame_bytes(insns)
    if frame is not None:
        print('; frame: sub esp, 0x%x' % frame)
    if ret_pop:
        print('; ret 0x%x: callee pops stack args (fastcall/stdcall), not cdecl' % ret_pop)
    if uses_frame_pointer(insns):
        slots = stack_slots(insns)
        if slots:
            print('; stack via ebp: ' + ' '.join(hex(slot) for slot in slots))
    else:
        print('; no mov ebp, esp: [ebp+disp] is a pointer, not a stack slot. [esp+disp] moves after every push.')
    if calls:
        print('; calls:')
        for target in calls:
            extra = ' x%d' % call_counts[target] if call_counts[target] > 1 else ''
            print(';   0x%x %s%s' % (target, lookup(names, target) or '?', extra))
    for table_va, reg, entries in tables:
        print('; jump table 0x%x via %s, %d entries' % (table_va, reg, len(entries)))
        for i, target in enumerate(entries):
            print(';   [%d] 0x%x %s' % (i, target, lookup(names, target) or ''))

    if args.summary:
        return

    printed_tables = set()
    for ins in insns:
        table_va = table_at(ins.address)
        if table_va is not None:
            if table_va not in printed_tables:
                print('; (jump table at 0x%x decoded above, not as instructions)' % table_va)
                printed_tables.add(table_va)
            continue
        print('%08x  %-8s %s' % (ins.address, ins.mnemonic, substitute(names, ins.op_str)))
        if args.detail:
            for op in ins.operands:
                if op.type == capstone.x86.X86_OP_MEM:
                    print(';         mem %s' % mem_text(ins, op, md))


if __name__ == '__main__':
    main()
