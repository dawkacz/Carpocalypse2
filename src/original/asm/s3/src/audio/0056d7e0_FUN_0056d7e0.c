/* Original assembly of FUN_0056d7e0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056d7e0
int C2_NAKED C2_HOOK_CDECL FUN_0056d7e0(Handle pPixmap, struct Rect* pRect, int pArg3, int pQuality, int pCodec_type, int pArg6, int* pMax_size) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056d7ef
            call dword ptr [gQuickTime_trap_callback]
    L0056d7ef:
            mov eax, 0x30004
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
