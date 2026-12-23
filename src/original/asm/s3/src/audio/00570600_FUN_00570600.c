/* Original assembly of FUN_00570600. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00570600
Handle C2_NAKED C2_HOOK_CDECL FUN_00570600(int pSize) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0057060f
            call dword ptr [gQuickTime_trap_callback]
    L0057060f:
            mov eax, 0x150008
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
