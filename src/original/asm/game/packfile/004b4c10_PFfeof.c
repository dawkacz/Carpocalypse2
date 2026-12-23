/* Original assembly of PFfeof. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4c10
int C2_NAKED C2_HOOK_FASTCALL PFfeof(FILE* pFile) {
    __asm {
            cmp ecx, 0x33
            jb L004b4c1c
            mov eax, dword ptr [ecx + 0xc]
            and eax, 0x10
            ret
    L004b4c1c:
            shl ecx, 4
            mov edx, dword ptr [ecx + gTwatVfsFiles+0x8]
            lea eax, [ecx + gTwatVfsFiles]
            mov ecx, dword ptr [ecx + gTwatVfsFiles+0x4]
            cmp ecx, edx
            sbb eax, eax
            inc eax
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
