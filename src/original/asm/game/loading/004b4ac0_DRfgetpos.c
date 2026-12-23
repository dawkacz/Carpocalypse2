/* Original assembly of DRfgetpos. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4ac0
int C2_NAKED C2_HOOK_FASTCALL DRfgetpos(FILE* pFile, fpos_t* pos) {
    __asm {
            push esi
            cmp ecx, 0x33
            mov esi, edx
            jb L004b4ad4
            push esi
            push ecx
            call fgetpos
            add esp, 8
            pop esi
            ret
    L004b4ad4:
            shl ecx, 4
            mov eax, dword ptr [ecx + gTwatVfsFiles+0x4]
            lea ecx, [ecx + gTwatVfsFiles]
            cdq
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], edx
            mov dword ptr [ecx + 0xc], 0
            xor eax, eax
            pop esi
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
            nop
            nop
            nop
    }
}
