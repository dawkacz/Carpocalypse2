/* Original assembly of BrFixedAbs. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537110
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedAbs(br_fixed_ls a) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            mov eax, dword ptr [ebp + 8]
            test eax, eax
            jns L0053711d
            neg eax
    L0053711d:
            pop edx
            leave
            ret
    }
}
