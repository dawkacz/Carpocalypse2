/* Original assembly of FUN_00570ae0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00570ae0
void C2_NAKED C2_HOOK_CDECL FUN_00570ae0(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L00570aef
            call dword ptr [gQuickTime_trap_callback]
    L00570aef:
            mov eax, 0x150033
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
