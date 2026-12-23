/* Original assembly of FUN_00575360. movie.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00575360
unsigned int C2_NAKED C2_HOOK_CDECL FUN_00575360(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0057536f
            call dword ptr [gQuickTime_trap_callback]
    L0057536f:
            mov eax, 0x280018
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
