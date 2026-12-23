/* Original assembly of BrMatrix4Apply. matrix4.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005368e0
void C2_NAKED C2_HOOK_CDECL BrMatrix4Apply(br_vector4* A, const br_vector4* B, const br_matrix4* C) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x10]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [eax + 0x34]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0x24]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x14]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 4]
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 4]
            fld dword ptr [eax + 0x38]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0x28]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x18]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 8]
            fld dword ptr [eax + 0x3c]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 4]
            fld dword ptr [eax + 0xc]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 0xc]
            ret
    }
}
