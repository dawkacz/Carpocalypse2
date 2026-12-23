/* Original assembly of BrMatrix34ApplyP. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005334a0
void C2_NAKED C2_HOOK_CDECL BrMatrix34ApplyP(br_vector3* A, const br_vector3* B, const br_matrix34* C) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x24]
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 4]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [edx + 4]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x14]
            fld dword ptr [eax + 8]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x2c]
            fstp dword ptr [edx + 8]
            ret
    }
}
