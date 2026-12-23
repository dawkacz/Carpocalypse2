/* Original assembly of PrepareObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b9770
void C2_NAKED C2_HOOK_FASTCALL PrepareObject(tPhysics_object* pObject, tPhysics_object** pList) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov esi, ecx
            call InternalPrepareObject
            mov dword ptr [gPrepared_objects], 1
            mov ecx, dword ptr [esi + 0x22c]
            test ecx, ecx
            je L004b9802
            fld dword ptr [esi + 0xb0]
            fcomp dword ptr [ecx + 0xb0]
            fnstsw ax
            test ah, 1
            je L004b9802
    L004b97a5:
            mov eax, dword ptr [ecx + 0x22c]
            mov edx, dword ptr [esi + 0x220]
            test eax, eax
            je L004b97bb
            mov dword ptr [eax + 0x220], esi
    L004b97bb:
            test edx, edx
            je L004b97c5
            mov dword ptr [edx + 0x22c], ecx
    L004b97c5:
            mov dword ptr [ecx + 0x22c], esi
            mov dword ptr [esi + 0x22c], eax
            mov dword ptr [ecx + 0x220], edx
            mov dword ptr [esi + 0x220], ecx
            mov ecx, dword ptr [esi + 0x22c]
            test ecx, ecx
            je L004b97fe
            fld dword ptr [esi + 0xb0]
            fcomp dword ptr [ecx + 0xb0]
            fnstsw ax
            test ah, 1
            jne L004b97a5
            test ecx, ecx
            jne L004b9874
    L004b97fe:
            mov dword ptr [edi], esi
            jmp L004b9874
    L004b9802:
            mov ecx, dword ptr [esi + 0x220]
            test ecx, ecx
            je L004b9874
            fld dword ptr [esi + 0xb0]
            fcomp dword ptr [ecx + 0xb0]
            fnstsw ax
            test ah, 0x41
            jne L004b9874
    L004b981f:
            mov eax, dword ptr [esi + 0x22c]
            mov edx, dword ptr [ecx + 0x220]
            test eax, eax
            je L004b9835
            mov dword ptr [eax + 0x220], ecx
    L004b9835:
            test edx, edx
            je L004b983f
            mov dword ptr [edx + 0x22c], esi
    L004b983f:
            mov dword ptr [esi + 0x22c], ecx
            mov dword ptr [ecx + 0x22c], eax
            mov dword ptr [esi + 0x220], edx
            mov dword ptr [ecx + 0x220], esi
            mov ecx, dword ptr [esi + 0x220]
            test ecx, ecx
            je L004b9874
            fld dword ptr [esi + 0xb0]
            fcomp dword ptr [ecx + 0xb0]
            fnstsw ax
            test ah, 0x41
            je L004b981f
    L004b9874:
            mov eax, dword ptr [gINT_006940ac]
            test eax, eax
            je L004b99c7
            mov al, byte ptr [esi + 0xec]
            mov ebp, dword ptr [edi]
            test al, al
            mov dword ptr [esp + 0x10], ebp
            mov ebx, esi
            je L004b99c7
            mov ecx, dword ptr [esi + 0x228]
            lea eax, [esi + 0x228]
            test ecx, ecx
            je L004b98c8
    L004b98a7:
            mov ecx, dword ptr [ebx + 0x188]
            test ecx, ecx
            je L004b98c8
            cmp dword ptr [ecx], 0
            je L004b98c8
            mov ebx, dword ptr [eax]
            mov ecx, dword ptr [ebx + 0x228]
            lea eax, [ebx + 0x228]
            test ecx, ecx
            jne L004b98a7
    L004b98c8:
            mov eax, dword ptr [gFace_num__car]
            mov byte ptr [ebx + 0xec], 0
            add eax, -2
            mov word ptr [ebx + 0x178], ax
            mov eax, dword ptr [ebx + 0x224]
            test eax, eax
            jne L004b98fc
            mov eax, dword ptr [ebx + 0x188]
            test eax, eax
            jne L004b98fc
            mov eax, dword ptr [ebx + 0x18c]
            test eax, eax
            je L004b9953
    L004b98fc:
            mov eax, dword ptr [ebx + 0x218]
            test eax, eax
            jne L004b990f
            push 0
            mov ecx, ebx
            call MoveJointedObject
    L004b990f:
            mov edi, dword ptr [ebx + 0x224]
            test edi, edi
            je L004b9953
    L004b9919:
            mov al, byte ptr [edi + 0xec]
            test al, al
            je L004b993a
            mov ecx, dword ptr [gFace_num__car]
            mov byte ptr [edi + 0xec], 0
            add ecx, -2
            mov word ptr [edi + 0x178], cx
    L004b993a:
            mov ecx, dword ptr [edi + 0x224]
            test ecx, ecx
            je L004b9949
            call MakeObjectListDoSomething
    L004b9949:
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004b9919
    L004b9953:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004b99c7
    L004b995b:
            mov al, byte ptr [ebp + 0xec]
            test al, al
            je L004b99bd
            mov edx, dword ptr [esp + 0x10]
            mov ecx, ebx
            push edx
            mov edx, ebp
            call CheckForObjectHierachyTouchingAnotherObject
            mov edi, dword ptr [ebx + 0x224]
            test edi, edi
            je L004b99a7
            mov al, byte ptr [ebp + 0xec]
            test al, al
            je L004b99a7
            test edi, edi
            je L004b99a7
    L004b998b:
            mov eax, dword ptr [esp + 0x10]
            mov edx, ebp
            push eax
            mov ecx, edi
            call CheckForObjectHierachyTouchingAnotherObject
            test eax, eax
            jne L004b99a7
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004b998b
    L004b99a7:
            mov edx, dword ptr [ebp + 0x224]
            test edx, edx
            je L004b99bd
            mov ecx, dword ptr [esp + 0x10]
            push ecx
            mov ecx, ebx
            call CheckForObjectHierachyTouchingObjectList
    L004b99bd:
            mov ebp, dword ptr [ebp + 0x220]
            test ebp, ebp
            jne L004b995b
    L004b99c7:
            mov eax, dword ptr [gReduced_object_list]
            test eax, eax
            je L004b99da
            mov edx, dword ptr [eax]
            mov dword ptr [esi + 0x234], edx
            mov dword ptr [eax], esi
    L004b99da:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
