/* Original assembly of _M_br_device_pixelmap_mem_rectangleCopyFrom. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053a3f0
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleCopyFrom(br_device_pixelmap* self, br_point* p, br_device_pixelmap* dest, br_rectangle* r) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0x10]
            sub esp, 0x18
            lea edx, [esp]
            push esi
            mov esi, dword ptr [esp + 0x20]
            push edi
            mov edi, dword ptr [esp + 0x2c]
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
            jne L0053a425
            pop edi
            pop esi
            add esp, 0x18
            ret
    L0053a425:
            xor ecx, ecx
            xor eax, eax
            mov cl, byte ptr [esi + 0x2c]
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            push ebp
            mov ax, word ptr [ecx*8 + pmTypeInfo]
            mov ecx, dword ptr [esp + 0x1c]
            shr eax, 3
            cmp ecx, edx
            push ebx
            mov dword ptr [esp + 0x2c], eax
            jne L0053a56c
            mov bp, word ptr [esi + 0x28]
            mov bx, word ptr [edi + 0x28]
            cmp bp, bx
            jne L0053a56c
            mov dl, byte ptr [esi + 0x2d]
            and dl, 6
            cmp dl, 6
            jne L0053a56c
            mov dl, byte ptr [edi + 0x2d]
            and dl, 6
            cmp dl, 6
            jne L0053a56c
            test bp, bp
            push eax
            jle L0053a4f4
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
            movsx ebp, bp
            imul ecx, ebp
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            add edx, ecx
            mov ebp, dword ptr [esp + 0x20]
            push edx
            mov edx, dword ptr [edi + 0xc]
            xor ecx, ecx
            push edx
            mov cx, word ptr [edi + 0x30]
            mov edx, dword ptr [esp + 0x24]
            add ecx, edx
            xor edx, edx
            mov dx, word ptr [edi + 0x32]
            imul ecx, eax
            movsx eax, bx
            add edx, ebp
            mov esi, dword ptr [edi + 8]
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
    L0053a4f4:
            mov edx, dword ptr [esp + 0x28]
            imul ecx, edx
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            add ecx, dword ptr [esp + 0x28]
            movsx ebp, bp
            lea ecx, [ecx + edx - 1]
            imul ecx, ebp
            xor ebp, ebp
            mov bp, word ptr [esi + 0x30]
            add ebp, dword ptr [esp + 0x24]
            imul ebp, eax
            add ecx, ebp
            mov ebp, dword ptr [esi + 8]
            add ecx, ebp
            mov esi, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [edi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x32]
            mov ebp, dword ptr [esp + 0x24]
            add ecx, esi
            mov esi, dword ptr [edi + 8]
            lea edx, [ecx + edx - 1]
            movsx ecx, bx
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
    L0053a56c:
            mov dx, word ptr [edi + 0x28]
            test dl, 7
            jne L0053a5e9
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
    L0053a5e9:
            mov ebp, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov bx, word ptr [esi + 0x30]
            mov dword ptr [esp + 0x34], 0
            add ebx, ebp
            mov ebp, dword ptr [esp + 0x14]
            imul ebx, eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            add eax, ebp
            movsx ebp, word ptr [esi + 0x28]
            imul eax, ebp
            mov ebp, dword ptr [esi + 8]
            add ebx, eax
            mov eax, dword ptr [esp + 0x18]
            add ebx, ebp
            xor ebp, ebp
            mov bp, word ptr [edi + 0x30]
            add ebp, eax
            xor eax, eax
            mov ax, word ptr [edi + 0x32]
            imul ebp, dword ptr [esp + 0x2c]
            add eax, dword ptr [esp + 0x1c]
            movsx edx, dx
            imul eax, edx
            mov edx, dword ptr [edi + 8]
            add ebp, eax
            mov eax, dword ptr [esp + 0x24]
            add ebp, edx
            test eax, eax
            jbe L0053a685
            jmp L0053a650
    L0053a64c:
            mov ecx, dword ptr [esp + 0x20]
    L0053a650:
            mov eax, dword ptr [esp + 0x2c]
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
            mov eax, dword ptr [esp + 0x4c]
            add esp, 0x18
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x24]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x34], eax
            jb L0053a64c
    L0053a685:
            pop ebx
            pop ebp
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x18
            ret
            nop
    }
}
