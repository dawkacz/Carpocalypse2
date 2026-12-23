/* Original assembly of MakeCharacterPhysics. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004085f0
int C2_NAKED C2_HOOK_FASTCALL MakeCharacterPhysics(tPed_character_instance* pCharacter, tPhysics_object* obj, br_actor* actor, void* frame, br_vector3* bone_pos, int kind, undefined4 pArg3, int flag, int bone_index, br_vector3* bone_vec, br_vector3* bone_ptr) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x14]
            mov esi, edx
            mov ebp, ecx
            lea eax, [edi + 0x2c]
            lea ecx, [esi + 0x8c]
            push eax
            push ecx
            call BrMatrix34Copy
            mov edx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [esi], edi
            mov edi, dword ptr [esp + 0x24]
            add esp, 8
            xor ecx, ecx
            test edi, edi
            push edx
            mov edx, dword ptr [esp + 0x1c]
            sete cl
            push eax
            push ecx
            mov ecx, esi
            call MakeCharacterPhysicsSetup
            mov dword ptr [esi + 0x23c], ebp
            xor ebp, ebp
            mov ebx, dword ptr [esp + 0x20]
            mov dl, bl
            add dl, 2
            cmp edi, ebp
            mov byte ptr [esi + 0x238], dl
            je L0040865e
            mov eax, dword ptr [edi]
            mov dword ptr [esi + 0x14], eax
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esi + 0x18], ecx
            mov edx, dword ptr [edi + 8]
            mov dword ptr [esi + 0x1c], edx
    L0040865e:
            push ebp
            push ebp
            lea eax, [esi + 0x68]
            push ebp
            push eax
            mov byte ptr [esi + 0xec], 1
            mov byte ptr [esi + 0xed], 1
            call BrVector3SetFloat
            add esp, 0x10
            lea ecx, [esi + 0x74]
            push ebp
            push ebp
            push ebp
            push ecx
            call BrVector3SetFloat
            add esp, 0x10
            lea edx, [esi + 0x1c0]
            push ebp
            push ebp
            push ebp
            push edx
            call BrVector3SetFloat
            add esp, 0x10
            lea eax, [esi + 0x1a8]
            push ebp
            push ebp
            push ebp
            push eax
            call BrVector3SetFloat
            mov cl, byte ptr [esp + 0x3c]
            add esp, 0x10
            cmp ebx, 1
            mov byte ptr [esi + 0x190], cl
            mov dword ptr [esi + 0x60], 0x3f800000
            mov dword ptr [esi + 0x258], ebp
            mov dword ptr [esi + 0x25c], ebp
            jne L004086da
            mov eax, dword ptr [esi + 0x19c]
            or al, bl
            jmp L004086e7
    L004086da:
            cmp ebx, 2
            jne L004086ed
            mov eax, dword ptr [esi + 0x19c]
            or al, bl
    L004086e7:
            mov dword ptr [esi + 0x19c], eax
    L004086ed:
            cmp dword ptr [esp + 0x28], ebp
            je L00408782
            mov ecx, esi
            call PHILAddObjectWithFlag
            test eax, eax
            je L0040870b
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x24
    L0040870b:
            push 0x3ff00000
            push ebp
            push ebp
            push esi
            call PHILSetObjectProperty
            mov ecx, dword ptr [esp + 0x34]
            add esp, 0x10
            xor edx, edx
            cmp ecx, ebp
            sete dl
            push edx
            push 3
            push esi
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 4
            push esi
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 5
            push esi
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 7
            push esi
            call PHILSetObjectProperty
            fld dword ptr [gPed_buoyancy_factor]
            add esp, 0xc
            sub esp, 8
            fstp qword ptr [esp]
            push 8
            push esi
            call PHILSetObjectProperty
            add esp, 0x10
            cmp ebx, 3
            jne L00408782
            push 1
            push 6
            push esi
            call PHILSetObjectProperty
            add esp, 0xc
    L00408782:
            mov eax, dword ptr [gPed_67697c]
            mov eax, dword ptr [eax + 0x10]
            cmp eax, ebp
            je L00408795
            lea edx, [ebx + 2]
            mov ecx, esi
            call eax
    L00408795:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            ret 0x24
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
            nop
    }
}
