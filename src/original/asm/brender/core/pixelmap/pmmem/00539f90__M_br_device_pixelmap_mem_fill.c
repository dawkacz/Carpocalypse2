/* Original assembly of _M_br_device_pixelmap_mem_fill. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00539f90
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_fill(br_device_pixelmap* self, br_uint_32 colour) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            xor eax, eax
            push edi
            mov al, byte ptr [esi + 0x2c]
            mov cl, byte ptr [esi + 0x2d]
            and cl, 6
            mov ax, word ptr [eax*8 + pmTypeInfo]
            shr eax, 3
            cmp cl, 6
            jne L0053a056
            mov dx, word ptr [esi + 0x28]
            test dx, dx
            jle L0053a009
            mov ecx, dword ptr [esp + 0x18]
            xor edi, edi
            mov di, word ptr [esi + 0x34]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x36]
            imul ecx, edi
            movsx eax, al
            push eax
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esi + 8]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            movsx edx, dx
            imul ecx, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            imul edx, eax
            add ecx, edx
            add ecx, edi
            push ecx
            call pm_mem_fill_colour
            add esp, 0x14
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0053a009:
            mov edi, dword ptr [esp + 0x18]
            movsx ecx, al
            push edi
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            xor edi, edi
            mov di, word ptr [esi + 0x34]
            push ecx
            imul edi, eax
            push edi
            mov edi, dword ptr [esi + 0xc]
            push edi
            xor edi, edi
            mov di, word ptr [esi + 0x32]
            movsx edx, dx
            lea eax, [edi + eax - 1]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            imul edx, ecx
            add eax, edx
            mov edx, dword ptr [esi + 8]
            add eax, edx
            push eax
            call pm_mem_fill_colour
            add esp, 0x14
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0053a056:
            mov cx, word ptr [esi + 0x28]
            test cl, 7
            jne L0053a0a7
            mov edx, dword ptr [esp + 0x18]
            mov edi, dword ptr [esi + 8]
            movsx eax, al
            movsx ecx, cx
            push edx
            xor edx, edx
            mov dx, word ptr [esi + 0x36]
            push eax
            push ecx
            push edx
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            push edx
            mov edx, dword ptr [esi + 0xc]
            push edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            imul edx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            imul eax, ecx
            add edx, eax
            add edx, edi
            push edx
            call pm_mem_fill_colour_rect
            add esp, 0x1c
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0053a0a7:
            mov edi, dword ptr [esi + 8]
            xor ebx, ebx
            cmp word ptr [esi + 0x36], bx
            jbe L0053a0e0
            movsx ebp, al
    L0053a0b5:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esi + 0xc]
            xor edx, edx
            push ecx
            mov dx, word ptr [esi + 0x34]
            push ebp
            push edx
            push eax
            push edi
            call pm_mem_fill_colour
            movsx ecx, word ptr [esi + 0x28]
            xor edx, edx
            add esp, 0x14
            mov dx, word ptr [esi + 0x36]
            add edi, ecx
            inc ebx
            cmp ebx, edx
            jb L0053a0b5
    L0053a0e0:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
    }
}
