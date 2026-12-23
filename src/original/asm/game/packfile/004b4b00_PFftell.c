/* Original assembly of PFftell. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4b00
int C2_NAKED C2_HOOK_FASTCALL PFftell(FILE* pF) {
    __asm {
            cmp ecx, 0x33
            jb L004b4b0f
            push ecx
            call ftell
            add esp, 4
            ret
    L004b4b0f:
            shl ecx, 4
            mov eax, dword ptr [ecx + gTwatVfsFiles+0x4]
            mov edx, dword ptr [ecx + gTwatVfsFiles]
            lea ecx, [ecx + gTwatVfsFiles]
            sub eax, edx
            mov dword ptr [ecx + 0xc], 0
            ret
            nop
            nop
    }
}
