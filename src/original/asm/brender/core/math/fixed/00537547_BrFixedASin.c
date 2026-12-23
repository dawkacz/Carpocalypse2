/* Original assembly of BrFixedASin. fixed.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00537547
br_angle C2_NAKED C2_HOOK_CDECL BrFixedASin(br_fixed_ls a) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push ecx
            push edx
            mov eax, dword ptr [ebp + 8]
            add eax, 0x10000
            sar eax, 1
            xor ebx, ebx
            _emit 0x86
        _emit 0xdc
            mov cx, word ptr [ebx*2 + fixed_asin_table]
            mov dx, word ptr [ebx*2 + fixed_asin_table+0x2]
            sub edx, ecx
            imul dx
            mov al, ah
            mov ah, dl
            add eax, ecx
            pop edx
            pop ecx
            pop ebx
            leave
            ret
    }
}
