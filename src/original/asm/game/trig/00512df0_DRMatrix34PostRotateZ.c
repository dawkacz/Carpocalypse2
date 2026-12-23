/* Original assembly of DRMatrix34PostRotateZ. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00512df0
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34PostRotateZ(br_matrix34* mat, br_angle rz) {
    __asm {
            push ecx
            mov word ptr [esp], dx
            push esi
            mov eax, dword ptr [esp + 4]
            mov esi, ecx
            and eax, 0xffff
            push edi
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            _emit 0xdc
        _emit 0x0d
        _emit 0x18
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            call _ftol
            mov ecx, eax
            test ecx, ecx
            jge L00512e2c
            neg eax
            cdq
            mov edi, 0x168
            idiv edi
            mov eax, edi
            sub eax, edx
            jmp L00512e36
    L00512e2c:
            cdq
            mov edi, 0x168
            idiv edi
            mov eax, edx
    L00512e36:
            cmp eax, 0x10e
            jle L00512e51
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512e81
    L00512e51:
            cmp eax, 0xb4
            jle L00512e63
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L00512e81
    L00512e63:
            cmp eax, 0x5a
            jle L00512e7a
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L00512e81
    L00512e7a:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L00512e81:
            test ecx, ecx
            mov eax, ecx
            jge L00512e97
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00512ea1
    L00512e97:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00512ea1:
            cmp eax, 0x10e
            jle L00512eb1
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L00512eec
    L00512eb1:
            cmp eax, 0xb4
            jle L00512ecc
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512eec
    L00512ecc:
            cmp eax, 0x5a
            jle L00512edc
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L00512eec
    L00512edc:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L00512eec:
            fst dword ptr [mattmp2__trig]
            fld st(1)
            push offset mattmp2__trig
            push esi
            fstp dword ptr [mattmp2__trig+0x4]
            fxch st(1)
            fchs
            fstp dword ptr [mattmp2__trig+0xc]
            push offset mattmp1__trig
            mov dword ptr [mattmp2__trig+0x8], 0
            fstp dword ptr [mattmp2__trig+0x10]
            mov dword ptr [mattmp2__trig+0x14], 0
            mov dword ptr [mattmp2__trig+0x18], 0
            mov dword ptr [mattmp2__trig+0x1c], 0
            mov dword ptr [mattmp2__trig+0x20], 0x3f800000
            mov dword ptr [mattmp2__trig+0x24], 0
            mov dword ptr [mattmp2__trig+0x28], 0
            mov dword ptr [mattmp2__trig+0x2c], 0
            call BrMatrix34Mul
            add esp, 0xc
            push offset mattmp1__trig
            push esi
            call BrMatrix34Copy
            add esp, 8
            pop edi
            pop esi
            pop ecx
            ret
            nop
    }
}
