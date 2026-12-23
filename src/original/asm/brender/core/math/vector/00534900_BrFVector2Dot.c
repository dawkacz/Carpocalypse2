/* Original assembly of BrFVector2Dot. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534900
br_scalar C2_NAKED C2_HOOK_STDCALL BrFVector2Dot(const br_fvector2* v1, const br_vector2* v2) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmulp st(2), st(0)
            faddp st(1), st(0)
            ret 8
    }
}
