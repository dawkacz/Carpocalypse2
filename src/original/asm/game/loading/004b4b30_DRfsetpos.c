/* Original assembly of DRfsetpos. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4b30
int C2_NAKED C2_HOOK_FASTCALL DRfsetpos(FILE* pF, fpos_t* pos) {
    __asm {
            cmp ecx, 0x33
            jb L004b4b40
            push edx
            push ecx
            call fsetpos
            add esp, 8
            ret
    L004b4b40:
            shl ecx, 4
            lea eax, [ecx + gTwatVfsFiles]
            mov ecx, dword ptr [ecx + gTwatVfsFiles]
            cmp edx, ecx
            jb L004b4b65
            cmp edx, dword ptr [eax + 8]
            ja L004b4b65
            mov dword ptr [eax + 4], edx
            mov dword ptr [eax + 0xc], 0
            xor eax, eax
            ret
    L004b4b65:
            mov dword ptr [eax + 0xc], 0xffffffff
            or eax, 0xffffffff
            ret
    }
}
