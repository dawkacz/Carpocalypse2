/* Original assembly of DRPlaneEquation. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516310
void C2_NAKED C2_HOOK_FASTCALL DRPlaneEquation(br_vector4* pDst, const br_vector3* pN, const br_vector3* pP) {
    __asm {
            mov eax, dword ptr [edx]
            mov dword ptr [ecx], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [ecx + 4], eax
            mov eax, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], eax
            mov eax, dword ptr [esp + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [edx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [ecx + 0xc]
            ret 4
    }
}
