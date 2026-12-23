/* Original assembly of PFrewind. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4be0
void C2_NAKED C2_HOOK_FASTCALL PFrewind(FILE* pF) {
    __asm {
            cmp ecx, 0x33
            jb L004b4bef
            push ecx
            call rewind
            add esp, 4
            ret
    L004b4bef:
            shl ecx, 4
            lea eax, [ecx + gTwatVfsFiles]
            mov ecx, dword ptr [ecx + gTwatVfsFiles]
            mov dword ptr [eax + 0xc], 0
            mov dword ptr [eax + 4], ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
