/* Original assembly of FUN_0056a940. movie.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056a940
void C2_NAKED C2_HOOK_STDCALL FUN_0056a940(Movie pMovie) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056a94f
            call dword ptr [gQuickTime_trap_callback]
    L0056a94f:
            mov eax, 0x20004
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
