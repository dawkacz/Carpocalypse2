/* Original assembly of BrResSize. resource.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005279f0
br_uint_32 C2_NAKED C2_HOOK_CDECL BrResSize(void* vres) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            mov dl, byte ptr [ecx - 1]
            lea eax, [ecx - 1]
            test dl, dl
            jne L00527a0a
    L005279fe:
            mov ecx, eax
            mov dl, byte ptr [ecx - 1]
            lea eax, [ecx - 1]
            test dl, dl
            je L005279fe
    L00527a0a:
            xor eax, eax
            xor edx, edx
            mov ah, byte ptr [ecx - 0xa]
            mov dl, byte ptr [ecx - 0xc]
            mov al, byte ptr [ecx - 0xb]
            shl eax, 8
            or eax, edx
            lea eax, [eax*4 - 0x18]
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
