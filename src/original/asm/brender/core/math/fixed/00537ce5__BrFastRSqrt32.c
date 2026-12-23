/* Original assembly of _BrFastRSqrt32. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537ce5
uint32_t C2_NAKED C2_HOOK_CDECL _BrFastRSqrt32(uint32_t v) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            mov ebx, dword ptr [ebp + 8]
            xor eax, eax
            bsr ecx, ebx
            je L00537d0a
            or cl, 1
            ror ebx, cl
            ror ebx, 1
            shr ebx, 0x18
            mov ax, word ptr [ebx*2 + fast_sqrt_table+0x100]
            shr cl, 1
            shr eax, cl
    L00537d0a:
            pop ecx
            pop ebx
            leave
            ret
    }
}
