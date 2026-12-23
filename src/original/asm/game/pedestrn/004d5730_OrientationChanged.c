/* Original assembly of OrientationChanged. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d5730
int C2_NAKED C2_HOOK_FASTCALL OrientationChanged(const br_matrix34* pOrientation_1, const br_matrix34* pOrientation_2, float pCos_angle) {
    __asm {
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            jne L004d57ae
            fld dword ptr [ecx + 0xc]
            fld dword ptr [edx + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [edx + 0x10]
            fld dword ptr [ecx + 0x14]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x14]
            faddp st(1), st(0)
            fcomp dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            jne L004d57ae
            fld dword ptr [ecx + 0x18]
            fld dword ptr [edx + 0x18]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [ecx + 0x20]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x20]
            faddp st(1), st(0)
            fcomp dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            jne L004d57ae
            xor eax, eax
            ret 4
    L004d57ae:
            mov eax, 1
            ret 4
    }
}
