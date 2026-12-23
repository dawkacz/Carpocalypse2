/* Original assembly of FUN_004f4c70. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f4c70
int C2_NAKED C2_HOOK_FAKE_THISCALL FUN_004f4c70(void* pThis, void* pArg2, undefined4* pOut, int pFlag) {
    __asm {
            sub esp, 8
            push ebx
            mov dword ptr [esp + 4], edx
            push ebp
            push esi
            mov edx, ecx
            push edi
            mov edi, dword ptr [esp + 0x1c]
            mov ecx, 0x14
            mov esi, edx
            mov dword ptr [esp + 0x14], edx
            rep movsd
            mov eax, dword ptr [edx + 0x48]
            mov cx, word ptr [edx + 0x4c]
            test cx, cx
            mov eax, dword ptr [eax + 0x18]
            jge L004f4d54
            mov edi, dword ptr [eax + 8]
            mov esi, dword ptr [eax + 0xc]
            xor ebp, ebp
            xor ebx, ebx
            mov bp, word ptr [eax + 0x12]
            test ebp, ebp
            jle L004f4e09
    L004f4cb7:
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            jne L004f4cc9
            xor ecx, ecx
            mov cx, word ptr [edx + 0x4e]
            cmp ebx, ecx
            je L004f4d07
    L004f4cc9:
            xor eax, eax
            mov ax, word ptr [esi + 4]
            lea edx, [eax + eax*4]
            lea eax, [edi + edx*8]
            push eax
            xor eax, eax
            mov ax, word ptr [esi + 2]
            lea ecx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [esi]
            lea edx, [edi + ecx*8]
            lea eax, [eax + eax*4]
            push edx
            mov edx, dword ptr [esi + 0x24]
            lea ecx, [edi + eax*8]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            lea edx, [esi + 0x18]
            call FUN_004f0d50
            test eax, eax
            jne L004f4d1b
            mov edx, dword ptr [esp + 0x14]
    L004f4d07:
            inc ebx
            add esi, 0x28
            cmp ebx, ebp
            jl L004f4cb7
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 8
    L004f4d1b:
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [esi + 0x18]
            mov word ptr [eax + 0x4e], bx
            mov edi, dword ptr [ecx]
            lea edx, [eax + 0x34]
            mov dword ptr [eax + 0x34], edi
            mov edi, dword ptr [ecx + 4]
            mov dword ptr [edx + 4], edi
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [edx + 8], ecx
            mov edx, dword ptr [esi + 0x24]
            mov dword ptr [eax + 0x44], edx
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [eax], ecx
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 8
    L004f4d54:
            mov esi, dword ptr [eax + 0x4c]
            xor ebx, ebx
            movsx eax, cx
            mov ecx, dword ptr [esi + 0x18]
            xor edi, edi
            lea eax, [eax + eax*8]
            mov bx, word ptr [ecx + eax*4 + 0x1c]
            mov ebp, dword ptr [ecx + eax*4 + 0x10]
            mov esi, dword ptr [ecx + eax*4 + 4]
            lea eax, [ecx + eax*4]
            test ebx, ebx
            jle L004f4e09
    L004f4d7c:
            xor eax, eax
            mov ax, word ptr [edx + 0x4e]
            cmp edi, eax
            je L004f4dc1
            xor ecx, ecx
            xor edx, edx
            mov cx, word ptr [esi + 4]
            mov dx, word ptr [esi + 2]
            xor eax, eax
            mov ax, word ptr [esi]
            shl ecx, 5
            shl edx, 5
            add ecx, ebp
            add edx, ebp
            shl eax, 5
            push ecx
            mov ecx, dword ptr [esi + 0x18]
            add eax, ebp
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x20]
            lea edx, [esi + 0xc]
            call FUN_004f0d50
            test eax, eax
            jne L004f4dd5
            mov edx, dword ptr [esp + 0x14]
    L004f4dc1:
            inc edi
            add esi, 0x1c
            cmp edi, ebx
            jl L004f4d7c
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 8
    L004f4dd5:
            mov eax, dword ptr [esp + 0x1c]
            lea edx, [esi + 0xc]
            mov word ptr [eax + 0x4e], di
            mov edi, dword ptr [edx]
            lea ecx, [eax + 0x34]
            mov dword ptr [eax + 0x34], edi
            mov edi, dword ptr [edx + 4]
            mov dword ptr [ecx + 4], edi
            mov edx, dword ptr [edx + 8]
            mov dword ptr [ecx + 8], edx
            mov ecx, dword ptr [esi + 0x18]
            mov dword ptr [eax + 0x44], ecx
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 8
    L004f4e09:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 8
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
            nop
    }
}
