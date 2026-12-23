/* Original assembly of BrFixedSqr. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537457
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedSqr(br_fixed_ls a) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            mov eax, dword ptr [ebp + 8]
            imul eax
            shrd eax, edx, 0x10
            pop edx
            leave
            ret
    }
}
