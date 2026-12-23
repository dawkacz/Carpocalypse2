/* Original assembly of DistanceFromPlane. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047b910
br_scalar C2_NAKED C2_HOOK_FASTCALL DistanceFromPlane(br_vector3* pPos, br_scalar arg2, br_scalar pA, br_scalar pB, br_scalar pC, br_scalar pD) {
    __asm {
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx]
            fmul dword ptr [esp + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [esp + 4]
            fld dword ptr [esp + 8]
            fxch st(4)
            fmul dword ptr [esp + 8]
            faddp st(3), st(0)
            fmul dword ptr [esp + 4]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            faddp st(3), st(0)
            fxch st(3)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fabs
            ret 0x10
            nop
    }
}
