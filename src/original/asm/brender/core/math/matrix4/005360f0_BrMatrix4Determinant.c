/* Original assembly of BrMatrix4Determinant. matrix4.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005360f0
br_scalar C2_NAKED C2_HOOK_CDECL BrMatrix4Determinant(const br_matrix4* mat) {
    __asm {
            sub esp, 0x38
            mov eax, dword ptr [esp + 0x3c]
            fld dword ptr [eax + 0x30]
            fld dword ptr [eax + 0x34]
            fld dword ptr [eax + 0x38]
            mov edx, dword ptr [eax + 0x14]
            mov ecx, dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x24]
            fld dword ptr [eax + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x24], edx
            mov edx, dword ptr [eax + 0x1c]
            fst dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [eax + 0x2c]
            mov dword ptr [esp + 4], edx
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, dword ptr [eax + 0x18]
            fld dword ptr [esp + 4]
            fxch st(4)
            fst dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x28], ecx
            mov ecx, dword ptr [eax + 0x20]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [eax + 0x3c]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            mov dword ptr [esp + 8], ecx
            fld dword ptr [esp + 8]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fchs
            fmul dword ptr [esp + 4]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(3)
            fchs
            fstp dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 4]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x24]
            fchs
            fstp dword ptr [esp + 4]
            fxch st(3)
            fchs
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 8]
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fmul dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            faddp st(2), st(0)
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            faddp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x08
            fld dword ptr [esp + 4]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            faddp st(4), st(0)
            fld dword ptr [eax + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmulp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 4]
            fxch st(4)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(4)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            faddp st(2), st(0)
            fld dword ptr [eax + 0xc]
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fchs
            fmulp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [eax + 4]
            fxch st(1)
            faddp st(3), st(0)
            fchs
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add esp, 0x38
            ret
    }
}
