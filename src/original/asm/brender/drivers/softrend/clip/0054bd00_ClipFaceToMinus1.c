/* Original assembly of ClipFaceToMinus1. clip.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054bd00
int C2_NAKED C2_HOOK_STDCALL ClipFaceToMinus1(brp_vertex* vp, brp_vertex* verts_out, int num_in, int axis, int cmask) {
    __asm {
            push ecx
            mov eax, dword ptr [esp + 0x10]
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            mov ecx, eax
            shl ecx, 6
            push esi
            mov edx, dword ptr [esp + 0x14]
            lea esi, [ecx + ebp - 0x40]
            mov ecx, dword ptr [esp + 0x1c]
            shl ecx, 2
            push edi
            mov edi, eax
            fld dword ptr [esi + ecx]
            fchs
            fsub dword ptr [esi + 0x10]
            dec eax
            mov dword ptr [esp + 0x18], 0
            test edi, edi
            mov dword ptr [esp + 0x14], ecx
            fstp dword ptr [esp + 0x1c]
            je L0054be88
            inc eax
            push ebx
            mov dword ptr [esp + 0x24], eax
            jmp L0054bd4f
    L0054bd4b:
            mov ecx, dword ptr [esp + 0x18]
    L0054bd4f:
            fld dword ptr [ebp + ecx]
            fchs
            fsub dword ptr [ebp + 0x10]
            fcom dword ptr [gMatchData_0058c9cc]
            fld dword ptr [esp + 0x20]
            fnstsw ax
            fcomp dword ptr [gMatchData_0058c9cc]
            test ah, 0x41
            fnstsw ax
            je L0054be02
            test ah, 0x41
            je L0054bd8a
            mov ecx, 0x10
            mov esi, ebp
            mov edi, edx
            rep movsd
            jmp L0054be63
    L0054bd8a:
            fcom dword ptr [gMatchData_0058c9cc]
            fnstsw ax
            test ah, 1
            je L0054bdf5
            fld st(0)
            fsub dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x28]
            mov eax, ebp
            test ebx, ebx
            fdivr st(0), st(1)
            fstp dword ptr [esp + 0x20]
            je L0054bdd5
            mov edi, edx
            sub esi, edx
            sub edi, ebp
    L0054bdb3:
            test bl, 1
            je L0054bdc8
            lea ecx, [eax + edi]
            fld dword ptr [esi + ecx]
            _emit 0xd8
        _emit 0x20
            fmul dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x00
            _emit 0xd9
        _emit 0x19
    L0054bdc8:
            sar ebx, 1
            add eax, 4
            test ebx, ebx
            jne L0054bdb3
            mov ecx, dword ptr [esp + 0x18]
    L0054bdd5:
            fld dword ptr [gMatchFloat_0058c9d0]
            fsub dword ptr [edx + 0x10]
            mov eax, dword ptr [esp + 0x1c]
            add edx, 0x40
            inc eax
            mov dword ptr [esp + 0x1c], eax
            fstp dword ptr [edx + ecx - 0x40]
            mov dword ptr [edx - 0x40], 0x20000000
    L0054bdf5:
            mov ecx, 0x10
            mov esi, ebp
            mov edi, edx
            rep movsd
            jmp L0054be63
    L0054be02:
            test ah, 1
            je L0054be6f
            fld dword ptr [esp + 0x20]
            fsub st(0), st(1)
            mov ebx, dword ptr [esp + 0x28]
            mov eax, esi
            test ebx, ebx
            fdivr dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            je L0054be4d
            mov edi, edx
            mov ecx, ebp
            sub edi, ebp
            sub ecx, esi
            mov dword ptr [esp + 0x10], ecx
    L0054be2b:
            test bl, 1
            je L0054be44
            fld dword ptr [ecx + eax]
            _emit 0xd8
        _emit 0x20
            add ecx, eax
            fmul dword ptr [esp + 0x20]
            _emit 0xd8
        _emit 0x00
            fstp dword ptr [ecx + edi]
            mov ecx, dword ptr [esp + 0x10]
    L0054be44:
            sar ebx, 1
            add eax, 4
            test ebx, ebx
            jne L0054be2b
    L0054be4d:
            fld dword ptr [gMatchFloat_0058c9d0]
            fsub dword ptr [edx + 0x10]
            mov eax, dword ptr [esp + 0x18]
            fstp dword ptr [edx + eax]
            mov dword ptr [edx], 0x20000000
    L0054be63:
            mov eax, dword ptr [esp + 0x1c]
            add edx, 0x40
            inc eax
            mov dword ptr [esp + 0x1c], eax
    L0054be6f:
            mov eax, dword ptr [esp + 0x24]
            mov esi, ebp
            fstp dword ptr [esp + 0x20]
            add ebp, 0x40
            dec eax
            mov dword ptr [esp + 0x24], eax
            jne L0054bd4b
            pop ebx
    L0054be88:
            mov eax, dword ptr [esp + 0x18]
            pop edi
            pop esi
            pop ebp
            pop ecx
            ret 0x14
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
