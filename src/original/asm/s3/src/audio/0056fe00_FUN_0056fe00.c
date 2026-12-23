/* Original assembly of FUN_0056fe00. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056fe00
void C2_NAKED C2_HOOK_CDECL FUN_0056fe00(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056fe0f
            call dword ptr [gQuickTime_trap_callback]
    L0056fe0f:
            mov eax, 0x100002
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
