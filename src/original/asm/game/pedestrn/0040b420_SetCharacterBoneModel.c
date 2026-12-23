/* Original assembly of SetCharacterBoneModel. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040b420
int C2_NAKED C2_HOOK_FASTCALL SetCharacterBoneModel(tPed_character_instance* pCharacter, int pBone_index, int pModel_index, int pModel_set) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            push esi
            cmp ebp, 4
            push edi
            jge L0040b4f0
            mov esi, dword ptr [ecx]
            xor eax, eax
            mov edi, dword ptr [esi + 0x28]
            mov al, byte ptr [edi + 0x29]
            cmp edx, eax
            jge L0040b4f0
            test edx, edx
            jl L0040b4f0
            mov bl, byte ptr [ecx + 4]
            test bl, bl
            jl L0040b4f0
            test ebp, ebp
            jge L0040b4b0
            mov edi, dword ptr [edi + 0x30]
            mov esi, dword ptr [esi + 0x2c]
            movsx eax, bl
            mov eax, dword ptr [edi + eax*8 + 4]
            mov edi, dword ptr [eax + edx*4]
            lea edx, [edx + edx*2]
            xor eax, eax
            mov ebx, dword ptr [edi + 0x18]
            lea ebp, [edx + edx*4]
            movsx edx, byte ptr [ecx + 0xa]
            add edx, ebp
            lea edx, [esi + edx*4]
    L0040b47e:
            cmp dword ptr [edx], ebx
            je L0040b48b
            inc eax
            add edx, 8
            cmp eax, 4
            jl L0040b47e
    L0040b48b:
            cmp eax, 4
            jne L0040b492
            xor eax, eax
    L0040b492:
            mov edx, dword ptr [esp + 0x18]
            lea eax, [edx + eax*2]
            add eax, ebp
            mov eax, dword ptr [esi + eax*4]
            mov dword ptr [edi + 0x18], eax
            mov byte ptr [ecx + 0xa], dl
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L0040b4b0:
            mov al, byte ptr [esp + 0x18]
            mov byte ptr [ecx + 0xa], al
            lea eax, [edx + edx*2]
            lea ecx, [eax + eax*4]
            lea eax, [ecx + ebp*2]
            movsx ecx, byte ptr [esp + 0x18]
            add eax, ecx
            mov ecx, dword ptr [esi + 0x2c]
            mov eax, dword ptr [ecx + eax*4]
            test eax, eax
            je L0040b4f0
            mov ecx, dword ptr [esi + 0x28]
            movsx esi, bl
            mov ecx, dword ptr [ecx + 0x30]
            mov ecx, dword ptr [ecx + esi*8 + 4]
            mov edx, dword ptr [ecx + edx*4]
            mov dword ptr [edx + 0x18], eax
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L0040b4f0:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
