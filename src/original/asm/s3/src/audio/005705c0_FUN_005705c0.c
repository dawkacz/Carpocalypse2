/* Original assembly of FUN_005705c0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005705c0
int C2_NAKED C2_HOOK_CDECL FUN_005705c0(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L005705cf
            call dword ptr [gQuickTime_trap_callback]
    L005705cf:
            mov eax, 0x150006
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
