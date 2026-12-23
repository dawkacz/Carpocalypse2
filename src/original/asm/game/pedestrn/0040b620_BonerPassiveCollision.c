/* Original assembly of BonerPassiveCollision. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040b620
int C2_NAKED C2_HOOK_FASTCALL BonerPassiveCollision(tPed_character_instance* pCharacter, tPhysics_object* pActivator) {
    __asm {
            push ecx
            push ebx
            mov ebx, ecx
            mov dword ptr [esp + 4], edx
            mov eax, dword ptr [ebx + 0x14]
            test eax, eax
            jne L0040b637
            mov eax, 1
            pop ebx
            pop ecx
            ret
    L0040b637:
            push edi
            push esi
            test al, 4
            push ebp
            je L0040b645
            xor esi, esi
            jmp L0040b726
    L0040b645:
            test al, 1
            je L0040b65b
            mov eax, dword ptr [ebx]
            movsx edx, byte ptr [ebx + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov esi, dword ptr [eax + edx*8 + 4]
            jmp L0040b691
    L0040b65b:
            mov ecx, dword ptr [ebx]
            movsx edx, byte ptr [ebx + 5]
            mov esi, dword ptr [ecx + 0x28]
            mov eax, dword ptr [esi + 0x34]
            lea edi, [eax + edx*8]
            xor edx, edx
            mov dl, byte ptr [esi + 0x29]
            xor eax, eax
            test edx, edx
            jle L0040b68f
            mov edi, dword ptr [edi + 4]
            mov ecx, edi
    L0040b67a:
            mov esi, dword ptr [ecx]
            mov ebp, dword ptr [esi + 0x20]
            test ebp, ebp
            jne L0040b74e
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0040b67a
    L0040b68f:
            xor esi, esi
    L0040b691:
            lea ebp, [ebx + 0xd8]
            mov byte ptr [esi + 0xec], 0
            test ebp, ebp
            je L0040b6d1
            mov ecx, dword ptr [ebp]
            mov edi, dword ptr [esi + 0x224]
            mov dword ptr [esi + 0x68], ecx
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [esi + 0x6c], edx
            mov eax, dword ptr [ebp + 8]
            test edi, edi
            mov dword ptr [esi + 0x70], eax
            je L0040b6d1
    L0040b6be:
            mov edx, ebp
            mov ecx, edi
            call SetObjectV
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L0040b6be
    L0040b6d1:
            push 1
            push 0
            xor edx, edx
            mov ecx, esi
            call PHILMakeObjectActive
            mov byte ptr [esi + 0xed], 1
            push 0x3ff00000
            push 0
            push 0
            push esi
            call PHILSetObjectProperty
            add esp, 0x10
            push 0
            push 3
            push esi
            call PHILSetObjectProperty
            add esp, 0xc
            push 0
            push 4
            push esi
            call PHILSetObjectProperty
            add esp, 0xc
            push 0
            push 5
            push esi
            call PHILSetObjectProperty
            mov eax, dword ptr [ebx + 0x14]
            add esp, 0xc
            or al, 4
            mov dword ptr [ebx + 0x14], eax
    L0040b726:
            mov edx, dword ptr [ebx + 0x14]
            or edx, 4
            mov dword ptr [ebx + 0x14], edx
            mov ecx, dword ptr [gPed_67697c]
            mov eax, dword ptr [ecx]
            test eax, eax
            je L0040b746
            mov edx, dword ptr [esp + 0x10]
            mov ecx, ebx
            push edx
            mov edx, esi
            call eax
    L0040b746:
            pop ebp
            pop esi
            pop edi
            xor eax, eax
            pop ebx
            pop ecx
            ret
    L0040b74e:
            mov esi, dword ptr [edi + eax*4]
            jmp L0040b691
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
