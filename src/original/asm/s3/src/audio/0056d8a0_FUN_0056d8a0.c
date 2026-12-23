/* Original assembly of FUN_0056d8a0. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056d8a0
int C2_NAKED C2_HOOK_CDECL FUN_0056d8a0(int* pImage_sequence, Handle pPixmap, int pArg3, struct Rect* pSource_rect, struct Rect* pDest_rect, int pArg6, int pCodec_type, int pArg8, int pSpatial_quality, int pTemporal_quality, int pArg11, int pArg12, int pArg13, Handle pImage_description) {
    __asm {
            mov eax, dword ptr [gQuickTime_trap_callback]
            or eax, eax
            je L0056d8af
            call dword ptr [gQuickTime_trap_callback]
    L0056d8af:
            mov eax, 0x3000a
            jmp dword ptr [gQuickTime_trap_dispatcher]
    }
}
