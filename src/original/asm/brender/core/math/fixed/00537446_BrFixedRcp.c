/* Original assembly of BrFixedRcp. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537446
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedRcp(br_fixed_ls a) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            mov edx, 1
            xor eax, eax
            idiv dword ptr [ebp + 8]
            pop edx
            leave
            ret
    }
}
