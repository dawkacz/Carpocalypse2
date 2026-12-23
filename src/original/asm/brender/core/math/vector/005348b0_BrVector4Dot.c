/* Original assembly of BrVector4Dot. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005348b0
br_scalar C2_NAKED C2_HOOK_CDECL BrVector4Dot(const br_vector4* v1, const br_vector4* v2) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0xc]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0xc]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            ret
    }
}
