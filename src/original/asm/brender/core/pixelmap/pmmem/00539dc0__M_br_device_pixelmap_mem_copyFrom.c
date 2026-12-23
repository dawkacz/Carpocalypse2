/* Original assembly of _M_br_device_pixelmap_mem_copyFrom. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00539dc0
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyFrom(br_device_pixelmap* self, br_device_pixelmap* dest) {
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
            mov bx, word ptr [edi + 0x28]
            shr eax, 3
            cmp dx, bx
            jne L00539ee8
            mov cl, byte ptr [esi + 0x2d]
            and cl, 6
            cmp cl, 6
            jne L00539ee8
            mov cl, byte ptr [edi + 0x2d]
            and cl, 6
            cmp cl, 6
            jne L00539ee8
            test dx, dx
            jle L00539e75
            xor ecx, ecx
            xor ebp, ebp
            mov cx, word ptr [esi + 0x36]
            mov bp, word ptr [esi + 0x34]
            imul ecx, ebp
            movsx eax, al
            push eax
            push ecx
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esi + 8]
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            movsx edx, dx
            imul ecx, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            mov esi, dword ptr [edi + 8]
            imul edx, eax
            add ecx, edx
            xor edx, edx
            add ecx, ebp
            mov dx, word ptr [edi + 0x32]
            push ecx
            mov ecx, dword ptr [edi + 0xc]
            push ecx
            movsx ecx, bx
            imul edx, ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0x30]
            imul ecx, eax
            add edx, ecx
            add edx, esi
            push edx
            call pm_mem_copy_colour
            add esp, 0x18
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00539e75:
            movsx ecx, al
            xor eax, eax
            xor ebp, ebp
            mov ax, word ptr [esi + 0x36]
            mov bp, word ptr [esi + 0x34]
            imul ebp, eax
            push ecx
            push ebp
            mov ebp, dword ptr [esi + 0xc]
            push ebp
            xor ebp, ebp
            mov bp, word ptr [esi + 0x32]
            movsx edx, dx
            lea eax, [ebp + eax - 1]
            mov ebp, dword ptr [esi + 8]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            mov esi, dword ptr [edi + 8]
            imul edx, ecx
            add eax, edx
            xor edx, edx
            add eax, ebp
            mov dx, word ptr [edi + 0x32]
            push eax
            mov eax, dword ptr [edi + 0xc]
            push eax
            xor eax, eax
            mov ax, word ptr [edi + 0x36]
            lea edx, [edx + eax - 1]
            movsx eax, bx
            imul edx, eax
            xor eax, eax
            mov ax, word ptr [edi + 0x30]
            imul eax, ecx
            add edx, eax
            add edx, esi
            push edx
            call pm_mem_copy_colour
            add esp, 0x18
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00539ee8:
            test bl, 7
            jne L00539f26
            movsx ecx, al
            movsx edx, dx
            push ecx
            push edx
            movsx eax, bx
            xor ecx, ecx
            xor edx, edx
            mov cx, word ptr [esi + 0x36]
            mov dx, word ptr [esi + 0x34]
            push eax
            mov eax, dword ptr [esi + 0xc]
            push ecx
            mov ecx, dword ptr [esi + 8]
            push edx
            mov edx, dword ptr [edi + 0xc]
            push eax
            mov eax, dword ptr [edi + 8]
            push ecx
            push edx
            push eax
            call pm_mem_copy_colour_rowbyrow
            add esp, 0x24
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00539f26:
            cmp word ptr [esi + 0x36], 0
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 8]
            mov dword ptr [esp + 0x14], 0
            jbe L00539f7f
            movsx ecx, al
            mov dword ptr [esp + 0x18], ecx
    L00539f42:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esi + 0xc]
            xor eax, eax
            push edx
            mov ax, word ptr [esi + 0x34]
            mov edx, dword ptr [edi + 0xc]
            push eax
            push ecx
            push ebx
            push edx
            push ebp
            call pm_mem_copy_colour
            movsx eax, word ptr [esi + 0x28]
            movsx ecx, word ptr [edi + 0x28]
            add ebx, eax
            mov eax, dword ptr [esp + 0x2c]
            xor edx, edx
            add esp, 0x18
            mov dx, word ptr [esi + 0x36]
            add ebp, ecx
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x14], eax
            jb L00539f42
    L00539f7f:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
    }
}
