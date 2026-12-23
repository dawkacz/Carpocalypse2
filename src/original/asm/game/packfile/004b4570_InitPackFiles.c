/* Original assembly of InitPackFiles. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4570
void C2_NAKED C2_HOOK_FASTCALL InitPackFiles(void) {
    __asm {
            mov eax, offset gTwatVfsFiles+0x10
    L004b4575:
            mov dword ptr [eax], 0
            add eax, 0x10
            cmp eax, offset gDisableTiffConversionStackPos
            jl L004b4575
            mov eax, offset gTwatVfsMountPoints
    L004b458a:
            mov dword ptr [eax], 0
            add eax, 0x108
            cmp eax, offset gDisableTiffConversionStack
            jl L004b458a
            mov dword ptr [gDisableTiffConversionStackPos], 0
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
    }
}
