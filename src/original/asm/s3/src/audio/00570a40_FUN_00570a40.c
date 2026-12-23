/* Original assembly of FUN_00570a40. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00570a40
void C2_NAKED C2_HOOK_CDECL FUN_00570a40(Handle pHandle) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L00570a4f
            call dword ptr [gQuickTime_trap_callback]
    L00570a4f:
            mov eax, 0x15002e
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
