/* Original assembly of BrFVector3Dot. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534970
br_scalar C2_NAKED C2_HOOK_STDCALL BrFVector3Dot(const br_fvector3* v1, const br_vector3* v2) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            ret 8
    }
}
