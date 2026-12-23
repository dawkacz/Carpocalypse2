/* Original assembly of BrFixedMac2Div. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537332
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedMac2Div(br_fixed_ls a, br_fixed_ls b, br_fixed_ls c, br_fixed_ls d, br_fixed_ls e) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            push ebx
            push ecx
            mov eax, dword ptr [ebp + 8]
            imul dword ptr [ebp + 0xc]
            mov ebx, eax
            mov ecx, edx
            mov eax, dword ptr [ebp + 0x10]
            imul dword ptr [ebp + 0x14]
            add eax, ebx
            adc edx, ecx
            idiv dword ptr [ebp + 0x18]
            pop ecx
            pop ebx
            pop edx
            leave
            ret
    }
}
