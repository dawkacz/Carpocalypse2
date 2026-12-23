/* Original assembly of BrMatrix23ApplyP. matrix23.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534eb0
void C2_NAKED C2_HOOK_CDECL BrMatrix23ApplyP(br_vector2* A, const br_vector2* B, const br_matrix23* C) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmulp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x10]
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [eax + 0xc]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmulp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x14]
            fstp dword ptr [edx + 4]
            ret
    }
}
