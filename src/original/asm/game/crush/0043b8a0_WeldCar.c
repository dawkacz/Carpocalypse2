/* Original assembly of WeldCar. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043b8a0
void C2_NAKED C2_HOOK_FASTCALL WeldCar(tCar_spec* pCar_spec) {
    __asm {
            sub esp, 0x108
            push esi
            mov esi, ecx
            push edi
            mov edi, dword ptr [esi + 0x18d4]
            mov al, byte ptr [edi + 0x4b8]
            test al, al
            je L0043bc92
            push ebp
            push ebx
            call CloseDownPowerUpsForCar
            mov eax, dword ptr [edi + 0x4cc]
            mov ebx, dword ptr [eax + 0x5c]
            test ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            je L0043b9a2
            mov eax, dword ptr [ebx + 8]
            add eax, 0x20
            mov ecx, dword ptr [eax]
            cmp dword ptr [ecx], 2
            jne L0043b8f9
    L0043b8e7:
            mov ecx, dword ptr [ecx + 0x34]
            mov dword ptr [eax], ecx
            mov eax, dword ptr [ebx + 8]
            add eax, 0x20
            mov ecx, dword ptr [eax]
            cmp dword ptr [ecx], 2
            je L0043b8e7
    L0043b8f9:
            mov edx, dword ptr [ebx + 8]
            mov ebp, dword ptr [edx + 0x224]
            test ebp, ebp
            je L0043b93b
    L0043b906:
            mov edx, dword ptr [ebp]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x5c]
            mov cx, word ptr [eax + 0x80]
            call PHILSendDetachBit
            mov ebx, dword ptr [ebp + 0x220]
            mov ecx, ebp
            call PHILRemoveFromParentChain
            mov ecx, dword ptr [esi + 8]
            mov edx, ebp
            call PhysicsAddObject
            test ebx, ebx
            mov ebp, ebx
            jne L0043b906
            mov ebx, dword ptr [esp + 0x10]
    L0043b93b:
            mov edx, dword ptr [edi + 0x4cc]
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x80]
            call PHILSendDetachBit
            mov edx, dword ptr [gNum_active_non_cars]
            xor ebp, ebp
            xor eax, eax
            cmp edx, ebp
            jle L0043b96e
            mov ecx, offset gActive_non_car_list
    L0043b962:
            cmp dword ptr [ecx], ebx
            je L0043b96e
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0043b962
    L0043b96e:
            cmp eax, edx
            je L0043b991
            dec edx
            cmp eax, edx
            mov dword ptr [gNum_active_non_cars], edx
            jge L0043b991
            lea ecx, [eax*4 + gActive_non_car_list]
            sub edx, eax
    L0043b986:
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [ecx], eax
            add ecx, 4
            dec edx
            jne L0043b986
    L0043b991:
            mov ecx, dword ptr [ebx + 0x10]
            mov dword ptr [ebx + 0xc], ebp
            mov dword ptr [ecx + 0x5c], ebp
            mov ecx, dword ptr [ebx + 8]
            call PHILRemoveObject
    L0043b9a2:
            mov edx, dword ptr [edi + 0x4d0]
            mov ebp, dword ptr [edx + 8]
            test ebp, ebp
            je L0043b9eb
    L0043b9af:
            mov edx, ebp
            xor ecx, ecx
            call FUN_004c86b0
            push ebp
            call BrActorRemove
            mov ecx, dword ptr [esi + 0xe0c]
            add esp, 4
            mov edx, ebp
            call FUN_004c86b0
            mov eax, dword ptr [esi + 0xe0c]
            push ebp
            push eax
            call BrActorAdd
            mov ecx, dword ptr [edi + 0x4d0]
            add esp, 8
            mov ebp, dword ptr [ecx + 8]
            test ebp, ebp
            jne L0043b9af
    L0043b9eb:
            mov eax, dword ptr [edi + 0x494]
            xor ebx, ebx
            test eax, eax
            jle L0043ba2c
            lea ebp, [edi + 0x498]
    L0043b9fd:
            mov edx, dword ptr [ebp]
            mov ecx, dword ptr [esi + 0xe0c]
            call FUN_004c86b0
            mov edx, dword ptr [ebp]
            mov eax, dword ptr [esi + 0xe0c]
            push edx
            push eax
            call BrActorAdd
            mov eax, dword ptr [edi + 0x494]
            add esp, 8
            inc ebx
            add ebp, 4
            cmp ebx, eax
            jl L0043b9fd
    L0043ba2c:
            xor ebx, ebx
            mov dword ptr [edi + 0x494], ebx
            mov ecx, dword ptr [esi + 0xe0c]
            mov eax, dword ptr [esi + 0xe14]
            mov ebp, dword ptr [ecx + 0x60]
            cmp eax, ebx
            mov dword ptr [esp + 0x14], ebp
            jle L0043ba94
            lea edx, [edi + 0x4c4]
            mov dword ptr [esp + 0x10], edx
    L0043ba55:
            mov eax, dword ptr [ebp]
            test eax, eax
            je L0043ba77
            push eax
            call BrModelRemove
            add esp, 4
            push eax
            call BrModelFree
            mov eax, dword ptr [esp + 0x14]
            add esp, 4
            mov ecx, dword ptr [eax]
            mov dword ptr [ebp], ecx
    L0043ba77:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esi + 0xe14]
            inc ebx
            add edx, 4
            add ebp, 4
            cmp ebx, eax
            mov dword ptr [esp + 0x10], edx
            jl L0043ba55
            mov ebp, dword ptr [esp + 0x14]
    L0043ba94:
            mov edx, dword ptr [esi + 0xe0c]
            mov eax, dword ptr [ebp]
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [edi + 0x4d0]
            mov edx, dword ptr [ecx + 0x18]
            push edx
            call BrModelRemove
            add esp, 4
            push eax
            call BrModelFree
            mov edx, dword ptr [edi + 0x4cc]
            add esp, 4
            xor ecx, ecx
            call FUN_004c86b0
            mov eax, dword ptr [edi + 0x4cc]
            push eax
            call BrActorRemove
            mov ecx, dword ptr [esi + 0xe0c]
            add esp, 4
            mov edx, offset MakeCarModelsMaterialsSingleSided
            push esi
            call DRActorEnumRecurse
            mov eax, dword ptr [edi]
            xor ebp, ebp
            xor edx, edx
            xor ebx, ebx
            cmp eax, ebp
            jle L0043bb23
            xor ecx, ecx
    L0043baf6:
            mov eax, dword ptr [edi + 4]
            add eax, ecx
            cmp dword ptr [eax + 8], ebp
            jne L0043bb19
            cmp edx, ebp
            je L0043bb0b
            mov eax, dword ptr [eax]
            mov dword ptr [edx + 0x34], eax
            jmp L0043bb13
    L0043bb0b:
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [eax]
            mov dword ptr [edx + 0x20], eax
    L0043bb13:
            mov edx, dword ptr [edi + 4]
            mov edx, dword ptr [edx + ecx]
    L0043bb19:
            mov eax, dword ptr [edi]
            inc ebx
            add ecx, 0x1c
            cmp ebx, eax
            jl L0043baf6
    L0043bb23:
            cmp edx, ebp
            je L0043bb2a
            mov dword ptr [edx + 0x34], ebp
    L0043bb2a:
            mov ecx, dword ptr [esi + 8]
            call UpdateCollisionObject
            mov ecx, esi
            call GetCarOverallBoundsMinY
            mov eax, dword ptr [esi + 8]
            push ebp
            push ebp
            fstp dword ptr [eax + 0x40]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esi + 0x12e8], ebp
            mov ecx, dword ptr [edi + 0x4d4]
            push 0x3f800000
            mov dword ptr [eax], ecx
            mov edx, dword ptr [edi + 0x4d8]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [edi + 0x4dc]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [edi + 0x4e0]
            mov dword ptr [eax + 0xc], edx
            mov ecx, dword ptr [edi + 0x4e4]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [edi + 0x4e8]
            mov dword ptr [eax + 0x14], edx
            mov ecx, dword ptr [edi + 0x4ec]
            mov dword ptr [eax + 0x18], ecx
            mov edx, dword ptr [edi + 0x4f0]
            mov dword ptr [eax + 0x1c], edx
            mov ecx, dword ptr [edi + 0x524]
            mov dword ptr [eax + 0x54], ecx
            mov edx, dword ptr [edi + 0x528]
            mov dword ptr [eax + 0x58], edx
            mov ecx, dword ptr [edi + 0x52c]
            mov dword ptr [eax + 0x5c], ecx
            mov edx, dword ptr [gFace_num__car]
            mov eax, dword ptr [esi + 8]
            add edx, -2
            push 0x3f800000
            push 0x3f800000
            mov ecx, esi
            mov word ptr [eax + 0x178], dx
            call SetCarSuspGiveAndHeight
            mov ecx, dword ptr [esi + 0x18d4]
            mov dword ptr [ecx + 0x28], 1
            mov byte ptr [esi + 0x18c8], 0
            mov byte ptr [edi + 0x4b8], 0
            mov eax, dword ptr [gProgram_state+0x28]
            cmp eax, ebp
            je L0043bc33
            push 0x10000
            mov edx, 0x12000
            mov ecx, 0xe000
            call IRandomBetween
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [gXXX_outlet]
            push eax
            push 0xff
            mov eax, dword ptr [edx]
            push 1
            add eax, 0x50
            push offset gZero_v__car
            push eax
            mov edx, 0x1484
            call DRS3StartSound3D
    L0043bc33:
            cmp esi, ebp
            je L0043bc7b
            cmp dword ptr [esi + 0xc], 8
            jne L0043bc7b
            mov ecx, 0x7d0
            call SpendCredits
            lea ecx, [esp + 0x18]
            push 0x7d0
            push offset gMatchString_0058fd74
            push offset gMatchString_0058fd6c
            push ecx
            call sprintf
            add esp, 0x10
            lea edx, [esp + 0x18]
            mov ecx, 4
            push edx
            push -4
            push 0x5dc
            xor edx, edx
            call NewTextHeadupSlot
    L0043bc7b:
            xor ecx, ecx
            push ebp
            mov cx, word ptr [esi + 0x80]
            lea edx, [edi + 0x548]
            call FUN_004c86f0
            pop ebx
            pop ebp
    L0043bc92:
            pop edi
            pop esi
            add esp, 0x108
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
