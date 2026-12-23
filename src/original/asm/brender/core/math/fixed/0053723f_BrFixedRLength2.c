/* Original assembly of BrFixedRLength2. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053723f
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedRLength2(br_fixed_ls a, br_fixed_ls b) {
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
            call _BrFastRSqrt64
            pop esi
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
