/* Original assembly of DRMatrix34RotateX. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00512030
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34RotateX(br_matrix34* mat, br_angle rx) {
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
            jge L0051206f
            neg eax
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, ebx
            sub eax, edx
            jmp L00512079
    L0051206f:
            cdq
            mov ebx, 0x168
            idiv ebx
            mov eax, edx
    L00512079:
            cmp eax, 0x10e
            jle L00512094
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L005120c4
    L00512094:
            cmp eax, 0xb4
            jle L005120a6
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L005120c4
    L005120a6:
            cmp eax, 0x5a
            jle L005120bd
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L005120c4
    L005120bd:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L005120c4:
            cmp ecx, edi
            mov eax, ecx
            jge L005120da
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L005120e4
    L005120da:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L005120e4:
            cmp eax, 0x10e
            jle L005120f4
            fld dword ptr [eax*4 + gMatchData_00660f60]
            jmp L0051212f
    L005120f4:
            cmp eax, 0xb4
            jle L0051210f
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L0051212f
    L0051210f:
            cmp eax, 0x5a
            jle L0051211f
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            jmp L0051212f
    L0051211f:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
    L0051212f:
            fst dword ptr [esi + 0x10]
            fld st(1)
            mov dword ptr [esi + 4], edi
            mov dword ptr [esi + 8], edi
            fstp dword ptr [esi + 0x14]
            fxch st(1)
            fchs
            fstp dword ptr [esi + 0x1c]
            mov dword ptr [esi + 0xc], edi
            mov dword ptr [esi + 0x18], edi
            fstp dword ptr [esi + 0x20]
            mov dword ptr [esi + 0x24], edi
            mov dword ptr [esi + 0x28], edi
            mov dword ptr [esi + 0x2c], edi
            mov dword ptr [esi], 0x3f800000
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
