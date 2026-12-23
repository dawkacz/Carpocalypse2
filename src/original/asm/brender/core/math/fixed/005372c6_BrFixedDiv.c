/* Original assembly of BrFixedDiv. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005372c6
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedDiv(br_fixed_ls a, br_fixed_ls b) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            mov edx, dword ptr [ebp + 8]
            mov eax, edx
            shl eax, 0x10
            sar edx, 0x10
            idiv dword ptr [ebp + 0xc]
            pop edx
            leave
            ret
    }
}
