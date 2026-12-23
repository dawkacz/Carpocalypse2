/* Original assembly of FUN_0056d8c0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056d8c0
short C2_NAKED C2_HOOK_CDECL FUN_0056d8c0(int pSequence, void* pFrame_pixmap, void* pFrame_rect, int pFlags, void* pCompressed_frame, int* pFrame_size, void* pCodec_info, void* pUnused8) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056d8cf
            call dword ptr [gQuickTime_trap_callback]
    L0056d8cf:
            mov eax, 0x3000b
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
