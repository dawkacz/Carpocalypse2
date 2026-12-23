/* Original assembly of EncodePixelmapRunLength. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00515960
C2_NAKED void* C2_HOOK_FASTCALL EncodePixelmapRunLength(br_pixelmap* pPixelmap) {
    __asm {
            sub esp, 0x340
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            xor ecx, ecx
            push edi
            movsx eax, word ptr [ebp + 0x28]
            mov cx, word ptr [ebp + 0x36]
            push 0xfd
            imul eax, ecx
            push eax
            call BrMemAllocate
            mov dx, word ptr [ebp + 0x36]
            mov esi, eax
            xor eax, eax
            add esp, 8
            mov edi, 2
            mov word ptr [esi], dx
            cmp word ptr [ebp + 0x36], ax
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x1c], edi
            mov dword ptr [esp + 0x28], eax
            jbe L00515ac2
            mov bl, byte ptr [esp + 0x13]
    L005159b1:
            movsx ecx, word ptr [ebp + 0x28]
            imul eax, ecx
            mov edx, dword ptr [ebp + 8]
            xor ecx, ecx
            add eax, edx
            mov dword ptr [esp + 0x14], 2
            mov dword ptr [esp + 0x2c], eax
            cmp byte ptr [eax], 0
            sete cl
            mov eax, ecx
            xor ecx, ecx
            xor edi, edi
            xor esi, esi
            mov si, word ptr [ebp + 0x34]
            mov dword ptr [esp + 0x20], ecx
            lea edx, [esp + 0x32]
    L005159e5:
            mov dword ptr [esp + 0x18], edx
    L005159e9:
            cmp ecx, 0x7e
            jg L00515a28
            cmp edi, esi
            je L00515a28
            mov edx, dword ptr [esp + 0x2c]
            mov bl, byte ptr [edi + edx]
            xor edx, edx
            test bl, bl
            sete dl
            cmp edx, eax
            mov byte ptr [esp + 0x13], bl
            jne L00515a28
            test eax, eax
            jne L00515a24
            mov edx, dword ptr [esp + 0x18]
            mov byte ptr [edx], bl
            mov ebx, dword ptr [esp + 0x14]
            inc ebx
            inc edx
            mov dword ptr [esp + 0x14], ebx
            mov bl, byte ptr [esp + 0x13]
            mov dword ptr [esp + 0x18], edx
    L00515a24:
            inc ecx
            inc edi
            jmp L005159e9
    L00515a28:
            test eax, eax
            je L00515a35
            mov eax, dword ptr [esp + 0x18]
            mov byte ptr [eax - 1], cl
            jmp L00515a49
    L00515a35:
            mov dl, cl
            lea eax, [esp + 0x30]
            not dl
            inc dl
            sub eax, ecx
            mov ecx, dword ptr [esp + 0x14]
            mov byte ptr [eax + ecx - 1], dl
    L00515a49:
            mov edx, dword ptr [esp + 0x20]
            xor eax, eax
            test bl, bl
            sete al
            xor ecx, ecx
            inc edx
            cmp edi, esi
            mov dword ptr [esp + 0x20], edx
            je L00515a72
            mov edx, dword ptr [esp + 0x14]
            inc edx
            mov dword ptr [esp + 0x14], edx
            mov edx, dword ptr [esp + 0x18]
            inc edx
            jmp L005159e5
    L00515a72:
            mov dl, byte ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x14]
            mov byte ptr [esp + 0x30], dl
            mov edx, dword ptr [esp + 0x24]
            lea esi, [esp + 0x30]
            lea edi, [edx + eax]
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, edx
            xor ecx, ecx
            mov cx, word ptr [ebp + 0x36]
            add eax, edi
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x28]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x28], eax
            jl L005159b1
            mov edi, dword ptr [esp + 0x1c]
            mov esi, dword ptr [esp + 0x24]
    L00515ac2:
            push 0xfd
            push edi
            call BrMemAllocate
            mov ecx, edi
            mov ebx, eax
            mov edx, ecx
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, edx
            add esp, 8
            and ecx, 3
            rep movsb
            push eax
            call BrMemFree
            add esp, 4
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x340
            ret
            nop
            nop
    }
}
