/* Original assembly of DRclearerr. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4c60
void C2_NAKED C2_HOOK_FASTCALL DRclearerr(FILE* pFile) {
    __asm {
            cmp ecx, 0x33
            jb L004b4c6f
            push ecx
            _emit 0xe8
        _emit 0x25
        _emit 0x3a
        _emit 0x0c
        _emit 0x00
            add esp, 4
            ret
    L004b4c6f:
            shl ecx, 4
            mov dword ptr [ecx + gTwatVfsFiles+0xc], 0
            ret
            nop
            nop
            nop
    }
}
