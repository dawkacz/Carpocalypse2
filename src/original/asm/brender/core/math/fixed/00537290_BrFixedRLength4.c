/* Original assembly of BrFixedRLength4. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537290
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedRLength4(br_fixed_ls a, br_fixed_ls b, br_fixed_ls c, br_fixed_ls d) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            push edx
            push esi
            mov eax, dword ptr [ebp + 8]
            imul eax
            mov ebx, eax
            mov ecx, edx
            mov eax, dword ptr [ebp + 0xc]
            imul eax
            add ebx, eax
            adc ecx, edx
            mov eax, dword ptr [ebp + 0x10]
            imul eax
            add ebx, eax
            adc ecx, edx
            mov eax, dword ptr [ebp + 0x14]
            imul eax
            add ebx, eax
            adc ecx, edx
            call _BrFastRSqrt64
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
