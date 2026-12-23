/* Original assembly of CharacterNoLongerCollideworthy. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00409090
undefined4 C2_NAKED C2_HOOK_FASTCALL CharacterNoLongerCollideworthy(tPed_character_instance* pCharacter) {
    __asm {
            push ebp
            push edi
            mov edi, ecx
            xor ebp, ebp
            mov eax, dword ptr [edi + 0x14]
            cmp eax, ebp
            jne L004090a5
            mov eax, 0x1f
            pop edi
            pop ebp
            ret
    L004090a5:
            mov ecx, dword ptr [edi]
            push esi
            push ebx
            mov ebx, dword ptr [ecx + 0x28]
            test al, 1
            je L00409179
            movsx edx, byte ptr [edi + 5]
            mov eax, dword ptr [ebx + 0x38]
            mov esi, dword ptr [eax + edx*8 + 4]
            mov ecx, esi
            call PHILRemoveObject
            mov dword ptr [esi + 0x1d8], ebp
            mov dword ptr [esi + 0x23c], ebp
            movsx ecx, byte ptr [edi + 5]
            mov edx, dword ptr [ebx + 0x38]
            mov byte ptr [edx + ecx*8], 0
            mov eax, dword ptr [edi + 0xc]
            cmp eax, ebp
            je L004091c1
            mov al, byte ptr [edi + 6]
            test al, al
            jl L004091c1
            mov ecx, dword ptr [ebx + 0x34]
            mov ebp, 1
            movsx eax, al
            lea esi, [ecx + eax*8]
            mov al, byte ptr [ebx + 0x29]
            cmp al, 1
            jbe L00409164
    L00409108:
            mov edx, dword ptr [ebp*4 + gPow2_array]
            mov eax, dword ptr [edi + 0xc]
            test edx, eax
            je L0040915a
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [eax + ebp*4]
            call PHILReturnObjectStatus
            cmp eax, 2
            jne L00409135
            mov ecx, dword ptr [ebp*4 + gPow2_array]
            mov eax, dword ptr [edi + 0x10]
            or eax, ecx
            mov dword ptr [edi + 0x10], eax
    L00409135:
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [edx + ebp*4]
            call PHILRemoveObject
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [eax + ebp*4]
            xor eax, eax
            mov dword ptr [ecx + 0x1d8], eax
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [edx + ebp*4]
            mov dword ptr [ecx + 0x23c], eax
    L0040915a:
            xor edx, edx
            inc ebp
            mov dl, byte ptr [ebx + 0x29]
            cmp ebp, edx
            jl L00409108
    L00409164:
            mov byte ptr [edi + 6], 0xff
            mov byte ptr [esi], 0
            pop ebx
            mov dword ptr [edi + 0x14], 0
            xor eax, eax
            pop esi
            pop edi
            pop ebp
            ret
    L00409179:
            movsx eax, byte ptr [edi + 5]
            mov ecx, dword ptr [ebx + 0x34]
            xor edx, edx
            mov dl, byte ptr [ebx + 0x29]
            lea ecx, [ecx + eax*8]
            xor eax, eax
            test edx, edx
            jle L004091a3
            mov esi, dword ptr [ecx + 4]
            mov ecx, esi
    L00409193:
            mov ebp, dword ptr [ecx]
            cmp dword ptr [ebp + 0x20], 0
            jne L004091cf
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00409193
    L004091a3:
            xor esi, esi
    L004091a5:
            mov ecx, esi
            call PHILRemoveObject
            mov dword ptr [esi + 0x1d8], 0
            mov eax, dword ptr [ebx + 0x34]
            movsx edx, byte ptr [edi + 5]
            mov byte ptr [eax + edx*8], 0
    L004091c1:
            pop ebx
            mov dword ptr [edi + 0x14], 0
            pop esi
            pop edi
            xor eax, eax
            pop ebp
            ret
    L004091cf:
            mov esi, dword ptr [esi + eax*4]
            jmp L004091a5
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
