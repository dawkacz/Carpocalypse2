/* Original assembly of pm_mem_read_colour. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053e626
br_uint_32 C2_NAKED C2_HOOK_CDECL pm_mem_read_colour(void* src, br_uint_32 src_qual, br_uint_32 bpp) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push es
            mov ebx, dword ptr [ebp + 0x10]
            mov edi, dword ptr [ebp + 8]
            mov es, word ptr [ebp + 0xc]
            xor eax, eax
            cmp ebx, 1
            je L0053e652
            cmp ebx, 2
            je L0053e65b
            cmp ebx, 3
            je L0053e66e
            cmp ebx, 4
            je L0053e665
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e652:
            mov al, byte ptr es:[edi]
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e65b:
            mov ax, word ptr es:[edi]
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e665:
            mov eax, dword ptr es:[edi]
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e66e:
            mov ah, byte ptr es:[edi + 2]
            shl eax, 8
            mov ah, byte ptr es:[edi + 1]
            mov al, byte ptr es:[edi]
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    }
}
