/* Original assembly of BrAssociativeArraySetEntry. assocarr.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00531540
br_error C2_NAKED C2_HOOK_STDCALL BrAssociativeArraySetEntry(br_associative_array* pArray, br_token t, br_value v) {
    __asm {
            push ebx
            push ebp
            mov ebx, dword ptr [esp + 0x10]
            push esi
            mov esi, dword ptr [esp + 0x10]
            xor ebp, ebp
            xor eax, eax
            push edi
            mov cx, word ptr [esi + 4]
            cmp cx, bp
            jbe L00531572
            mov edx, dword ptr [esi]
    L0053155b:
            mov edi, eax
            and edi, 0xffff
            cmp dword ptr [edx + edi*8], ebx
            je L00531700
            inc eax
            cmp ax, cx
            jb L0053155b
    L00531572:
            mov ax, word ptr [esi + 6]
            cmp cx, ax
            jae L00531616
            mov eax, dword ptr [esi]
            and ecx, 0xffff
            mov dword ptr [eax + ecx*8], ebx
            mov edx, dword ptr [esi]
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            mov dword ptr [edx + ecx*8 + 4], ebp
            mov cx, word ptr [esi + 4]
            mov eax, ecx
            and eax, 0xffff
            inc ecx
            mov word ptr [esi + 4], cx
            lea edi, [eax*8]
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + edi]
            push ecx
            call BrTokenType
            add esp, 4
            cmp eax, 0x1f
            je L005315d3
            mov edx, dword ptr [esi]
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [edx + edi + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L005315d3:
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [ecx + edi + 4]
            cmp eax, ebp
            je L005315e6
            push eax
            call BrResFree
            add esp, 4
    L005315e6:
            mov eax, dword ptr [esp + 0x1c]
            cmp eax, ebp
            je L00531607
            push eax
            push esi
            call BrResStrDup
            mov edx, dword ptr [esi]
            add esp, 8
            mov dword ptr [edx + edi + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L00531607:
            mov eax, dword ptr [esi]
            mov dword ptr [eax + edi + 4], ebp
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L00531616:
            and eax, 0xffff
            push 0x80
            lea ecx, [eax*8 + 0x50]
            push ecx
            push esi
            call BrResAllocate
            xor edx, edx
            add esp, 0xc
            mov dx, word ptr [esi + 6]
            mov edi, eax
            mov eax, dword ptr [esi]
            shl edx, 3
            push edx
            push eax
            push edi
            call BrMemCpy
            mov ecx, dword ptr [esi]
            add esp, 0xc
            push ecx
            call BrMemFree
            add esp, 4
            cmp edi, ebp
            mov dword ptr [esi], edi
            jne L00531666
            mov eax, 0x1002
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L00531666:
            add word ptr [esi + 6], 0xa
            xor edx, edx
            mov dx, word ptr [esi + 4]
            xor eax, eax
            mov dword ptr [edi + edx*8], ebx
            mov ax, word ptr [esi + 4]
            mov ecx, dword ptr [esi]
            mov dword ptr [ecx + eax*8 + 4], ebp
            mov cx, word ptr [esi + 4]
            mov edx, dword ptr [esi]
            mov eax, ecx
            and eax, 0xffff
            inc ecx
            mov word ptr [esi + 4], cx
            lea edi, [eax*8]
            mov eax, dword ptr [edx + eax*8]
            push eax
            call BrTokenType
            add esp, 4
            cmp eax, 0x1f
            je L005316bd
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esp + 0x1c]
            xor eax, eax
            mov dword ptr [ecx + edi + 4], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L005316bd:
            mov eax, dword ptr [esi]
            mov eax, dword ptr [eax + edi + 4]
            cmp eax, ebp
            je L005316d0
            push eax
            call BrResFree
            add esp, 4
    L005316d0:
            mov eax, dword ptr [esp + 0x1c]
            cmp eax, ebp
            je L005316f1
    L005316d8:
            push eax
            push esi
            call BrResStrDup
            mov ecx, dword ptr [esi]
            add esp, 8
            mov dword ptr [ecx + edi + 4], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L005316f1:
            mov edx, dword ptr [esi]
            xor eax, eax
            mov dword ptr [edx + edi + 4], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L00531700:
            and eax, 0xffff
            lea edi, [eax*8]
            mov eax, dword ptr [edi + edx]
            push eax
            call BrTokenType
            add esp, 4
            cmp eax, 0x1f
            je L00531730
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esp + 0x1c]
            xor eax, eax
            mov dword ptr [ecx + edi + 4], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0xc
    L00531730:
            mov eax, dword ptr [esi]
            mov eax, dword ptr [eax + edi + 4]
            cmp eax, ebp
            je L00531743
            push eax
            call BrResFree
            add esp, 4
    L00531743:
            mov eax, dword ptr [esp + 0x1c]
            cmp eax, ebp
            je L005316f1
            jmp L005316d8
    }
}
