/* Original assembly of FUN_00570800. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00570800
void C2_NAKED C2_HOOK_CDECL FUN_00570800(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0057080f
            call dword ptr [gQuickTime_trap_callback]
    L0057080f:
            mov eax, 0x15001a
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
