/* Original assembly of PackFileRevertTiffLoading. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4e60
void C2_NAKED C2_HOOK_FASTCALL PackFileRevertTiffLoading(void) {
    __asm {
            mov eax, dword ptr [gDisableTiffConversionStackPos]
            test eax, eax
            je L004b4e83
            mov ecx, dword ptr [gDisableTiffConversion]
            mov dword ptr [eax*4 + gDisableTiffConversionStack], ecx
            mov edx, dword ptr [eax*4 + gTwatVfsMountPoints+0x524]
            mov dword ptr [gDisableTiffConversion], edx
    L004b4e83:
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
            nop
    }
}
