/* Original assembly of BrFixedCos. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537516
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrFixedCos(br_angle a) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            push edx
            mov ax, word ptr [ebp + 8]
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_sin_table+0x80]
            mov dx, word ptr [ebx*2 + fixed_sin_table+0x82]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            cwde
            add eax, eax
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
