/* Original assembly of BrFixedFMac4. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053740b
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedFMac4(br_fixed_lsf a, br_fixed_ls b, br_fixed_lsf c, br_fixed_ls d, br_fixed_lsf e, br_fixed_ls f, br_fixed_lsf g, br_fixed_ls h) {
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
            add ebx, eax
            adc ecx, edx
            movsx eax, word ptr [ebp + 0x18]
            imul dword ptr [ebp + 0x1c]
            add ebx, eax
            adc ecx, edx
            movsx eax, word ptr [ebp + 0x20]
            imul dword ptr [ebp + 0x24]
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
