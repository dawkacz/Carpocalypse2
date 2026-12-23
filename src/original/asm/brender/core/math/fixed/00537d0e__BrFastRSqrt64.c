/* Original assembly of _BrFastRSqrt64. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537d0e
br_uint_32 C2_NAKED C2_HOOK_FASTCALL _BrFastRSqrt64(uint64_t v) {
    __asm {
            and ecx, ecx
            jne L00537d30
            xor eax, eax
            bsr ecx, ebx
            je L00537d2f
            or cl, 1
            ror ebx, cl
            ror ebx, 1
            shr ebx, 0x18
            mov ax, word ptr [ebx*2 + fast_sqrt_table+0x100]
            shr cl, 1
            shr eax, cl
    L00537d2f:
            ret
    L00537d30:
            mov edx, ecx
            bsr eax, ecx
            mov cl, 0x1f
            sub cl, al
            and cl, 0xfe
            shld edx, ebx, cl
            shr edx, 0x18
            mov ax, word ptr [edx*2 + fast_sqrt_table+0x100]
            neg ecx
            add ecx, 0x1e
            shr cl, 1
            shr eax, cl
            ret
    }
}
