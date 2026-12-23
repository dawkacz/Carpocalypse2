/* Original assembly of SignedTwiceAreaOf3DTriangle. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00420d60
br_scalar C2_NAKED C2_HOOK_FASTCALL SignedTwiceAreaOf3DTriangle(const br_vector3* pV1, const br_vector3* pV2) {
    __asm {
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 8]
            fxch st(2)
            fmulp st(4), st(0)
            fld dword ptr [edx + 4]
            fxch st(1)
            fmul dword ptr [edx + 4]
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [edx]
            fxch st(3)
            fmul dword ptr [gPhysics_reference_normal_comparison]
            fld dword ptr [ecx + 4]
            fxch st(3)
            fmul dword ptr [ecx]
            fsubp st(4), st(0)
            fxch st(1)
            fmul dword ptr [ecx]
            fxch st(3)
            fmul dword ptr [gPhysics_reference_normal_comparison+0x4]
            fxch st(2)
            fmul dword ptr [edx]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gPhysics_reference_normal_comparison+0x8]
            faddp st(1), st(0)
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
