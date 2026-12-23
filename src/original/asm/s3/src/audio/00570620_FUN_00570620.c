/* Original assembly of FUN_00570620. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00570620
void C2_NAKED C2_HOOK_CDECL FUN_00570620(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0057062f
            call dword ptr [gQuickTime_trap_callback]
    L0057062f:
            mov eax, 0x150009
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
