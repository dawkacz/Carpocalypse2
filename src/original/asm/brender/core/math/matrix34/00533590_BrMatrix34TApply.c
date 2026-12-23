/* Original assembly of BrMatrix34TApply. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00533590
void C2_NAKED C2_HOOK_CDECL BrMatrix34TApply(br_vector4* A, const br_vector4* B, const br_matrix34* C) {
    __asm {
            mov ecx, dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [ecx + 0x14]
            fld dword ptr [eax + 8]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0xc]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [eax + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 4]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 8]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x24]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0xc]
            fstp dword ptr [edx + 0xc]
            ret
    }
}
