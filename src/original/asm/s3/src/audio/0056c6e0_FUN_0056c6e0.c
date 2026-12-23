/* Original assembly of FUN_0056c6e0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056c6e0
Media C2_NAKED C2_HOOK_CDECL FUN_0056c6e0(Track pTrack, int pMedia_type, int pTime_scale, int pArg4, int pArg5) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056c6ef
            call dword ptr [gQuickTime_trap_callback]
    L0056c6ef:
            mov eax, 0x2018e
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
