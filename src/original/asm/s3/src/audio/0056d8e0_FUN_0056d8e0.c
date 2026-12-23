/* Original assembly of FUN_0056d8e0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056d8e0
unsigned int C2_NAKED C2_HOOK_CDECL FUN_0056d8e0(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056d8ef
            call dword ptr [gQuickTime_trap_callback]
    L0056d8ef:
            mov eax, 0x3000c
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
