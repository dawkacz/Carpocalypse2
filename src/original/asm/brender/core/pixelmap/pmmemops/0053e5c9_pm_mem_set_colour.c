/* Original assembly of pm_mem_set_colour. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053e5c9
void C2_NAKED C2_HOOK_CDECL pm_mem_set_colour(br_uint_8* dest, br_uint_32 dest_qual, br_uint_32 bpp, br_uint_32 colour) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push es
            mov eax, dword ptr [ebp + 0x14]
            mov ebx, dword ptr [ebp + 0x10]
            mov edi, dword ptr [ebp + 8]
            mov es, word ptr [ebp + 0xc]
            cmp ebx, 1
            je L0053e5f6
            cmp ebx, 2
            je L0053e5ff
            cmp ebx, 3
            je L0053e612
            cmp ebx, 4
            je L0053e609
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e5f6:
            mov byte ptr es:[edi], al
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e5ff:
            mov word ptr es:[edi], ax
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e609:
            mov dword ptr es:[edi], eax
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e612:
            mov byte ptr es:[edi], al
            mov byte ptr es:[edi + 1], ah
            shr eax, 8
            mov byte ptr es:[edi + 2], ah
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    }
}
