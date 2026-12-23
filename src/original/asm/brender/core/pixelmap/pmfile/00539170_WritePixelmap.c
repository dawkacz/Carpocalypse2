/* Original assembly of WritePixelmap. pmfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00539170
int C2_NAKED C2_HOOK_STDCALL WritePixelmap(br_pixelmap* pp, br_datafile* df) {
    __asm {
    L00539170:
            sub esp, 0x48
            push ebx
            mov ebx, dword ptr [esp + 0x50]
            push ebp
            push esi
            push edi
            push 1
            push ebx
            call BrPixelmapDirectLock
            mov ecx, 0x11
            mov esi, ebx
            lea edi, [esp + 0x1c]
            add esp, 8
            rep movsd
            mov eax, dword ptr [esp + 0x40]
            mov esi, dword ptr [esp + 0x60]
            and eax, 0xff
            lea edx, [esp + 0x14]
            mov edi, dword ptr [esi + 4]
            push edx
            mov cx, word ptr [eax*8 + pmTypeInfo]
            push offset br_pixelmap_F
            shr cx, 3
            imul ecx, dword ptr [esp + 0x50]
            push esi
            mov word ptr [esp + 0x48], cx
            call dword ptr [edi + 0x24]
            push eax
            push 0x3d
            push esi
            call dword ptr [edi + 8]
            mov eax, dword ptr [esi + 4]
            lea ecx, [esp + 0x14]
            push ecx
            push offset br_pixelmap_F
            push esi
            call dword ptr [eax + 0x1c]
            mov eax, dword ptr [ebx + 0x10]
            test eax, eax
            je L005391f8
            push esi
            push eax
            call L00539170
            mov edx, dword ptr [esi + 4]
            push 0
            push 0x22
            push esi
            call dword ptr [edx + 8]
    L005391f8:
            xor eax, eax
            xor ecx, ecx
            mov al, byte ptr [ebx + 0x2c]
            xor ebp, ebp
            shl eax, 3
            xor edx, edx
            xor edi, edi
            mov cx, word ptr [eax + pmTypeInfo]
            mov bp, word ptr [eax + pmTypeInfo+0x2]
            mov dx, word ptr [ebx + 0x34]
            mov di, word ptr [ebx + 0x32]
            shr ecx, 3
            mov eax, ecx
            mov dword ptr [esp + 0x60], edx
            imul eax, edx
            cdq
            idiv ebp
            movsx edx, word ptr [ebx + 0x28]
            imul edi, edx
            mov dword ptr [esp + 0x5c], eax
            xor eax, eax
            mov ax, word ptr [ebx + 0x30]
            imul eax, ecx
            add edi, eax
            mov eax, dword ptr [ebx + 8]
            add edi, eax
            cmp word ptr [ebx + 0x2a], 0
            je L005392be
            mov eax, dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x5c], 0
            test eax, eax
            mov dword ptr [esp + 0x60], eax
            je L00539281
    L00539263:
            mov edx, eax
            imul edx, eax
            imul edx, ecx
            mov eax, dword ptr [esp + 0x5c]
            add eax, edx
            mov dword ptr [esp + 0x5c], eax
            mov eax, dword ptr [esp + 0x60]
            sar eax, 1
            mov dword ptr [esp + 0x60], eax
            jne L00539263
    L00539281:
            mov eax, dword ptr [esp + 0x5c]
            mov ecx, dword ptr [esi + 4]
            cdq
            idiv ebp
            mov edx, dword ptr [esp + 0x5c]
            push ebp
            push 1
            push edx
            mov dword ptr [esp + 0x6c], ecx
            push eax
            push edi
            push esi
            mov dword ptr [esp + 0x28], eax
            call dword ptr [ecx + 0x30]
            push eax
            push 0x21
            mov eax, dword ptr [esp + 0x68]
            push esi
            call dword ptr [eax + 8]
            mov ecx, dword ptr [esi + 4]
            push ebp
            mov edx, dword ptr [esp + 0x60]
            mov eax, dword ptr [esp + 0x14]
            push 1
            push edx
            push eax
            jmp L005392f8
    L005392be:
            xor ecx, ecx
            mov eax, dword ptr [esi + 4]
            mov cx, word ptr [ebx + 0x36]
            push ebp
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x68]
            mov dword ptr [esp + 0x6c], eax
            push edx
            push edi
            push esi
            call dword ptr [eax + 0x30]
            push eax
            push 0x21
            mov eax, dword ptr [esp + 0x68]
            push esi
            call dword ptr [eax + 8]
            movsx eax, word ptr [ebx + 0x28]
            mov ecx, dword ptr [esi + 4]
            xor edx, edx
            mov dx, word ptr [ebx + 0x36]
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x64]
            push eax
            push edx
    L005392f8:
            push edi
            push esi
            call dword ptr [ecx + 0x28]
            push ebx
            call BrPixelmapDirectUnlock
            add esp, 4
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret 8
    }
}
