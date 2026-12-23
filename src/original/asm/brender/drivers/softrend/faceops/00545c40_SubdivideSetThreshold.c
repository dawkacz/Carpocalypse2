/* Original assembly of SubdivideSetThreshold. faceops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00545c40
void C2_NAKED C2_HOOK_STDCALL SubdivideSetThreshold(br_int_32 subdivide_tolerance) {
    __asm {
            fild dword ptr [esp + 4]
            fmul dword ptr [gMatchFloat_0058c90c]
            fsub dword ptr [gMatchFloat_0058c910]
            fdivr qword ptr [gMatchDouble_0058c918]
            fstp dword ptr [rend+0x60]
            ret 4
            nop
    }
}
