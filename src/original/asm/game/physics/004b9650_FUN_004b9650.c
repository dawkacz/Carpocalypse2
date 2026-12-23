/* Original assembly of FUN_004b9650. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b9650
int C2_NAKED C2_HOOK_FASTCALL FUN_004b9650(tPhysics_object* pObject, tPhysics_object* pParent_context) {
    __asm {
    L004b9650:
            push ecx
            push ebx
            push esi
            mov esi, ecx
            push edi
            xor edi, edi
            mov ebx, edx
            mov eax, dword ptr [esi + 0x188]
            mov dword ptr [esi + 0x230], ebx
            cmp eax, edi
            mov dword ptr [esi + 0x1e4], edi
            je L004b96d5
            mov ecx, dword ptr [esi + 0x19c]
            test ch, 4
            jne L004b96d5
            mov ecx, dword ptr [eax]
            cmp ecx, 4
            ja L004b96c2
            jmp dword ptr [ecx*4 + 0x4b9730]
            mov edi, 4
            jmp L004b96d5
            mov edi, 3
            jmp L004b96d5
            cmp dword ptr [ebx + 0x1e4], edi
            jne L004b96b5
            or eax, 0xffffffff
            mov edi, 2
            mov dword ptr [esi + 0x1e4], eax
            mov dword ptr [ebx + 0x1e4], eax
            jmp L004b96d5
    L004b96b5:
            mov dword ptr [eax], 1
            mov edi, 5
            jmp L004b96d5
    L004b96c2:
            mov edx, 0x676920
            mov ecx, 8
            call PhysicsError
            mov edi, dword ptr [esp + 0xc]
    L004b96d5:
            mov eax, dword ptr [esi + 0x18c]
            test eax, eax
            je L004b96fb
            mov eax, dword ptr [eax]
            sub eax, 2
            je L004b96f8
            dec eax
            je L004b96f3
            sub eax, 2
            jne L004b96fb
            add edi, 2
            jmp L004b96fb
    L004b96f3:
            add edi, 3
            jmp L004b96fb
    L004b96f8:
            add edi, 4
    L004b96fb:
            mov eax, dword ptr [esi + 0x19c]
            test ah, 4
            jne L004b9708
            mov ebx, esi
    L004b9708:
            mov esi, dword ptr [esi + 0x224]
            test esi, esi
            je L004b9727
    L004b9712:
            mov edx, ebx
            mov ecx, esi
            call L004b9650
            mov esi, dword ptr [esi + 0x220]
            add edi, eax
            test esi, esi
            jne L004b9712
    L004b9727:
            mov eax, edi
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret
            mov edi, edi
            _emit 0xd5
            _emit 0x96
            _emit 0x4b
            _emit 0x00
            _emit 0xbb
            _emit 0x96
            _emit 0x4b
            _emit 0x00
            _emit 0x89
            _emit 0x96
            _emit 0x4b
            _emit 0x00
            _emit 0x90
            _emit 0x96
            _emit 0x4b
            _emit 0x00
            _emit 0x97
            _emit 0x96
            _emit 0x4b
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
