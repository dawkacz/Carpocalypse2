/* Original assembly of DRMatrix34PreRotateZ. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00512c60
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34PreRotateZ(br_matrix34* mat, br_angle rz) {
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
            jge L00512c9c
            neg eax
            cdq
            mov edi, 0x168
            idiv edi
            mov eax, edi
            sub eax, edx
            jmp L00512ca6
    L00512c9c:
            cdq
            mov edi, 0x168
            idiv edi
            mov eax, edx
    L00512ca6:
            cmp eax, 0x10e
            jle L00512cc1
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512cf1
    L00512cc1:
            cmp eax, 0xb4
            jle L00512cd3
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L00512cf1
    L00512cd3:
            cmp eax, 0x5a
            jle L00512cea
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L00512cf1
    L00512cea:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L00512cf1:
            test ecx, ecx
            mov eax, ecx
            jge L00512d07
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00512d11
    L00512d07:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00512d11:
            cmp eax, 0x10e
            jle L00512d21
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L00512d5c
    L00512d21:
            cmp eax, 0xb4
            jle L00512d3c
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512d5c
    L00512d3c:
            cmp eax, 0x5a
            jle L00512d4c
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L00512d5c
    L00512d4c:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L00512d5c:
            fst dword ptr [mattmp2__trig]
            fld st(1)
            push esi
            push offset mattmp2__trig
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
