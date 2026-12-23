/* Original assembly of BrFixedSqr2. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537467
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedSqr2(br_fixed_ls a, br_fixed_ls b) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            push ebx
            push ecx
            mov eax, dword ptr [ebp + 8]
            imul eax
            mov ebx, eax
            mov ecx, edx
            mov eax, dword ptr [ebp + 0xc]
            imul eax
            add eax, ebx
            adc edx, ecx
            shrd eax, edx, 0x10
            pop ecx
            pop ebx
            pop edx
            leave
            ret
    }
}
