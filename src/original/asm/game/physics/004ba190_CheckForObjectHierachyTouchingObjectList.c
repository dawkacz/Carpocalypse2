/* Original assembly of CheckForObjectHierachyTouchingObjectList. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ba190
void C2_NAKED C2_HOOK_FASTCALL CheckForObjectHierachyTouchingObjectList(tPhysics_object* pObject, tPhysics_object* pList, tPhysics_object* pList_original) {
    __asm {
    L004ba190:
            push ecx
            push ebx
            push ebp
            push edi
            xor ebx, ebx
            mov edi, ecx
            cmp edx, ebx
            mov dword ptr [esp + 0xc], edi
            mov ebp, edx
            je L004ba4db
            push esi
    L004ba1a7:
            cmp byte ptr [ebp + 0xec], bl
            je L004ba4cc
            fld dword ptr [edi + 0xf4]
            fsub dword ptr [ebp + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba327
            fld dword ptr [edi + 0xf8]
            fsub dword ptr [ebp + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba327
            fld dword ptr [edi + 0xfc]
            fsub dword ptr [ebp + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba327
            fld dword ptr [ebp + 0xf4]
            fsub dword ptr [edi + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba327
            fld dword ptr [ebp + 0xf8]
            fsub dword ptr [edi + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba327
            fld dword ptr [ebp + 0xfc]
            fsub dword ptr [edi + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba327
            mov ecx, dword ptr [ebp + 0x228]
            lea eax, [ebp + 0x228]
            cmp ecx, ebx
            mov edi, ebp
            je L004ba293
    L004ba273:
            mov ecx, dword ptr [edi + 0x188]
            cmp ecx, ebx
            je L004ba293
            cmp dword ptr [ecx], ebx
            je L004ba293
            mov edi, dword ptr [eax]
            mov ecx, dword ptr [edi + 0x228]
            lea eax, [edi + 0x228]
            cmp ecx, ebx
            jne L004ba273
    L004ba293:
            mov eax, dword ptr [gFace_num__car]
            mov byte ptr [edi + 0xec], bl
            add eax, -2
            mov word ptr [edi + 0x178], ax
            mov eax, dword ptr [edi + 0x224]
            cmp eax, ebx
            jne L004ba2c2
            cmp dword ptr [edi + 0x188], ebx
            jne L004ba2c2
            cmp dword ptr [edi + 0x18c], ebx
            je L004ba313
    L004ba2c2:
            cmp dword ptr [edi + 0x218], ebx
            jne L004ba2d2
            push ebx
            mov ecx, edi
            call MoveJointedObject
    L004ba2d2:
            mov esi, dword ptr [edi + 0x224]
            cmp esi, ebx
            je L004ba313
    L004ba2dc:
            cmp byte ptr [esi + 0xec], bl
            je L004ba2fa
            mov ecx, dword ptr [gFace_num__car]
            mov byte ptr [esi + 0xec], bl
            add ecx, -2
            mov word ptr [esi + 0x178], cx
    L004ba2fa:
            mov ecx, dword ptr [esi + 0x224]
            cmp ecx, ebx
            je L004ba309
            call MakeObjectListDoSomething
    L004ba309:
            mov esi, dword ptr [esi + 0x220]
            cmp esi, ebx
            jne L004ba2dc
    L004ba313:
            mov esi, dword ptr [esp + 0x18]
            mov ecx, edi
            push esi
            mov edx, esi
            call L004ba190
            mov edi, dword ptr [esp + 0x10]
            jmp L004ba32b
    L004ba327:
            mov esi, dword ptr [esp + 0x18]
    L004ba32b:
            mov ecx, dword ptr [edi + 0x224]
            cmp ecx, ebx
            je L004ba4ba
            cmp byte ptr [ebp + 0xec], bl
            je L004ba4ba
            cmp ecx, ebx
            je L004ba4ba
    L004ba34d:
            fld dword ptr [ecx + 0xf4]
            fsub dword ptr [ebp + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba3e3
            fld dword ptr [ecx + 0xf8]
            fsub dword ptr [ebp + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba3e3
            fld dword ptr [ecx + 0xfc]
            fsub dword ptr [ebp + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba3e3
            fld dword ptr [ebp + 0xf4]
            fsub dword ptr [ecx + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba3e3
            fld dword ptr [ebp + 0xf8]
            fsub dword ptr [ecx + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba3e3
            fld dword ptr [ebp + 0xfc]
            fsub dword ptr [ecx + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            jne L004ba3f6
    L004ba3e3:
            mov ecx, dword ptr [ecx + 0x220]
            cmp ecx, ebx
            je L004ba4ba
            jmp L004ba34d
    L004ba3f6:
            mov ecx, dword ptr [ebp + 0x228]
            lea eax, [ebp + 0x228]
            cmp ecx, ebx
            mov edi, ebp
            je L004ba428
    L004ba408:
            mov ecx, dword ptr [edi + 0x188]
            cmp ecx, ebx
            je L004ba428
            cmp dword ptr [ecx], ebx
            je L004ba428
            mov edi, dword ptr [eax]
            mov ecx, dword ptr [edi + 0x228]
            lea eax, [edi + 0x228]
            cmp ecx, ebx
            jne L004ba408
    L004ba428:
            mov edx, dword ptr [gFace_num__car]
            mov eax, dword ptr [edi + 0x224]
            add edx, -2
            cmp eax, ebx
            mov word ptr [edi + 0x178], dx
            mov byte ptr [edi + 0xec], bl
            jne L004ba458
            cmp dword ptr [edi + 0x188], ebx
            jne L004ba458
            cmp dword ptr [edi + 0x18c], ebx
            je L004ba4ac
    L004ba458:
            cmp dword ptr [edi + 0x218], ebx
            jne L004ba468
            push ebx
            mov ecx, edi
            call MoveJointedObject
    L004ba468:
            mov esi, dword ptr [edi + 0x224]
            cmp esi, ebx
            je L004ba4a8
    L004ba472:
            cmp byte ptr [esi + 0xec], bl
            je L004ba48f
            mov eax, dword ptr [gFace_num__car]
            mov byte ptr [esi + 0xec], bl
            add eax, -2
            mov word ptr [esi + 0x178], ax
    L004ba48f:
            mov ecx, dword ptr [esi + 0x224]
            cmp ecx, ebx
            je L004ba49e
            call MakeObjectListDoSomething
    L004ba49e:
            mov esi, dword ptr [esi + 0x220]
            cmp esi, ebx
            jne L004ba472
    L004ba4a8:
            mov esi, dword ptr [esp + 0x18]
    L004ba4ac:
            push esi
            mov edx, esi
            mov ecx, edi
            call L004ba190
            mov edi, dword ptr [esp + 0x10]
    L004ba4ba:
            mov edx, dword ptr [ebp + 0x224]
            cmp edx, ebx
            je L004ba4cc
            push esi
            mov ecx, edi
            call L004ba190
    L004ba4cc:
            mov ebp, dword ptr [ebp + 0x220]
            cmp ebp, ebx
            jne L004ba1a7
            pop esi
    L004ba4db:
            pop edi
            pop ebp
            pop ebx
            pop ecx
            ret 4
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
            nop
            nop
            nop
    }
}
