/* Original assembly of FUN_004be350. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004be350
void C2_NAKED C2_HOOK_FASTCALL FUN_004be350(float* pDestination, const float* pSource) {
    __asm {
            fld dword ptr [edx + 0x14]
            fld dword ptr [edx + 0x20]
            fld dword ptr [edx + 0x1c]
            fxch st(2)
            fchs
            fxch st(1)
            fmul dword ptr [edx + 0x10]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [ecx]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0x20]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 0x1c]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0x14]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 0x10]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fld dword ptr [ecx + 4]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fld st(1)
            fstp dword ptr [ecx + 8]
            fld dword ptr [edx + 8]
            fld dword ptr [edx]
            fmul dword ptr [ecx]
            fld dword ptr [edx + 4]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp st(1)
            fdivr qword ptr [gDOUBLE_0058a780]
            fld dword ptr [ecx]
            fmul st(0), st(1)
            fld dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [ecx]
            fld dword ptr [edx + 0x14]
            fld dword ptr [edx + 0xc]
            fld dword ptr [edx + 0x20]
            fld dword ptr [edx + 0x18]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fmulp st(2), st(0)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ecx + 8]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fchs
            fstp dword ptr [ecx + 0xc]
            fld dword ptr [edx + 0x10]
            fld dword ptr [edx + 0xc]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [edx + 0x18]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fchs
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 4]
            faddp st(1), st(0)
            fmul st(0), st(2)
            fstp dword ptr [ecx + 0x18]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0x20]
            fld dword ptr [edx + 0x18]
            fxch st(2)
            fchs
            fxch st(1)
            fmul dword ptr [edx]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(2)
            fstp dword ptr [ecx + 0x10]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [edx + 0x18]
            fxch st(2)
            fchs
            fxch st(1)
            fmul dword ptr [edx]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 8]
            faddp st(1), st(0)
            fmul st(0), st(1)
            fchs
            fstp dword ptr [ecx + 0x1c]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0x14]
            fld dword ptr [edx + 0xc]
            fxch st(2)
            fchs
            fxch st(1)
            fmul dword ptr [edx]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fchs
            fstp dword ptr [ecx + 0x14]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 0x10]
            fld dword ptr [edx + 0xc]
            fxch st(2)
            fchs
            fxch st(1)
            fmul dword ptr [edx]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x20]
            fstp st(0)
            ret
    }
}
