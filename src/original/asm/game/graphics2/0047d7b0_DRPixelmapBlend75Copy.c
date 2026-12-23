/* Original assembly of DRPixelmapBlend75Copy. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047d7b0
void C2_NAKED C2_HOOK_FASTCALL DRPixelmapBlend75Copy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, br_pixelmap* pSource) {
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            xor edi, edi
            cmp word ptr [esi + 0x36], di
            mov dword ptr [esp + 8], ecx
            jbe L0047d840
            movsx eax, dx
            mov dword ptr [esp + 0x14], eax
            push ebp
            movsx eax, word ptr [esp + 0x14]
            push ebx
            mov dword ptr [esp + 0x18], eax
    L0047d7d5:
            movsx edx, word ptr [ecx + 0x28]
            imul eax, edx
            mov edx, dword ptr [ecx + 8]
            mov ebp, dword ptr [esp + 0x1c]
            add eax, edx
            xor edx, edx
            add eax, ebp
            cmp word ptr [esi + 0x34], dx
            jbe L0047d82a
    L0047d7ef:
            movsx ecx, word ptr [esi + 0x28]
            mov ebx, edi
            mov ebp, dword ptr [esi + 8]
            imul ebx, ecx
            add ebx, edx
            xor ecx, ecx
            mov cl, byte ptr [ebx + ebp]
            mov ebx, dword ptr [gPalette_0074a5fc]
            shl ecx, 8
            mov ebp, dword ptr [ebx + 8]
            xor ebx, ebx
            mov bl, byte ptr [eax]
            add ecx, ebp
            inc edx
            inc eax
            mov cl, byte ptr [ecx + ebx]
            mov byte ptr [eax - 1], cl
            xor ecx, ecx
            mov cx, word ptr [esi + 0x34]
            cmp edx, ecx
            jl L0047d7ef
            mov ecx, dword ptr [esp + 0x10]
    L0047d82a:
            mov eax, dword ptr [esp + 0x18]
            xor edx, edx
            mov dx, word ptr [esi + 0x36]
            inc edi
            inc eax
            cmp edi, edx
            mov dword ptr [esp + 0x18], eax
            jl L0047d7d5
            pop ebx
            pop ebp
    L0047d840:
            pop edi
            pop esi
            pop ecx
            ret 8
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
