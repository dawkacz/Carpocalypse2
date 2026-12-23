/* Original assembly of FUN_0056b440. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056b440
short C2_NAKED C2_HOOK_CDECL FUN_0056b440(void* pMedia, void* pCompressed_frame, int pOffset, int pSize, int pDuration, void* pImage_description, int pSample_count, int pSample_flags, int pSample_time) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056b44f
            call dword ptr [gQuickTime_trap_callback]
    L0056b44f:
            mov eax, 0x2007c
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
