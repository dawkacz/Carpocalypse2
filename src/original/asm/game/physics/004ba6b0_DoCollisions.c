/* Original assembly of DoCollisions. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ba6b0
void C2_NAKED C2_HOOK_FASTCALL DoCollisions(tPhysics_object** pObject_list, tWorld_callbacks* pWorld_callbacks) {
    __asm {
            mov eax, 0x1e0c
            call _chkstk
            lea eax, [esp + 0xf0c]
            mov dword ptr [esp + 8], edx
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            lea ebp, [esp + 0x1c]
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x14], eax
            call ClearPhysicsScratchSpace
            mov dword ptr [gINT_006940a0], 1
            mov dword ptr [gINT_00692ddc], 0
            mov dword ptr [gFLOAT_00692dd0], 0
            mov dword ptr [gFLOAT_00692dd4], 0
            mov esi, dword ptr [edi]
            test esi, esi
            je L004ba71b
    L004ba70a:
            mov ecx, esi
            call InternalPrepareObject
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004ba70a
    L004ba71b:
            mov ebx, dword ptr [edi]
            mov edi, ebx
            mov ecx, dword ptr [ebx + 0x220]
            mov dword ptr [ebx + 0x22c], 0
            test ecx, ecx
            je L004ba7c8
    L004ba737:
            test edi, edi
            mov edx, edi
            je L004ba75a
    L004ba73d:
            fld dword ptr [ecx + 0xb0]
            fcomp dword ptr [edx + 0xb0]
            fnstsw ax
            test ah, 1
            je L004ba75a
            mov edx, dword ptr [edx + 0x22c]
            test edx, edx
            jne L004ba73d
    L004ba75a:
            cmp edx, edi
            jne L004ba774
            mov edi, ecx
            mov dword ptr [edx + 0x220], ecx
            mov ecx, dword ptr [ecx + 0x220]
            mov dword ptr [edi + 0x22c], edx
            jmp L004ba7c0
    L004ba774:
            test edx, edx
            je L004ba7a0
            mov eax, dword ptr [edx + 0x220]
            mov esi, dword ptr [ecx + 0x220]
            mov dword ptr [ecx + 0x220], eax
            mov dword ptr [eax + 0x22c], ecx
            mov dword ptr [edx + 0x220], ecx
            mov dword ptr [ecx + 0x22c], edx
            mov ecx, esi
            jmp L004ba7c0
    L004ba7a0:
            mov dword ptr [ebx + 0x22c], ecx
            mov eax, dword ptr [ecx + 0x220]
            mov dword ptr [ecx + 0x220], ebx
            mov ebx, ecx
            mov dword ptr [ecx + 0x22c], 0
            mov ecx, eax
    L004ba7c0:
            test ecx, ecx
            jne L004ba737
    L004ba7c8:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [edi + 0x220], 0
            mov dword ptr [ecx], ebx
    L004ba7d8:
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [gPrepared_objects], 0
            mov esi, dword ptr [edx]
            test esi, esi
            je L004ba8d0
    L004ba7f0:
            mov al, byte ptr [esi + 0x1dc]
            test al, al
            jne L004ba8c2
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004ba8c2
            mov eax, dword ptr [esi + 0x224]
            test eax, eax
            je L004ba864
            mov eax, dword ptr [eax + 0x188]
            test eax, eax
            je L004ba864
            cmp dword ptr [eax], 0
            je L004ba864
            mov edi, dword ptr [esi + 0x224]
            mov eax, dword ptr [gINT_006940a0]
            test edi, edi
            mov ebx, eax
            mov byte ptr [esi + 0x1dc], al
            je L004ba85e
    L004ba83c:
            mov eax, dword ptr [edi + 0x188]
            test eax, eax
            je L004ba854
            cmp dword ptr [eax], 0
            je L004ba854
            mov edx, ebx
            mov ecx, edi
            call DRMatrix33Inverse
    L004ba854:
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L004ba83c
    L004ba85e:
            inc dword ptr [gINT_006940a0]
    L004ba864:
            mov ebx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x10]
            xor edi, edi
            push ebx
            push edi
            push eax
            push ebp
            mov edx, esi
            mov dword ptr [gINT_006940a4], edi
            call SetUpQuickHingeData
            test eax, eax
            je L004ba8b3
    L004ba887:
            inc edi
            mov ecx, ebp
            mov ebp, dword ptr [esp + 0x14]
            cmp edi, 0x1e
            mov dword ptr [esp + 0x14], ecx
            jge L004ba8b8
            cmp dword ptr [gINT_006940a4], 3
            jge L004ba8b3
            push ebx
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push ebp
            mov edx, esi
            call SetUpQuickHingeData
            test eax, eax
            jne L004ba887
    L004ba8b3:
            cmp edi, 0x1e
            jl L004ba8c2
    L004ba8b8:
            mov ecx, offset gTooManyLoopsText
            call PhysicsWarning
    L004ba8c2:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004ba7f0
    L004ba8d0:
            mov eax, dword ptr [gPrepared_objects]
            test eax, eax
            jne L004ba7d8
            mov eax, dword ptr [gINT_00692ddc]
            xor esi, esi
            test eax, eax
            jle L004ba905
            mov edi, offset gCollision_contacts
    L004ba8ed:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, edi
            call RotateObjectFirstOrder
            mov eax, dword ptr [gINT_00692ddc]
            inc esi
            add edi, 0x60
            cmp esi, eax
            jl L004ba8ed
    L004ba905:
            mov ecx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [ecx]
            call AddDoubleTorqueToMatrix
            mov ebx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [ebx]
            test ebp, ebp
            je L004ba9d2
    L004ba91e:
            mov al, byte ptr [ebp + 0xec]
            test al, al
            jne L004ba9c4
            test byte ptr [ebp + 0x1df], 2
            je L004ba9c4
            mov eax, dword ptr [ebp + 0x1d8]
            mov ecx, 2
            cmp eax, ebp
            je L004ba95c
    L004ba948:
            xor edx, edx
            mov dl, byte ptr [eax + 0x1df]
            mov eax, dword ptr [eax + 0x1d8]
            and ecx, edx
            cmp eax, ebp
            jne L004ba948
    L004ba95c:
            test cl, 2
            je L004ba9c4
            mov byte ptr [ebp + 0xec], 1
            mov edi, ebp
    L004ba96a:
            mov eax, dword ptr [edi + 0x224]
            mov byte ptr [edi + 0xec], 1
            test eax, eax
            mov byte ptr [edi + 0x1df], 0
            je L004ba9b6
            mov esi, eax
            test esi, esi
            je L004ba9b6
    L004ba988:
            mov eax, dword ptr [esi + 0x224]
            mov byte ptr [esi + 0xec], 1
            test eax, eax
            mov byte ptr [esi + 0x1df], 0
            je L004ba9ac
            mov edx, 1
            mov ecx, eax
            call SetCollisionInfoDoNothing
    L004ba9ac:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004ba988
    L004ba9b6:
            mov edi, dword ptr [edi + 0x1d8]
            test edi, edi
            je L004ba9c4
            cmp edi, ebp
            jne L004ba96a
    L004ba9c4:
            mov ebp, dword ptr [ebp + 0x220]
            test ebp, ebp
            jne L004ba91e
    L004ba9d2:
            mov esi, dword ptr [ebx]
            test esi, esi
            je L004ba9f3
    L004ba9d8:
            mov al, byte ptr [esi + 0xec]
            test al, al
            jne L004ba9e9
            mov ecx, esi
            call TranslateObject
    L004ba9e9:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004ba9d8
    L004ba9f3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1e0c
            ret
            nop
            nop
    }
}
