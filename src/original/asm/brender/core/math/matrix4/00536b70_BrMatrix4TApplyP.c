/* Original assembly of BrMatrix4TApplyP. matrix4.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00536b70
void C2_NAKED C2_HOOK_CDECL BrMatrix4TApplyP(br_vector4* A, const br_vector3* B, const br_matrix4* C) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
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
            fadd dword ptr [eax + 0xc]
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x10]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x1c]
            fstp dword ptr [edx + 4]
            fld dword ptr [eax + 0x24]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 0x28]
            fld dword ptr [eax + 0x20]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x2c]
            fstp dword ptr [edx + 8]
            fld dword ptr [eax + 0x34]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x30]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0x3c]
            fstp dword ptr [edx + 0xc]
            ret
    }
}
