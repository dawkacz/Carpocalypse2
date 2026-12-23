/* Original assembly of _M_br_device_pixelmap_mem_rectangleFill. pmmem.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053a6b0
br_error C2_NAKED C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleFill(br_device_pixelmap* self, br_rectangle* rect, br_uint_32 colour) {
    __asm {
            mov eax, dword ptr [esp + 8]
            sub esp, 0x10
            lea ecx, [esp]
            push esi
            mov esi, dword ptr [esp + 0x18]
            push esi
            push eax
            push ecx
            call PixelmapRectangleClip
            add esp, 0xc
            test eax, eax
            jne L0053a6d4
            pop esi
            add esp, 0x10
            ret
    L0053a6d4:
            xor edx, edx
            mov eax, dword ptr [esp + 0xc]
            mov dl, byte ptr [esi + 0x2c]
            push edi
            push ebp
            push ebx
            mov cx, word ptr [edx*8 + pmTypeInfo]
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            shr ecx, 3
            cmp eax, edx
            jne L0053a7aa
            mov dl, byte ptr [esi + 0x2d]
            and dl, 6
            cmp dl, 6
            jne L0053a7aa
            mov dx, word ptr [esi + 0x28]
            mov edi, dword ptr [esp + 0x2c]
            movsx ecx, cl
            test dx, dx
            push edi
            push ecx
            jle L0053a75f
            imul eax, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x18]
            push eax
            mov eax, dword ptr [esi + 0xc]
            mov ebx, dword ptr [esp + 0x20]
            push eax
            xor eax, eax
            mov ax, word ptr [esi + 0x30]
            add eax, ebp
            imul eax, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            movsx edx, dx
            add ecx, ebx
            imul ecx, edx
            mov edx, dword ptr [esi + 8]
            add eax, ecx
            add eax, edx
            push eax
            call pm_mem_fill_colour
            add esp, 0x14
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x10
            ret
    L0053a75f:
            mov edi, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x1c]
            imul eax, edi
            push eax
            mov eax, dword ptr [esi + 0xc]
            push eax
            xor eax, eax
            mov ax, word ptr [esi + 0x32]
            mov ebx, dword ptr [esp + 0x20]
            add eax, ebp
            movsx edx, dx
            lea eax, [eax + edi - 1]
            imul eax, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x30]
            add edx, ebx
            imul edx, ecx
            add eax, edx
            mov edx, dword ptr [esi + 8]
            add eax, edx
            push eax
            call pm_mem_fill_colour
            add esp, 0x14
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x10
            ret
    L0053a7aa:
            mov dx, word ptr [esi + 0x28]
            test dl, 7
            jne L0053a802
            mov edi, dword ptr [esp + 0x2c]
            mov ebp, dword ptr [esp + 0x10]
            movsx ecx, cl
            movsx edx, dx
            push edi
            mov edi, dword ptr [esp + 0x20]
            push ecx
            push edx
            push edi
            push eax
            mov eax, dword ptr [esi + 0xc]
            mov ebx, dword ptr [esp + 0x28]
            push eax
            xor eax, eax
            mov ax, word ptr [esi + 0x30]
            add eax, ebp
            imul eax, ecx
            xor ecx, ecx
            mov cx, word ptr [esi + 0x32]
            add ecx, ebx
            imul ecx, edx
            mov edx, dword ptr [esi + 8]
            add eax, ecx
            add eax, edx
            push eax
            call pm_mem_fill_colour_rect
            add esp, 0x1c
            xor eax, eax
            pop ebx
            pop ebp
            pop edi
            pop esi
            add esp, 0x10
            ret
    L0053a802:
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x1c]
            add edx, edi
            cmp edi, edx
            jae L0053a863
            mov ebp, dword ptr [esp + 0x2c]
            movsx ebx, cl
            jmp L0053a81d
    L0053a819:
            mov eax, dword ptr [esp + 0x18]
    L0053a81d:
            mov edx, dword ptr [esp + 0x10]
            push ebp
            push ebx
            push eax
            mov eax, dword ptr [esi + 0xc]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x30]
            push eax
            xor eax, eax
            add edx, ecx
            mov ax, word ptr [esi + 0x32]
            mov ecx, edi
            add ecx, eax
            imul edx, ebx
            movsx eax, word ptr [esi + 0x28]
            imul ecx, eax
            add edx, ecx
            mov ecx, dword ptr [esi + 8]
            add edx, ecx
            push edx
            call pm_mem_fill_colour
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x28]
            add esp, 0x14
            inc edi
            add edx, ecx
            cmp edi, edx
            jb L0053a819
    L0053a863:
            pop ebx
            pop ebp
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x10
            ret
            nop
            nop
            nop
    }
}
