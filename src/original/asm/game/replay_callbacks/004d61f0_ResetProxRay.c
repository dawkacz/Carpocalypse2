/* Original assembly of ResetProxRay. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d61f0
void C2_NAKED C2_HOOK_FASTCALL ResetProxRay(void) {
    __asm {
            mov eax, offset gProximity_rays+0x8
    L004d61f5:
            mov dword ptr [eax], 0
            add eax, 0xc
            cmp eax, offset gPed_slick
            jl L004d61f5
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
    }
}
