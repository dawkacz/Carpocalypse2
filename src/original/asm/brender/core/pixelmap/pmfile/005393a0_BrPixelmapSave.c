/* Original assembly of BrPixelmapSave. pmfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005393a0
br_uint_32 C2_NAKED C2_HOOK_CDECL BrPixelmapSave(const char* filename, br_pixelmap* ptr) {
    __asm {
            mov eax, dword ptr [esp + 4]
            sub esp, 0x54
            push ebx
            push 0xb
            push 1
            push eax
            call DfOpen
            mov ebx, eax
            test ebx, ebx
            jne L005393bd
            pop ebx
            add esp, 0x54
            ret
    L005393bd:
            push edi
            push esi
            push ebp
            push 2
            push ebx
            call FopWrite_FILE_INFO
            lea ecx, [esp + 0x6c]
            mov dword ptr [esp + 0x18], 1
            mov dword ptr [esp + 0x14], ecx
    L005393d8:
            mov edx, dword ptr [esp + 0x14]
            push 1
            mov ebp, dword ptr [edx]
            push ebp
            call BrPixelmapDirectLock
            mov ecx, 0x11
            mov esi, ebp
            lea edi, [esp + 0x28]
            add esp, 8
            rep movsd
            mov eax, dword ptr [esp + 0x4c]
            mov esi, dword ptr [ebx + 4]
            and eax, 0xff
            lea edx, [esp + 0x20]
            push edx
            push offset br_pixelmap_F
            mov cx, word ptr [eax*8 + pmTypeInfo]
            push ebx
            shr cx, 3
            imul ecx, dword ptr [esp + 0x60]
            mov word ptr [esp + 0x54], cx
            call dword ptr [esi + 0x24]
            push eax
            push 0x3d
            push ebx
            call dword ptr [esi + 8]
            mov eax, dword ptr [ebx + 4]
            lea ecx, [esp + 0x20]
            push ecx
            push offset br_pixelmap_F
            push ebx
            call dword ptr [eax + 0x1c]
            mov eax, dword ptr [ebp + 0x10]
            test eax, eax
            je L00539457
            push ebx
            push eax
            call WritePixelmap
            mov edx, dword ptr [ebx + 4]
            push 0
            push 0x22
            push ebx
            call dword ptr [edx + 8]
    L00539457:
            xor eax, eax
            xor ecx, ecx
            mov al, byte ptr [ebp + 0x2c]
            xor edi, edi
            shl eax, 3
            xor edx, edx
            xor esi, esi
            mov cx, word ptr [eax + pmTypeInfo]
            mov di, word ptr [eax + pmTypeInfo+0x2]
            mov dx, word ptr [ebp + 0x34]
            mov si, word ptr [ebp + 0x32]
            shr ecx, 3
            mov eax, ecx
            mov dword ptr [esp + 0x10], edx
            imul eax, edx
            cdq
            idiv edi
            movsx edx, word ptr [ebp + 0x28]
            imul esi, edx
            mov dword ptr [esp + 0x68], eax
            xor eax, eax
            mov ax, word ptr [ebp + 0x30]
            imul eax, ecx
            add esi, eax
            mov eax, dword ptr [ebp + 8]
            add esi, eax
            cmp word ptr [ebp + 0x2a], 0
            je L0053951d
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x68], 0
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L005394e0
    L005394c2:
            mov edx, eax
            imul edx, eax
            imul edx, ecx
            mov eax, dword ptr [esp + 0x68]
            add eax, edx
            mov dword ptr [esp + 0x68], eax
            mov eax, dword ptr [esp + 0x10]
            sar eax, 1
            mov dword ptr [esp + 0x10], eax
            jne L005394c2
    L005394e0:
            mov eax, dword ptr [esp + 0x68]
            mov ecx, dword ptr [ebx + 4]
            cdq
            idiv edi
            mov edx, dword ptr [esp + 0x68]
            push edi
            push 1
            push edx
            mov dword ptr [esp + 0x1c], ecx
            push eax
            push esi
            push ebx
            mov dword ptr [esp + 0x34], eax
            call dword ptr [ecx + 0x30]
            push eax
            mov eax, dword ptr [esp + 0x14]
            push 0x21
            push ebx
            call dword ptr [eax + 8]
            mov edx, dword ptr [esp + 0x68]
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [ebx + 4]
            push edi
            push 1
            push edx
            push eax
            jmp L00539557
    L0053951d:
            xor ecx, ecx
            mov eax, dword ptr [ebx + 4]
            mov cx, word ptr [ebp + 0x36]
            push edi
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x74]
            mov dword ptr [esp + 0x1c], eax
            push edx
            push esi
            push ebx
            call dword ptr [eax + 0x30]
            push eax
            mov eax, dword ptr [esp + 0x14]
            push 0x21
            push ebx
            call dword ptr [eax + 8]
            movsx eax, word ptr [ebp + 0x28]
            mov ecx, dword ptr [ebx + 4]
            xor edx, edx
            mov dx, word ptr [ebp + 0x36]
            push edi
            push edx
            mov edx, dword ptr [esp + 0x70]
            push eax
            push edx
    L00539557:
            push esi
            push ebx
            call dword ptr [ecx + 0x28]
            push ebp
            call BrPixelmapDirectUnlock
            add esp, 4
            push ebx
            call FopWrite_END
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x18], eax
            jne L005393d8
            push ebx
            call DfClose
            pop ebp
            pop esi
            pop edi
            mov eax, 1
            pop ebx
            add esp, 0x54
            ret
    }
}
