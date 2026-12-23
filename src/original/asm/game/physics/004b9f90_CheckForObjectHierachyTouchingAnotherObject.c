/* Original assembly of CheckForObjectHierachyTouchingAnotherObject. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b9f90
int C2_NAKED C2_HOOK_FASTCALL CheckForObjectHierachyTouchingAnotherObject(tPhysics_object* pObject, tPhysics_object* pList, tPhysics_object* pList_original) {
    __asm {
    L004b9f90:
            fld dword ptr [ecx + 0xf4]
            fsub dword ptr [edx + 0x100]
            push ebx
            push ebp
            push esi
            push edi
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba184
            fld dword ptr [ecx + 0xf8]
            fsub dword ptr [edx + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba184
            fld dword ptr [ecx + 0xfc]
            fsub dword ptr [edx + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba184
            fld dword ptr [edx + 0xf4]
            fsub dword ptr [ecx + 0x100]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba184
            fld dword ptr [edx + 0xf8]
            fsub dword ptr [ecx + 0x104]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba184
            fld dword ptr [edx + 0xfc]
            fsub dword ptr [ecx + 0x108]
            fcomp qword ptr [gDOUBLE_0058a798]
            fnstsw ax
            test ah, 0x41
            je L004ba184
            mov al, byte ptr [edx + 0xec]
            mov ebp, edx
            test al, al
            je L004ba178
            mov ecx, dword ptr [edx + 0x228]
            lea eax, [edx + 0x228]
            test ecx, ecx
            je L004ba083
    L004ba062:
            mov ecx, dword ptr [ebp + 0x188]
            test ecx, ecx
            je L004ba083
            cmp dword ptr [ecx], 0
            je L004ba083
            mov ebp, dword ptr [eax]
            mov ecx, dword ptr [ebp + 0x228]
            lea eax, [ebp + 0x228]
            test ecx, ecx
            jne L004ba062
    L004ba083:
            mov eax, dword ptr [gFace_num__car]
            mov byte ptr [ebp + 0xec], 0
            add eax, -2
            mov word ptr [ebp + 0x178], ax
            mov eax, dword ptr [ebp + 0x224]
            test eax, eax
            jne L004ba0b7
            mov eax, dword ptr [ebp + 0x188]
            test eax, eax
            jne L004ba0b7
            mov eax, dword ptr [ebp + 0x18c]
            test eax, eax
            je L004ba10e
    L004ba0b7:
            mov eax, dword ptr [ebp + 0x218]
            test eax, eax
            jne L004ba0ca
            push 0
            mov ecx, ebp
            call MoveJointedObject
    L004ba0ca:
            mov esi, dword ptr [ebp + 0x224]
            test esi, esi
            je L004ba10e
    L004ba0d4:
            mov al, byte ptr [esi + 0xec]
            test al, al
            je L004ba0f5
            mov ecx, dword ptr [gFace_num__car]
            mov byte ptr [esi + 0xec], 0
            add ecx, -2
            mov word ptr [esi + 0x178], cx
    L004ba0f5:
            mov ecx, dword ptr [esi + 0x224]
            test ecx, ecx
            je L004ba104
            call MakeObjectListDoSomething
    L004ba104:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004ba0d4
    L004ba10e:
            mov ebx, dword ptr [esp + 0x14]
            test ebx, ebx
            mov edi, ebx
            je L004ba178
    L004ba118:
            mov al, byte ptr [edi + 0xec]
            test al, al
            je L004ba16e
            push ebx
            mov edx, edi
            mov ecx, ebp
            call L004b9f90
            mov esi, dword ptr [ebp + 0x224]
            test esi, esi
            je L004ba15c
            mov al, byte ptr [edi + 0xec]
            test al, al
            je L004ba15c
            test esi, esi
            je L004ba15c
    L004ba144:
            push ebx
            mov edx, edi
            mov ecx, esi
            call L004b9f90
            test eax, eax
            jne L004ba15c
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004ba144
    L004ba15c:
            mov edx, dword ptr [edi + 0x224]
            test edx, edx
            je L004ba16e
            push ebx
            mov ecx, ebp
            call CheckForObjectHierachyTouchingObjectList
    L004ba16e:
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004ba118
    L004ba178:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L004ba184:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 4
            nop
            nop
            nop
    }
}
