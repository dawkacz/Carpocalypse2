/* Original assembly of FUN_004222c0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004222c0
int C2_NAKED C2_HOOK_FASTCALL FUN_004222c0(int* pOut_point_count, int* pVertex_indices, br_model* pModel, int pMin_point_count, int pMax_point_count) {
    __asm {
            sub esp, 8
            push ebx
            mov ebx, dword ptr [esp + 0x10]
            push ebp
            push esi
            push edi
            xor edi, edi
            cmp ebx, edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], ecx
            jne L004222e8
            mov eax, 5
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L004222e8:
            mov ebp, dword ptr [esp + 0x24]
            cmp ebp, 3
            jge L00422300
            mov eax, 6
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L00422300:
            xor eax, eax
            mov ax, word ptr [ebx + 0x10]
            cmp ebp, eax
            jle L0042230c
            mov ebp, eax
    L0042230c:
            mov eax, dword ptr [esp + 0x20]
            cmp eax, 3
            jge L0042231f
            mov dword ptr [esp + 0x20], 3
            jmp L00422327
    L0042231f:
            cmp eax, ebp
            jle L00422327
            mov dword ptr [esp + 0x20], ebp
    L00422327:
            lea eax, [ebp - 2]
            lea ecx, [ebp + 2]
            push 0x80
            lea esi, [eax + eax*2]
            lea ecx, [ecx + ecx*2]
            shl eax, 4
            mov edx, esi
            add edx, eax
            lea eax, [edx + ecx*2]
            shl eax, 1
            push eax
            call BrMemAllocate
            add esp, 8
            cmp eax, edi
            je L00422371
            lea ecx, [eax + 0x18]
            lea edx, [ebp + ebp*2]
            mov dword ptr [eax + 0xc], ecx
            mov dword ptr [eax], edi
            lea ecx, [ecx + edx*4]
            mov dword ptr [eax + 4], edi
            mov dword ptr [eax + 0x10], ecx
            mov dword ptr [eax + 8], edi
            lea ecx, [ecx + esi*2]
            mov edi, eax
            mov dword ptr [eax + 0x14], ecx
    L00422371:
            test edi, edi
            jne L00422384
            mov eax, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L00422384:
            mov edx, dword ptr [esp + 0x10]
            push ebp
            push ebx
            mov ecx, edi
            mov dword ptr [edx], ebp
            mov edx, dword ptr [esp + 0x1c]
            mov esi, ebp
            call FUN_00422400
            mov ecx, dword ptr [edi]
            mov ebx, eax
            test ecx, ecx
            je L004223f4
    L004223a1:
            test ebx, ebx
            je L004223aa
            cmp ebx, 2
            jne L004223f4
    L004223aa:
            mov eax, esi
            imul eax, dword ptr [esp + 0x20]
            cdq
            idiv ecx
            mov esi, eax
            mov eax, dword ptr [esp + 0x20]
            cmp ecx, eax
            je L004223eb
            cmp esi, ebp
            jge L004223eb
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            push esi
            push ecx
            mov ecx, edi
            mov dword ptr [eax], esi
            call FUN_00422400
            mov ecx, dword ptr [edi]
            mov ebx, eax
            test ecx, ecx
            jne L004223a1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    L004223eb:
            push edi
            call BrMemFree
            add esp, 4
    L004223f4:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
    }
}
