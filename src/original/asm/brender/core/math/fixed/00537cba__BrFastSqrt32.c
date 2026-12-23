/* Original assembly of _BrFastSqrt32. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537cba
uint16_t C2_NAKED C2_HOOK_CDECL _BrFastSqrt32(uint32_t v) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            mov ebx, dword ptr [ebp + 8]
            xor eax, eax
            bsr ecx, ebx
            je L00537ce1
            or cl, 1
            inc cl
            ror ebx, cl
            shr ebx, 0x18
            mov bx, word ptr [ebx*2 + fixed_atan_table+0x182]
            shr cl, 1
            shld ax, bx, cl
    L00537ce1:
            pop ecx
            pop ebx
            leave
            ret
    }
}
