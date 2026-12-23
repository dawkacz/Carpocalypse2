/* Original assembly of DRMatrix34RotateY. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00512170
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34RotateY(br_matrix34* mat, br_angle ry) {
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
            jge L005121af
            neg eax
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, ebx
            sub eax, edx
            jmp L005121b9
    L005121af:
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, edx
    L005121b9:
            cmp eax, 0x10e
            jle L005121d4
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L00512204
    L005121d4:
            cmp eax, 0xb4
            jle L005121e6
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L00512204
    L005121e6:
            cmp eax, 0x5a
            jle L005121fd
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L00512204
    L005121fd:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L00512204:
            cmp ecx, edi
            mov eax, ecx
            jge L0051221a
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00512224
    L0051221a:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00512224:
            cmp eax, 0x10e
            jle L00512234
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L0051226f
    L00512234:
            cmp eax, 0xb4
            jle L0051224f
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L0051226f
    L0051224f:
            cmp eax, 0x5a
            jle L0051225f
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L0051226f
    L0051225f:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L0051226f:
            _emit 0xd9
        _emit 0x16
            fld st(1)
            fchs
            fstp dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esi + 0x18]
            mov dword ptr [esi + 4], edi
            mov dword ptr [esi + 0xc], edi
            fstp dword ptr [esi + 0x20]
            mov dword ptr [esi + 0x14], edi
            mov dword ptr [esi + 0x1c], edi
            mov dword ptr [esi + 0x24], edi
            mov dword ptr [esi + 0x28], edi
            mov dword ptr [esi + 0x2c], edi
            mov dword ptr [esi + 0x10], 0x3f800000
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
