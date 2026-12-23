/* Original assembly of FUN_00537304. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537304
br_fixed_ls C2_NAKED C2_HOOK_CDECL FUN_00537304(br_fixed_ls a, br_fixed_ls b) {
    __asm {
            push ebp
            mov ebp, esp
            push edx
            mov edx, dword ptr [ebp + 8]
            mov eax, edx
            shl eax, 0x1e
            sar edx, 2
            idiv dword ptr [ebp + 0xc]
            neg eax
            add eax, eax
            add eax, 0x80000000
            pop edx
            leave
            ret
    }
}
