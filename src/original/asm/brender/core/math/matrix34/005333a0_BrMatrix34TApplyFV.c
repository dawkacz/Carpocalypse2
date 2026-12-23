/* Original assembly of BrMatrix34TApplyFV. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005333a0
void C2_NAKED C2_HOOK_STDCALL BrMatrix34TApplyFV(br_vector3* A, const br_fvector3* B, const br_matrix34* C) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 8]
            mov edx, dword ptr [esp + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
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
            fld dword ptr [eax + 0x14]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0xc]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 4]
            fld dword ptr [eax + 0x20]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 0x1c]
            fld dword ptr [eax + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp dword ptr [edx + 8]
            ret 0xc
    }
}
