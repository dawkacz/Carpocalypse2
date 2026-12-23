/* Original assembly of FUN_004be0e0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004be0e0
void C2_NAKED C2_HOOK_FASTCALL FUN_004be0e0(tPhysics_object* pObject, tPhysics_object* pList) {
    __asm {
    L004be0e0:
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor ebx, ebx
            mov ebp, edx
            cmp byte ptr [edi + 0xec], bl
            je L004be343
            mov eax, dword ptr [edi + 0x228]
            cmp eax, ebx
            je L004be11a
    L004be100:
            mov ecx, dword ptr [edi + 0x188]
            cmp ecx, ebx
            je L004be11a
            cmp dword ptr [ecx], ebx
            je L004be11a
            mov edi, eax
            mov eax, dword ptr [edi + 0x228]
            cmp eax, ebx
            jne L004be100
    L004be11a:
            mov eax, dword ptr [gFace_num__car]
            mov byte ptr [edi + 0xec], bl
            add eax, -2
            mov word ptr [edi + 0x178], ax
            mov eax, dword ptr [edi + 0x224]
            cmp eax, ebx
            jne L004be149
            cmp dword ptr [edi + 0x188], ebx
            jne L004be149
            cmp dword ptr [edi + 0x18c], ebx
            je L004be19a
    L004be149:
            cmp dword ptr [edi + 0x218], ebx
            jne L004be159
            push ebx
            mov ecx, edi
            call MoveJointedObject
    L004be159:
            mov esi, dword ptr [edi + 0x224]
            cmp esi, ebx
            je L004be19a
    L004be163:
            cmp byte ptr [esi + 0xec], bl
            je L004be181
            mov ecx, dword ptr [gFace_num__car]
            mov byte ptr [esi + 0xec], bl
            add ecx, -2
            mov word ptr [esi + 0x178], cx
    L004be181:
            mov ecx, dword ptr [esi + 0x224]
            cmp ecx, ebx
            je L004be190
            call MakeObjectListDoSomething
    L004be190:
            mov esi, dword ptr [esi + 0x220]
            cmp esi, ebx
            jne L004be163
    L004be19a:
            cmp ebp, ebx
            mov esi, ebp
            je L004be343
    L004be1a4:
            cmp byte ptr [esi + 0xec], bl
            je L004be335
            fld dword ptr [edi + 0xf4]
            fsub dword ptr [esi + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be253
            fld dword ptr [edi + 0xf8]
            fsub dword ptr [esi + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be253
            fld dword ptr [edi + 0xfc]
            fsub dword ptr [esi + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be253
            fld dword ptr [esi + 0xf4]
            fsub dword ptr [edi + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be253
            fld dword ptr [esi + 0xf8]
            fsub dword ptr [edi + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be253
            fld dword ptr [esi + 0xfc]
            fsub dword ptr [edi + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be253
            mov edx, ebp
            mov ecx, esi
            call L004be0e0
    L004be253:
            mov ecx, dword ptr [edi + 0x224]
            cmp ecx, ebx
            je L004be323
            cmp byte ptr [esi + 0xec], bl
            je L004be323
            cmp ecx, ebx
            je L004be323
    L004be275:
            fld dword ptr [ecx + 0xf4]
            fsub dword ptr [esi + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be30b
            fld dword ptr [ecx + 0xf8]
            fsub dword ptr [esi + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be30b
            fld dword ptr [ecx + 0xfc]
            fsub dword ptr [esi + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be30b
            fld dword ptr [esi + 0xf4]
            fsub dword ptr [ecx + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be30b
            fld dword ptr [esi + 0xf8]
            fsub dword ptr [ecx + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004be30b
            fld dword ptr [esi + 0xfc]
            fsub dword ptr [ecx + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            jne L004be31a
    L004be30b:
            mov ecx, dword ptr [ecx + 0x220]
            cmp ecx, ebx
            je L004be323
            jmp L004be275
    L004be31a:
            mov edx, ebp
            mov ecx, esi
            call L004be0e0
    L004be323:
            mov edx, dword ptr [esi + 0x224]
            cmp edx, ebx
            je L004be335
            push ebp
            mov ecx, edi
            call CheckForObjectHierachyTouchingObjectList
    L004be335:
            mov esi, dword ptr [esi + 0x220]
            cmp esi, ebx
            jne L004be1a4
    L004be343:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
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
