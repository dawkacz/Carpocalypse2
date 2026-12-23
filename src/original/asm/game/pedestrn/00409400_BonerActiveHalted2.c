/* Original assembly of BonerActiveHalted2. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00409400
int C2_NAKED C2_HOOK_FASTCALL BonerActiveHalted2(tPed_character_instance* pCharacter, undefined4 pArg2) {
    __asm {
            sub esp, 0x30
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            test byte ptr [esi + 0x14], 1
            mov eax, dword ptr [esi]
            lea ebp, [eax + 0x28]
            je L00409424
            mov ecx, dword ptr [ebp]
            movsx eax, byte ptr [esi + 5]
            mov edx, dword ptr [ecx + 0x38]
            mov edi, dword ptr [edx + eax*8 + 4]
            jmp L00409457
    L00409424:
            mov ecx, dword ptr [ebp]
            movsx eax, byte ptr [esi + 5]
            mov edx, dword ptr [ecx + 0x34]
            lea edi, [edx + eax*8]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x29]
            xor eax, eax
            test edx, edx
            jle L00409455
            mov edi, dword ptr [edi + 4]
            mov ecx, edi
    L00409441:
            mov ebx, dword ptr [ecx]
            cmp dword ptr [ebx + 0x20], 0
            jne L00409565
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00409441
    L00409455:
            xor edi, edi
    L00409457:
            mov cl, byte ptr [esi + 4]
            mov eax, dword ptr [ebp]
            xor ebx, ebx
            cmp cl, bl
            jge L00409468
            lea ebp, [esi + 0x2c]
            jmp L00409481
    L00409468:
            mov ebp, dword ptr [esi + 0xe8]
            cmp ebp, ebx
            jne L00409481
            mov edx, dword ptr [eax + 0x30]
            movsx ecx, cl
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov ebp, dword ptr [ecx]
            add ebp, 0x2c
    L00409481:
            movsx edx, byte ptr [esi + 7]
            mov eax, dword ptr [eax + 0x40]
            mov ecx, dword ptr [eax + edx*8 + 4]
            movsx eax, word ptr [esi + 0x1c]
            mov ecx, dword ptr [ecx + 0x4c]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            lea edx, [ecx + eax*4]
            lea eax, [esp + 0x10]
            push edx
            push eax
            call BrMatrix34LPInverse
            add esp, 8
            lea ecx, [esp + 0x10]
            lea edx, [esi + 0x8c]
            push ebp
            push ecx
            push edx
            call BrMatrix34Mul
            add esp, 0xc
            mov edx, 3
            mov ecx, esi
            mov dword ptr [esi + 0xb0], ebx
            push ebx
            mov dword ptr [esi + 0xb4], ebx
            mov dword ptr [esi + 0xb8], ebx
            call SetCharacterBonePositions
            mov edx, dword ptr [esi + 0x14]
            and edx, 0xfffffffb
            mov dword ptr [esi + 0x14], edx
            mov eax, dword ptr [gPed_67697c]
            mov eax, dword ptr [eax + 4]
            cmp eax, ebx
            je L0040950f
            mov edx, edi
            mov ecx, esi
            call eax
            test eax, eax
            jne L0040950f
            mov eax, dword ptr [esi + 0x14]
            or al, 4
            mov dword ptr [esi + 0x14], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L0040950f:
            mov ecx, dword ptr [edi + 0x68]
            mov byte ptr [edi + 0xec], 1
            mov dword ptr [esi + 0xd8], ecx
            mov edx, dword ptr [edi + 0x6c]
            mov dword ptr [esi + 0xdc], edx
            mov eax, dword ptr [edi + 0x70]
            push 1
            push 3
            push edi
            mov dword ptr [esi + 0xe0], eax
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 4
            push edi
            call PHILSetObjectProperty
            add esp, 0xc
            push 1
            push 5
            push edi
            call PHILSetObjectProperty
            add esp, 0xc
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00409565:
            mov edi, dword ptr [edi + eax*4]
            jmp L00409457
            nop
            nop
            nop
    }
}
