/* Original assembly of DRMatrix34RotateZ. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005122b0
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34RotateZ(br_matrix34* mat, br_angle rz) {
    __asm {
            push ecx
            mov word ptr [esp], dx
            push ebx
            mov eax, dword ptr [esp + 4]
            push esi
            and eax, 0xffff
            mov esi, ecx
            mov dword ptr [esp + 8], eax
            push edi
            fild dword ptr [esp + 0xc]
            _emit 0xdc
        _emit 0x0d
        _emit 0x18
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            call _ftol
            mov ecx, eax
            xor edi, edi
            cmp ecx, edi
            jge L005122ef
            neg eax
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, ebx
            sub eax, edx
            jmp L005122f9
    L005122ef:
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, edx
    L005122f9:
            cmp eax, 0x10e
            jle L00512314
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512344
    L00512314:
            cmp eax, 0xb4
            jle L00512326
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L00512344
    L00512326:
            cmp eax, 0x5a
            jle L0051233d
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L00512344
    L0051233d:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L00512344:
            cmp ecx, edi
            mov eax, ecx
            jge L0051235a
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00512364
    L0051235a:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00512364:
            cmp eax, 0x10e
            jle L00512374
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L005123af
    L00512374:
            cmp eax, 0xb4
            jle L0051238f
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L005123af
    L0051238f:
            cmp eax, 0x5a
            jle L0051239f
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L005123af
    L0051239f:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L005123af:
            _emit 0xd9
        _emit 0x16
            fld st(1)
            mov dword ptr [esi + 8], edi
            mov dword ptr [esi + 0x14], edi
            fstp dword ptr [esi + 4]
            fxch st(1)
            fchs
            fstp dword ptr [esi + 0xc]
            mov dword ptr [esi + 0x18], edi
            mov dword ptr [esi + 0x1c], edi
            fstp dword ptr [esi + 0x10]
            mov dword ptr [esi + 0x24], edi
            mov dword ptr [esi + 0x28], edi
            mov dword ptr [esi + 0x2c], edi
            mov dword ptr [esi + 0x20], 0x3f800000
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
