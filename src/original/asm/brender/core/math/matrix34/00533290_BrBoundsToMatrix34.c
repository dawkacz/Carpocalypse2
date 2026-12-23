/* Original assembly of BrBoundsToMatrix34. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00533290
C2_NAKED br_matrix34* C2_HOOK_CDECL BrBoundsToMatrix34(br_matrix34* mat, const br_bounds* bounds) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            sub esp, 0x18
            lea edx, [esp + 0xc]
            mov eax, ecx
            push esi
            sub edx, ecx
            mov esi, 3
    L005332a5:
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 0xc]
            fmul dword ptr [gMatchFloat_0058b8d0]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b8d0]
            add eax, 4
            dec esi
            faddp st(1), st(0)
            fstp dword ptr [edx + eax - 4]
            jne L005332a5
            lea edx, [esp + 4]
            mov esi, 3
            sub edx, ecx
    L005332cf:
            fld dword ptr [ecx + 0xc]
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 0x40
            jne L005332f5
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 0xc]
            fmul dword ptr [gMatchFloat_0058b8d0]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b8d0]
            fsubp st(1), st(0)
            fstp dword ptr [edx + ecx]
            jmp L005332fc
    L005332f5:
            mov dword ptr [edx + ecx], 0x3f800000
    L005332fc:
            add ecx, 4
            dec esi
            jne L005332cf
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 8]
            fld dword ptr [esp + 4]
            xor ecx, ecx
            mov dword ptr [eax + 0x10], edx
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [eax + 4], ecx
            _emit 0xd9
        _emit 0x18
            mov dword ptr [eax + 8], ecx
            mov dword ptr [eax + 0xc], ecx
            mov dword ptr [eax + 0x14], ecx
            mov dword ptr [eax + 0x18], ecx
            mov dword ptr [eax + 0x1c], ecx
            mov ecx, dword ptr [esp + 0xc]
            mov dword ptr [eax + 0x20], ecx
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [eax + 0x24], edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [eax + 0x28], ecx
            mov dword ptr [eax + 0x2c], edx
            pop esi
            add esp, 0x18
            ret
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
