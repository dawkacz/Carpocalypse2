/* Original assembly of _M_br_device_pixelmap_mem_rectangleCopyTo. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053a150
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleCopyTo(br_device_pixelmap* self, br_point* p, br_device_pixelmap* src, br_rectangle* r) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0x10]
            sub esp, 0x18
            lea edx, [esp]
            push esi
            mov esi, dword ptr [esp + 0x28]
            push edi
            mov edi, dword ptr [esp + 0x24]
            push esi
            push edi
            push eax
            push ecx
            lea eax, [esp + 0x20]
            push edx
            push eax
            call PixelmapRectangleClipTwo
            add esp, 0x18
            test eax, eax
            jne L0053a185
            pop edi
            pop esi
            add esp, 0x18
            ret
    L0053a185:
            xor ecx, ecx
            xor eax, eax
            mov cl, byte ptr [edi + 0x2c]
            xor edx, edx
            mov dx, word ptr [edi + 0x34]
            push ebp
            mov ax, word ptr [ecx*8 + pmTypeInfo]
            mov ecx, dword ptr [esp + 0x1c]
            shr eax, 3
            cmp ecx, edx
            push ebx
            mov dword ptr [esp + 0x34], eax
            jne L0053a2ca
            mov bp, word ptr [edi + 0x28]
            mov bx, word ptr [esi + 0x28]
            cmp bp, bx
            jne L0053a2ca
            mov dl, byte ptr [edi + 0x2d]
            and dl, 6
            cmp dl, 6
            jne L0053a2ca
            mov dl, byte ptr [esi + 0x2d]
            and dl, 6
            cmp dl, 6
            jne L0053a2ca
            test bp, bp
            push eax
            jle L0053a252
            imul ecx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            xor edx, edx
            push ecx
            mov dx, word ptr [esi + 0x30]
            mov ecx, dword ptr [esp + 0x24]
            add edx, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            imul edx, eax
            add ecx, dword ptr [esp + 0x28]
            movsx ebx, bx
            imul ecx, ebx
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            add edx, ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x30]
            push edx
            mov edx, dword ptr [edi + 0xc]
            mov esi, dword ptr [edi + 8]
            push edx
            mov edx, dword ptr [esp + 0x24]
            add ecx, edx
            xor edx, edx
            mov dx, word ptr [edi + 0x32]
            imul ecx, eax
            add edx, dword ptr [esp + 0x28]
            movsx eax, bp
            imul edx, eax
            add ecx, edx
            add ecx, esi
            push ecx
            call pm_mem_copy_colour
            add esp, 0x18
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x18
            ret
    L0053a252:
            mov edx, dword ptr [esp + 0x28]
            imul ecx, edx
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            add ecx, dword ptr [esp + 0x28]
            movsx ebx, bx
            lea ecx, [ecx + edx - 1]
            imul ecx, ebx
            xor ebx, ebx
            mov bx, word ptr [esi + 0x30]
            add ebx, dword ptr [esp + 0x24]
            imul ebx, eax
            add ecx, ebx
            mov ebx, dword ptr [esi + 8]
            add ecx, ebx
            mov esi, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [edi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x32]
            add ecx, esi
            mov esi, dword ptr [edi + 8]
            lea edx, [ecx + edx - 1]
            movsx ecx, bp
            mov ebp, dword ptr [esp + 0x24]
            imul edx, ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x30]
            add ecx, ebp
            imul ecx, eax
            add edx, ecx
            add edx, esi
            push edx
            call pm_mem_copy_colour
            add esp, 0x18
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x18
            ret
    L0053a2ca:
            mov dx, word ptr [edi + 0x28]
            test dl, 7
            jne L0053a347
            movsx ebp, word ptr [esi + 0x28]
            mov ebx, dword ptr [esp + 0x24]
            push eax
            movsx edx, dx
            push ebp
            push edx
            push ebx
            mov ebx, dword ptr [esp + 0x28]
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            add ecx, ebx
            xor ebx, ebx
            mov bx, word ptr [esi + 0x32]
            imul ecx, eax
            add ebx, dword ptr [esp + 0x34]
            imul ebx, ebp
            add ecx, ebx
            mov ebx, dword ptr [esi + 8]
            add ecx, ebx
            mov esi, dword ptr [esp + 0x28]
            push ecx
            mov ecx, dword ptr [edi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x30]
            mov ebp, dword ptr [esp + 0x34]
            add ecx, esi
            mov esi, dword ptr [edi + 8]
            imul ecx, eax
            xor eax, eax
            mov ax, word ptr [edi + 0x32]
            add eax, ebp
            imul eax, edx
            add ecx, eax
            add ecx, esi
            push ecx
            call pm_mem_copy_colour_rowbyrow
            add esp, 0x24
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x18
            ret
    L0053a347:
            mov ebp, dword ptr [esp + 0x18]
            xor ebx, ebx
            mov bx, word ptr [esi + 0x30]
            mov dword ptr [esp + 0x2c], 0
            add ebx, ebp
            mov ebp, dword ptr [esp + 0x1c]
            imul ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add eax, ebp
            movsx ebp, word ptr [esi + 0x28]
            imul eax, ebp
            mov ebp, dword ptr [esi + 8]
            add ebx, eax
            mov eax, dword ptr [esp + 0x10]
            add ebx, ebp
            xor ebp, ebp
            mov bp, word ptr [edi + 0x30]
            add ebp, eax
            xor eax, eax
            mov ax, word ptr [edi + 0x32]
            imul ebp, dword ptr [esp + 0x34]
            add eax, dword ptr [esp + 0x14]
            movsx edx, dx
            imul eax, edx
            mov edx, dword ptr [edi + 8]
            add ebp, eax
            mov eax, dword ptr [esp + 0x24]
            add ebp, edx
            test eax, eax
            jbe L0053a3e3
            jmp L0053a3ae
    L0053a3aa:
            mov ecx, dword ptr [esp + 0x20]
    L0053a3ae:
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [edi + 0xc]
            push eax
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            push ecx
            push ebx
            push edx
            push ebp
            call pm_mem_copy_colour
            movsx eax, word ptr [esi + 0x28]
            movsx ecx, word ptr [edi + 0x28]
            add ebx, eax
            mov eax, dword ptr [esp + 0x44]
            add esp, 0x18
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x24]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x2c], eax
            jb L0053a3aa
    L0053a3e3:
            pop ebx
            pop ebp
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x18
            ret
            nop
            nop
            nop
    }
}
