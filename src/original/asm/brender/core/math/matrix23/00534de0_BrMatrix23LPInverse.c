/* Original assembly of BrMatrix23LPInverse. matrix23.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534de0
void C2_NAKED C2_HOOK_CDECL BrMatrix23LPInverse(br_matrix23* B, const br_matrix23* A) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 4]
            mov edx, dword ptr [eax + 0xc]
            mov dword ptr [ecx], edx
            fld dword ptr [eax + 4]
            fchs
            fstp dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            fchs
            fstp dword ptr [ecx + 8]
            mov edx, dword ptr [eax]
            mov dword ptr [ecx + 0xc], edx
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 0xc]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [eax + 0x10]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x10]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x14]
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmulp st(2), st(0)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x14]
            ret
            nop
            nop
            nop
            nop
    }
}
