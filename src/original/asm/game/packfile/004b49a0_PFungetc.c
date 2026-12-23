/* Original assembly of PFungetc. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b49a0
int C2_NAKED C2_HOOK_FASTCALL PFungetc(int ch, FILE* pFile) {
    __asm {
            cmp edx, 0x33
            push esi
            mov eax, ecx
            jb L004b49b4
            push edx
            push eax
            call ungetc
            add esp, 8
            pop esi
            ret
    L004b49b4:
            shl edx, 4
            mov ecx, dword ptr [edx + gTwatVfsFiles+0x4]
            mov esi, dword ptr [edx + gTwatVfsFiles]
            lea edx, [edx + gTwatVfsFiles]
            cmp ecx, esi
            jbe L004b49e3
            cmp eax, -1
            je L004b49e3
            lea esi, [ecx - 1]
            mov dword ptr [edx + 4], esi
            mov byte ptr [esi], al
            mov dword ptr [edx + 0xc], 0
            pop esi
            ret
    L004b49e3:
            mov dword ptr [edx + 0xc], 0xffffffff
            or eax, 0xffffffff
            pop esi
            ret
            nop
    }
}
