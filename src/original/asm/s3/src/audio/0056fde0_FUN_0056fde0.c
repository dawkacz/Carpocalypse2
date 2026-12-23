/* Original assembly of FUN_0056fde0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056fde0
C2_NAKED void* C2_HOOK_CDECL FUN_0056fde0(int pArg1, int pArg2) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056fdef
            call dword ptr [gQuickTime_trap_callback]
    L0056fdef:
            mov eax, 0x100001
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
