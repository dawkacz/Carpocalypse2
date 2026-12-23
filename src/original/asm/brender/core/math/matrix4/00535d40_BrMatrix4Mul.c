/* Original assembly of BrMatrix4Mul. matrix4.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00535d40
void C2_NAKED C2_HOOK_CDECL BrMatrix4Mul(br_matrix4* A, const br_matrix4* B, const br_matrix4* C) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            mov eax, dword ptr [esp + 0xc]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 4]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x10]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 0x24]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x14]
            fxch st(3)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ecx + 4]
            fld dword ptr [eax + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0xc]
            faddp st(1), st(0)
            fstp dword ptr [edx + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0x18]
            fxch st(3)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ecx + 4]
            fld dword ptr [eax + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 8]
            faddp st(1), st(0)
            fstp dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x3c]
            fxch st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(3)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 8]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [eax + 0x20]
            fld dword ptr [ecx + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x10]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x10]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [eax + 0x34]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x24]
            fld dword ptr [ecx + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x14]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x14]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x10]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 8]
            fld dword ptr [ecx + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x38]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x18]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x2c]
            fld dword ptr [ecx + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x3c]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x1c]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 0x24]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [eax + 0x10]
            fld dword ptr [ecx + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x30]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x20]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [eax + 0x24]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 0x2c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x34]
            fld dword ptr [ecx + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 4]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x24]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [eax + 8]
            fld dword ptr [ecx + 0x24]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x18]
            fld dword ptr [ecx + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x38]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x28]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [ecx + 0x20]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x1c]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x2c]
            fld dword ptr [ecx + 0x30]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [eax + 0x10]
            fld dword ptr [ecx + 0x3c]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x20]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x30]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 0x3c]
            fld dword ptr [eax + 0x34]
            fld dword ptr [ecx + 0x30]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 4]
            fld dword ptr [ecx + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x24]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x34]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [eax + 0x18]
            fld dword ptr [ecx + 0x30]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 8]
            fld dword ptr [ecx + 0x3c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x38]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x38]
            fld dword ptr [ecx + 0x30]
            fld dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 0x38]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x2c]
            fld dword ptr [ecx + 0x3c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x3c]
            faddp st(1), st(0)
            fstp dword ptr [edx + 0x3c]
            ret
    }
}
