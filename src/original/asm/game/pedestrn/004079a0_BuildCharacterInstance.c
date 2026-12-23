/* Original assembly of BuildCharacterInstance. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004079a0
C2_NAKED tPed_character_instance* C2_HOOK_FASTCALL BuildCharacterInstance(const char* pGroup_name, br_matrix34* pMat34) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            push 0x9b
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x18], ecx
            push 0xec
            call BrMemAllocate
            mov ebp, eax
            xor ebx, ebx
            add esp, 8
            cmp ebp, ebx
            jne L004079d7
            push ebx
            push 0x87
            call FatalError
            add esp, 8
    L004079d7:
            mov dword ptr [esp + 0x10], ebx
            mov esi, offset gPed_personalities
    L004079e0:
            mov edi, dword ptr [esi]
            cmp edi, ebx
            je L00407a17
            mov eax, dword ptr [esp + 0x14]
    L004079ea:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [edi]
            jne L00407a0e
            cmp cl, bl
            je L00407a0a
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [edi + 1]
            jne L00407a0e
            add eax, 2
            add edi, 2
            cmp cl, bl
            jne L004079ea
    L00407a0a:
            xor eax, eax
            jmp L00407a13
    L00407a0e:
            sbb eax, eax
            sbb eax, -1
    L00407a13:
            cmp eax, ebx
            je L00407a89
    L00407a17:
            mov edx, dword ptr [esp + 0x10]
            add esi, 4
            inc edx
            cmp esi, offset gPed_sin_table
            mov dword ptr [esp + 0x10], edx
            jl L004079e0
            mov ecx, dword ptr [esp + 0x14]
            call ReadPersonality
    L00407a34:
            mov esi, dword ptr [esp + 0x18]
            lea edi, [ebp + 0x2c]
            mov ecx, 0xc
            mov dword ptr [ebp], eax
            mov byte ptr [ebp + 4], 0xff
            mov byte ptr [ebp + 7], 0xff
            mov byte ptr [ebp + 6], 0xff
            mov dword ptr [ebp + 0x28], ebx
            rep movsd
            lea ecx, [ebp + 0x5c]
            mov byte ptr [ebp + 8], 0xff
            push ecx
            mov byte ptr [ebp + 9], bl
            mov byte ptr [ebp + 0xa], bl
            mov dword ptr [ebp + 0x14], ebx
            mov dword ptr [ebp + 0xc], ebx
            call BrMatrix34Identity
            add esp, 4
            lea edx, [ebp + 0x8c]
            push edx
            call BrMatrix34Identity
            add esp, 4
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L00407a89:
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax*4 + gPed_personalities]
            jmp L00407a34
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
