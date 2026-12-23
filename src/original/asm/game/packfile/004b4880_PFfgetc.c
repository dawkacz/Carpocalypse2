/* Original assembly of PFfgetc. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4880
int C2_NAKED C2_HOOK_FASTCALL PFfgetc(FILE* pFile) {
    __asm {
            cmp ecx, 0x33
            jb L004b488f
            push ecx
            call fgetc
            add esp, 4
            ret
    L004b488f:
            shl ecx, 4
            mov edx, dword ptr [ecx + gTwatVfsFiles+0x4]
            mov eax, dword ptr [ecx + gTwatVfsFiles+0x8]
            lea ecx, [ecx + gTwatVfsFiles]
            cmp edx, eax
            jb L004b48af
            or eax, 0xffffffff
            mov dword ptr [ecx + 0xc], eax
            ret
    L004b48af:
            mov dword ptr [ecx + 0xc], 0
            movsx eax, byte ptr [edx]
            inc edx
            mov dword ptr [ecx + 4], edx
            ret
            nop
            nop
    }
}
