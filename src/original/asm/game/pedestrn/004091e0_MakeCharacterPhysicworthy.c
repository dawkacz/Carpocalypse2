/* Original assembly of MakeCharacterPhysicworthy. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004091e0
int C2_NAKED C2_HOOK_FASTCALL MakeCharacterPhysicworthy(tPed_character_instance* pCharacter) {
    __asm {
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov eax, dword ptr [ebp + 0x14]
            test al, 4
            je L004091f7
            mov eax, 0x17
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004091f7:
            test eax, eax
            jne L00409205
            mov eax, 0x15
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00409205:
            test al, 1
            je L0040921c
            mov ecx, dword ptr [ebp]
            movsx eax, byte ptr [ebp + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov edi, dword ptr [ecx + eax*8 + 4]
            jmp L00409253
    L0040921c:
            mov edx, dword ptr [ebp]
            movsx eax, byte ptr [ebp + 5]
            mov ecx, dword ptr [edx + 0x28]
            mov edx, dword ptr [ecx + 0x34]
            lea esi, [edx + eax*8]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x29]
            xor eax, eax
            test edx, edx
            jle L00409251
            mov esi, dword ptr [esi + 4]
            mov ecx, esi
    L0040923c:
            mov edi, dword ptr [ecx]
            mov ebx, dword ptr [edi + 0x20]
            test ebx, ebx
            jne L004092ee
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0040923c
    L00409251:
            xor edi, edi
    L00409253:
            lea ebx, [ebp + 0xd8]
            mov byte ptr [edi + 0xec], 0
            test ebx, ebx
            je L00409292
            mov eax, dword ptr [ebx]
            mov esi, dword ptr [edi + 0x224]
            mov dword ptr [edi + 0x68], eax
            mov ecx, dword ptr [ebx + 4]
            mov dword ptr [edi + 0x6c], ecx
            mov edx, dword ptr [ebx + 8]
            test esi, esi
            mov dword ptr [edi + 0x70], edx
            je L00409292
    L0040927f:
            mov edx, ebx
            mov ecx, esi
            call SetObjectV
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L0040927f
    L00409292:
            push 1
            push 0
            xor edx, edx
            mov ecx, edi
            call PHILMakeObjectActive
            mov byte ptr [edi + 0xed], 1
            push 0x3ff00000
            push 0
            push 0
            push edi
            call PHILSetObjectProperty
            add esp, 0x10
            push 0
            push 3
            push edi
            call PHILSetObjectProperty
            add esp, 0xc
            push 0
            push 4
            push edi
            call PHILSetObjectProperty
            add esp, 0xc
            push 0
            push 5
            push edi
            call PHILSetObjectProperty
            mov eax, dword ptr [ebp + 0x14]
            add esp, 0xc
            or al, 4
            pop edi
            mov dword ptr [ebp + 0x14], eax
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
    L004092ee:
            mov edi, dword ptr [esi + eax*4]
            jmp L00409253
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
