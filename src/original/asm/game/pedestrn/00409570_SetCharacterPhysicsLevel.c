/* Original assembly of SetCharacterPhysicsLevel. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00409570
int C2_NAKED C2_HOOK_CDECL SetCharacterPhysicsLevel(tPed_character_instance* pCharacter, int pLevel, tU32 pArg3) {
    __asm {
            mov edx, dword ptr [esp + 8]
            push ebx
            mov ebx, dword ptr [esp + 8]
            push ebp
            xor eax, eax
            push esi
            cmp edx, 5
            push edi
            jge L004095a2
            test byte ptr [ebx + 0x14], 4
            jne L00409590
            mov eax, 0x1f
            jmp L004095a2
    L00409590:
            mov edx, 1
            mov ecx, ebx
            call BonerActiveHalted2
            mov edx, dword ptr [esp + 0x18]
            xor eax, eax
    L004095a2:
            cmp edx, 1
            jge L004095b2
            mov ecx, ebx
            call CharacterNoLongerCollideworthy
            mov edx, dword ptr [esp + 0x18]
    L004095b2:
            test edx, edx
            je L004096e1
            mov eax, dword ptr [esp + 0x1c]
            push -1
            push eax
            and edx, 2
            mov ecx, ebx
            call MakeCharacterCollideworthy2
            cmp eax, 0x17
            jne L004095d2
            xor eax, eax
    L004095d2:
            test byte ptr [esp + 0x18], 4
            je L004096e1
            test eax, eax
            jne L004096e1
            mov eax, dword ptr [ebx + 0x14]
            test al, 4
            jne L004096df
            test eax, eax
            jne L004095fe
            mov eax, 0x15
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004095fe:
            test al, 1
            je L00409614
            mov ecx, dword ptr [ebx]
            movsx eax, byte ptr [ebx + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov esi, dword ptr [ecx + eax*8 + 4]
            jmp L0040964a
    L00409614:
            mov edx, dword ptr [ebx]
            movsx eax, byte ptr [ebx + 5]
            mov ecx, dword ptr [edx + 0x28]
            mov edx, dword ptr [ecx + 0x34]
            lea esi, [edx + eax*8]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x29]
            xor eax, eax
            test edx, edx
            jle L00409648
            mov esi, dword ptr [esi + 4]
            mov ecx, esi
    L00409633:
            mov edi, dword ptr [ecx]
            mov ebp, dword ptr [edi + 0x20]
            test ebp, ebp
            jne L004096e6
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00409633
    L00409648:
            xor esi, esi
    L0040964a:
            lea ebp, [ebx + 0xd8]
            mov byte ptr [esi + 0xec], 0
            test ebp, ebp
            je L0040968a
            mov eax, dword ptr [ebp]
            mov edi, dword ptr [esi + 0x224]
            mov dword ptr [esi + 0x68], eax
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [esi + 0x6c], ecx
            mov edx, dword ptr [ebp + 8]
            test edi, edi
            mov dword ptr [esi + 0x70], edx
            je L0040968a
    L00409677:
            mov edx, ebp
            mov ecx, edi
            call SetObjectV
            mov edi, dword ptr [edi + 0x220]
            test edi, edi
            jne L00409677
    L0040968a:
            push 1
            push 0
            xor edx, edx
            mov ecx, esi
            call PHILMakeObjectActive
            push 0x3ff00000
            push 0
            push 0
            push esi
            mov byte ptr [esi + 0xed], 1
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
    L004096df:
            xor eax, eax
    L004096e1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004096e6:
            mov esi, dword ptr [esi + eax*4]
            jmp L0040964a
            nop
            nop
    }
}
