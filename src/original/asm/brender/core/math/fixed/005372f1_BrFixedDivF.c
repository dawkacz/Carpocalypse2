/* Original assembly of BrFixedDivF. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005372f1
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedDivF(br_fixed_ls a, br_fixed_ls b) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            mov edx, dword ptr [ebp + 8]
            xor eax, eax
            sar edx, 1
            rcr eax, 1
            div dword ptr [ebp + 0xc]
            pop edx
            leave
            ret
    }
}
