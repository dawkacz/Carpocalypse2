/* Original assembly of BrFixedFMac2. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005373b6
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedFMac2(br_fixed_lsf a, br_fixed_ls b, br_fixed_lsf c, br_fixed_ls d) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            push ebx
            push ecx
            movsx eax, word ptr [ebp + 8]
            imul dword ptr [ebp + 0xc]
            mov ebx, eax
            mov ecx, edx
            movsx eax, word ptr [ebp + 0x10]
            imul dword ptr [ebp + 0x14]
            add eax, ebx
            adc edx, ecx
            shrd eax, edx, 0xf
            pop ecx
            pop ebx
            pop edx
            leave
            ret
    }
}
