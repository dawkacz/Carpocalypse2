/* Original assembly of FUN_004ee290. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ee290
C2_NAKED tSmashable_level* C2_HOOK_FAKE_THISCALL FUN_004ee290(tCar_spec* pCar, tPhysics_object* pCollision_info, br_vector3* pPosition, br_vector3* pOptional_position, br_actor* pActor, tSmashable_item_spec* pArg6, tCar_crush_smashable_part* pSmashable, float pArg8, undefined4 pArg9, undefined4 pArg10) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x24]
            push esi
            mov dword ptr [esp + 0x10], ecx
            push edi
            mov eax, dword ptr [ebp + 0x48]
            mov esi, dword ptr [ebp + 0x4c]
            xor ecx, ecx
            mov dword ptr [esp + 0x10], edx
            lea ebx, [eax - 1]
            cmp esi, ebx
            jge L004ee4ee
            mov edx, dword ptr [gCount_queued_smashes]
            cmp edx, 0x14
            jge L004ee4ee
            mov edi, dword ptr [esp + 0x24]
            cmp dword ptr [edi + 0x18], ecx
            je L004ee4ee
            lea edi, [eax + eax*4]
            lea edi, [eax + edi*2]
            shl edi, 4
            add edi, eax
            mov eax, dword ptr [ebp + 0x50]
            cmp ebx, esi
            lea edi, [eax + edi*4 - 0x2c4]
            jle L004ee4ee
            add edi, 0x10
    L004ee2f2:
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [edi]
            fnstsw ax
            test ah, 1
            je L004ee316
            dec ebx
            sub edi, 0x2c4
            cmp ebx, esi
            jg L004ee2f2
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x20
    L004ee316:
            xor esi, esi
            mov eax, offset gQueued_smashes
            test edx, edx
            jle L004ee34f
    L004ee321:
            cmp dword ptr [eax + 0x10], ebp
            je L004ee332
            inc esi
            add eax, 0x88
            cmp esi, edx
            jl L004ee321
            jmp L004ee34f
    L004ee332:
            cmp ebx, dword ptr [eax + 0x38]
            jle L004ee4ee
            lea ecx, [ebx + ebx*4]
            mov dword ptr [eax + 0x38], ebx
            lea eax, [ebx + ecx*2]
            mov ecx, dword ptr [ebp + 0x50]
            shl eax, 4
            add eax, ebx
            lea ecx, [ecx + eax*4]
    L004ee34f:
            test ecx, ecx
            jne L004ee4e2
            mov ecx, dword ptr [esp + 0x14]
            mov eax, edx
            shl eax, 4
            add eax, edx
            mov esi, dword ptr [esp + 0x1c]
            shl eax, 3
            mov dword ptr [eax + gQueued_smashes], ecx
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [eax + gQueued_smashes+0x4], ecx
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [eax + gQueued_smashes+0x8], ecx
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [eax + gQueued_smashes+0x10], ebp
            mov dword ptr [eax + gQueued_smashes+0x48], ecx
            mov dword ptr [eax + gQueued_smashes+0x38], ebx
            mov edi, dword ptr [esi]
            lea ecx, [eax + gQueued_smashes+0x2c]
            mov dword ptr [eax + gQueued_smashes+0x2c], edi
            mov edi, dword ptr [esi + 4]
            mov dword ptr [ecx + 4], edi
            mov esi, dword ptr [esi + 8]
            mov dword ptr [ecx + 8], esi
            mov ecx, dword ptr [esp + 0x38]
            mov dword ptr [eax + gQueued_smashes+0x3c], ecx
            mov ecx, dword ptr [gINT_006a3334]
            xor esi, esi
            cmp ecx, esi
            je L004ee40d
            lea edi, [eax + gQueued_smashes+0x4c]
            mov ecx, 0xc
            mov esi, offset gMatrix34_006b78a0
            mov dword ptr [eax + gQueued_smashes+0x40], 1
            rep movsd
            mov esi, dword ptr [gVector3_006a4688]
            lea ecx, [eax + gQueued_smashes+0x7c]
            mov dword ptr [eax + gQueued_smashes+0x7c], esi
            mov esi, dword ptr [gVector3_006a4688+0x4]
            mov dword ptr [ecx + 4], esi
            mov esi, dword ptr [gVector3_006a4688+0x8]
            mov dword ptr [ecx + 8], esi
            xor esi, esi
            jmp L004ee413
    L004ee40d:
            mov dword ptr [eax + gQueued_smashes+0x40], esi
    L004ee413:
            mov ecx, dword ptr [esp + 0x20]
            cmp ecx, esi
            je L004ee439
            mov edi, dword ptr [ecx]
            lea esi, [eax + gQueued_smashes+0x20]
            mov dword ptr [eax + gQueued_smashes+0x20], edi
            mov edi, dword ptr [ecx + 4]
            mov dword ptr [esi + 4], edi
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [esi + 8], ecx
            xor esi, esi
            jmp L004ee45d
    L004ee439:
            mov edi, dword ptr [gZero_vector__smash]
            lea ecx, [eax + gQueued_smashes+0x20]
            mov dword ptr [eax + gQueued_smashes+0x20], edi
            mov edi, dword ptr [gZero_vector__smash+0x4]
            mov dword ptr [ecx + 4], edi
            mov edi, dword ptr [gZero_vector__smash+0x8]
            mov dword ptr [ecx + 8], edi
    L004ee45d:
            mov ecx, dword ptr [esp + 0x34]
            mov dword ptr [eax + gQueued_smashes+0x44], ecx
            mov ecx, dword ptr [esp + 0x10]
            cmp ecx, esi
            je L004ee4b8
            cmp dword ptr [ecx + 0x23c], esi
            je L004ee4b8
            cmp byte ptr [ecx + 0x238], 1
            jne L004ee4b8
            fld dword ptr [ecx + 0x1b4]
            fmul qword ptr [gDOUBLE_0058af40]
            fstp dword ptr [eax + gQueued_smashes+0x14]
            fld dword ptr [ecx + 0x1b8]
            fmul qword ptr [gDOUBLE_0058af40]
            fstp dword ptr [eax + gQueued_smashes+0x18]
            fld dword ptr [ecx + 0x1bc]
            fmul qword ptr [gDOUBLE_0058af40]
            fstp dword ptr [eax + gQueued_smashes+0x1c]
            jmp L004ee4ca
    L004ee4b8:
            mov dword ptr [eax + gQueued_smashes+0x14], esi
            mov dword ptr [eax + gQueued_smashes+0x18], esi
            mov dword ptr [eax + gQueued_smashes+0x1c], esi
    L004ee4ca:
            inc edx
            mov dword ptr [gCount_queued_smashes], edx
            mov ecx, dword ptr [ebp + 0x50]
            lea edx, [ebx + ebx*4]
            lea eax, [ebx + edx*2]
            shl eax, 4
            add eax, ebx
            lea ecx, [ecx + eax*4]
    L004ee4e2:
            mov eax, ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x20
    L004ee4ee:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 8
            ret 0x20
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
