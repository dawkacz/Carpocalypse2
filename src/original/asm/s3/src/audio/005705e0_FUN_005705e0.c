/* Original assembly of FUN_005705e0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005705e0
void C2_NAKED C2_HOOK_CDECL FUN_005705e0(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L005705ef
            call dword ptr [gQuickTime_trap_callback]
    L005705ef:
            mov eax, 0x150007
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
