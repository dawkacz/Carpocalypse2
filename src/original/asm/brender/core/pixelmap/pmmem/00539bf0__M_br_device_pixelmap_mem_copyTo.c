/* Original assembly of _M_br_device_pixelmap_mem_copyTo. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00539bf0
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyTo(br_device_pixelmap* self, br_device_pixelmap* src) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            xor eax, eax
            push edi
            mov al, byte ptr [esi + 0x2c]
            mov edi, dword ptr [esp + 0x18]
            mov dx, word ptr [esi + 0x28]
            mov ax, word ptr [eax*8 + pmTypeInfo]
            mov bp, word ptr [edi + 0x28]
            shr eax, 3
            cmp dx, bp
            jne L00539d19
            mov cl, byte ptr [esi + 0x2d]
            and cl, 6
            cmp cl, 6
            jne L00539d19
            mov cl, byte ptr [edi + 0x2d]
            and cl, 6
            cmp cl, 6
            jne L00539d19
            test dx, dx
            jle L00539ca5
            xor ecx, ecx
            xor ebx, ebx
            mov cx, word ptr [esi + 0x36]
            mov bx, word ptr [esi + 0x34]
            imul ecx, ebx
            movsx eax, al
            push eax
            push ecx
            mov ecx, dword ptr [edi + 0xc]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x32]
            movsx ebx, bp
            imul ecx, ebx
            xor ebx, ebx
            mov bx, word ptr [edi + 0x30]
            imul ebx, eax
            add ecx, ebx
            mov ebx, dword ptr [edi + 8]
            add ecx, ebx
            mov edi, dword ptr [esi + 8]
            push ecx
            mov ecx, dword ptr [esi + 0xc]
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
            call pm_mem_copy_colour
            add esp, 0x18
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00539ca5:
            movsx ecx, al
            xor eax, eax
            xor ebx, ebx
            mov ax, word ptr [esi + 0x36]
            mov bx, word ptr [esi + 0x34]
            imul ebx, eax
            push ecx
            push ebx
            mov ebx, dword ptr [edi + 0xc]
            xor ebp, ebp
            mov bp, word ptr [edi + 0x36]
            push ebx
            xor ebx, ebx
            mov bx, word ptr [edi + 0x32]
            movsx edx, dx
            lea ebx, [ebx + ebp - 1]
            movsx ebp, word ptr [edi + 0x28]
            imul ebx, ebp
            xor ebp, ebp
            mov bp, word ptr [edi + 0x30]
            imul ebp, ecx
            add ebx, ebp
            mov ebp, dword ptr [edi + 8]
            mov edi, dword ptr [esi + 0xc]
            add ebx, ebp
            push ebx
            push edi
            xor edi, edi
            mov di, word ptr [esi + 0x32]
            lea eax, [edi + eax - 1]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            imul edx, ecx
            add eax, edx
            mov edx, dword ptr [esi + 8]
            add eax, edx
            push eax
            call pm_mem_copy_colour
            add esp, 0x18
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00539d19:
            test dl, 7
            jne L00539d57
            movsx eax, al
            movsx ecx, bp
            push eax
            push ecx
            movsx edx, dx
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [esi + 0x36]
            mov cx, word ptr [esi + 0x34]
            push edx
            mov edx, dword ptr [edi + 0xc]
            push eax
            mov eax, dword ptr [edi + 8]
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            push edx
            mov edx, dword ptr [esi + 8]
            push eax
            push ecx
            push edx
            call pm_mem_copy_colour_rowbyrow
            add esp, 0x24
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00539d57:
            cmp word ptr [esi + 0x36], 0
            mov ebx, dword ptr [edi + 8]
            mov ebp, dword ptr [esi + 8]
            mov dword ptr [esp + 0x14], 0
            jbe L00539db0
            movsx eax, al
            mov dword ptr [esp + 0x18], eax
    L00539d73:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edi + 0xc]
            xor edx, edx
            push ecx
            mov dx, word ptr [esi + 0x34]
            mov ecx, dword ptr [esi + 0xc]
            push edx
            push eax
            push ebx
            push ecx
            push ebp
            call pm_mem_copy_colour
            movsx eax, word ptr [esi + 0x28]
            movsx edx, word ptr [edi + 0x28]
            add ebp, eax
            mov eax, dword ptr [esp + 0x2c]
            xor ecx, ecx
            add esp, 0x18
            mov cx, word ptr [esi + 0x36]
            add ebx, edx
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jb L00539d73
    L00539db0:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
    }
}
