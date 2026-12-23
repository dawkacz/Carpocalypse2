/* Original assembly of DRMatrix23Rotate. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00513020
void C2_NAKED C2_HOOK_FASTCALL DRMatrix23Rotate(br_matrix23* mat, br_angle rz) {
    __asm {
            push ecx
            mov word ptr [esp], dx
            push ebx
            mov eax, dword ptr [esp + 4]
            push esi
            and eax, 0xffff
            mov esi, ecx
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
            jge L0051305c
            neg eax
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, ebx
            sub eax, edx
            jmp L00513066
    L0051305c:
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, edx
    L00513066:
            cmp eax, 0x10e
            jle L00513081
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L005130b1
    L00513081:
            cmp eax, 0xb4
            jle L00513093
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L005130b1
    L00513093:
            cmp eax, 0x5a
            jle L005130aa
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L005130b1
    L005130aa:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L005130b1:
            test ecx, ecx
            mov eax, ecx
            jge L005130c7
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L005130d1
    L005130c7:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L005130d1:
            cmp eax, 0x10e
            jle L005130e1
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L0051311c
    L005130e1:
            cmp eax, 0xb4
            jle L005130fc
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L0051311c
    L005130fc:
            cmp eax, 0x5a
            jle L0051310c
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L0051311c
    L0051310c:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L0051311c:
            _emit 0xd9
        _emit 0x16
            fld st(1)
            mov dword ptr [esi + 0x10], 0
            mov dword ptr [esi + 0x14], 0
            fstp dword ptr [esi + 4]
            fxch st(1)
            fchs
            fstp dword ptr [esi + 8]
            fstp dword ptr [esi + 0xc]
            pop esi
            pop ebx
            pop ecx
            ret
            nop
    }
}
