/* Original assembly of FUN_0042f170. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042f170
C2_NAKED tCrush_info* C2_HOOK_FASTCALL FUN_0042f170(tCrush_info_buffer* pInfo_buffer, br_actor* pActor, tCar_spec* pCar) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov esi, edx
            xor eax, eax
            mov dword ptr [esp + 0x1c], esi
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esp + 0x10], edi
            test ecx, ecx
            jle L0042f1a1
            mov edx, dword ptr [edi]
            add edx, 0xc
    L0042f191:
            cmp dword ptr [edx], 0
            je L0042f1a1
            inc eax
            add edx, 0x104
            cmp eax, ecx
            jl L0042f191
    L0042f1a1:
            cmp eax, ecx
            jne L0042f32c
            mov eax, dword ptr [gCrush_deferred]
            test eax, eax
            je L0042f1be
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0042f1be:
            mov ebp, dword ptr [edi + 8]
            xor esi, esi
            test ecx, ecx
            mov edx, ebp
            jle L0042f1e8
            mov edi, dword ptr [edi]
    L0042f1cb:
            mov eax, edx
            shl eax, 6
            add eax, edx
            cmp dword ptr [edi + eax*4 + 0xc], 1
            jne L0042f1e4
            lea eax, [edx + 1]
            cdq
            idiv ecx
            inc esi
            cmp esi, ecx
            jl L0042f1cb
    L0042f1e4:
            mov edi, dword ptr [esp + 0x10]
    L0042f1e8:
            cmp esi, ecx
            jne L0042f1f8
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0042f1f8:
            mov eax, edx
            shl eax, 6
            add eax, edx
            mov edx, dword ptr [edi]
            lea ebx, [edx + eax*4]
            lea eax, [ebp + 1]
            cdq
            idiv ecx
            xor ebp, ebp
            xor ecx, ecx
            mov dword ptr [edi + 8], edx
            mov eax, dword ptr [ebx + 0x10]
            mov dword ptr [eax + 0x5c], ebp
            mov edx, dword ptr [ebx + 0x10]
            mov cx, word ptr [ebx + 0x80]
            call PHILSendDetachBit
            mov edx, dword ptr [ebx + 0x10]
            xor ecx, ecx
            call FUN_004c86b0
            mov ecx, dword ptr [ebx + 0x10]
            push ecx
            call BrActorRemove
            mov edx, dword ptr [ebx + 8]
            add esp, 4
            mov esi, dword ptr [edx + 0x224]
            cmp esi, ebp
            je L0042f2d5
            jmp L0042f251
    L0042f24f:
            xor ebp, ebp
    L0042f251:
            mov eax, dword ptr [esi + 0x220]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x5c]
            mov dword ptr [eax + 0x5c], ebp
            mov edi, dword ptr [esi]
            mov dword ptr [esp + 0x14], ecx
            mov edx, dword ptr [edi + 0x60]
            mov eax, dword ptr [edx + 8]
            mov ecx, dword ptr [eax + 0x34]
            mov ebp, dword ptr [ecx + 0x2c]
            mov edx, dword ptr [ebp + 0x18d4]
            cmp dword ptr [edx + 0x494], 8
            je L0042f2b5
            mov edx, edi
            xor ecx, ecx
            call FUN_004c86b0
            push edi
            call BrActorRemove
            mov eax, dword ptr [ebp + 0x18d4]
            add esp, 4
            mov ecx, dword ptr [eax + 0x494]
            mov dword ptr [eax + ecx*4 + 0x498], edi
            mov ebp, dword ptr [ebp + 0x18d4]
            inc dword ptr [ebp + 0x494]
    L0042f2b5:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, esi
            mov dword ptr [edx + 0xc], 0
            call PHILRemoveFromParentChain
            mov esi, dword ptr [esp + 0x18]
            test esi, esi
            jne L0042f24f
            mov edi, dword ptr [esp + 0x10]
            xor ebp, ebp
    L0042f2d5:
            mov edx, dword ptr [gNum_active_non_cars]
            xor eax, eax
            cmp edx, ebp
            jle L0042f2f2
            mov ecx, offset gActive_non_car_list
    L0042f2e6:
            cmp dword ptr [ecx], ebx
            je L0042f2f2
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0042f2e6
    L0042f2f2:
            cmp eax, edx
            je L0042f315
            dec edx
            cmp eax, edx
            mov dword ptr [gNum_active_non_cars], edx
            jge L0042f315
            lea ecx, [eax*4 + gActive_non_car_list]
            sub edx, eax
    L0042f30a:
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ecx], eax
            add ecx, 4
            dec edx
            jne L0042f30a
    L0042f315:
            mov ecx, dword ptr [ebx + 0x10]
            mov dword ptr [ebx + 0xc], ebp
            mov dword ptr [ecx + 0x5c], ebp
            mov ecx, dword ptr [ebx + 8]
            call PHILRemoveObject
            mov esi, dword ptr [esp + 0x1c]
            jmp L0042f338
    L0042f32c:
            mov edx, eax
            shl edx, 6
            add edx, eax
            mov eax, dword ptr [edi]
            lea ebx, [eax + edx*4]
    L0042f338:
            mov dword ptr [esi + 0x5c], ebx
            mov ecx, dword ptr [edi + 0xc]
            mov edx, dword ptr [ebx + 8]
            mov dword ptr [ebx + 0xc], ecx
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [edx], esi
            xor edx, edx
            mov dword ptr [ebx + 0x10], esi
            mov dword ptr [ebx + 4], edx
            mov dword ptr [ebx + 0xc4], 0xbf800000
            mov eax, dword ptr [gNet_mode]
            cmp eax, edx
            je L0042f36e
            mov ax, word ptr [ecx + 0x80]
            jmp L0042f38e
    L0042f36e:
            cmp word ptr [gNext_crush_actor_id], 0x4e20
            jne L0042f382
            mov word ptr [gNext_crush_actor_id], 0x2710
    L0042f382:
            mov eax, dword ptr [gNext_crush_actor_id]
            inc word ptr [gNext_crush_actor_id]
    L0042f38e:
            mov word ptr [ebx + 0x80], ax
            mov dword ptr [ebx + 0xc8], ecx
            mov ecx, dword ptr [ebx + 8]
            pop edi
            pop esi
            pop ebp
            mov dword ptr [ecx + 0x23c], ebx
            mov eax, dword ptr [ebx + 8]
            mov byte ptr [eax + 0x238], 1
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [ecx + 0x1a0], 0xffff
            mov eax, dword ptr [ebx + 8]
            mov dword ptr [eax + 0x1a4], edx
            mov eax, ebx
            pop ebx
            add esp, 0x10
            ret 4
    }
}
