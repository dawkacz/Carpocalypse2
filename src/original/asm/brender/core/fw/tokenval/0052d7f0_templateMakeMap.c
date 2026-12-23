/* Original assembly of templateMakeMap. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052d7f0
void C2_NAKED C2_HOOK_STDCALL templateMakeMap(br_tv_template* template) {
    __asm {
            push ebx
            push esi
            mov esi, dword ptr [esp + 0xc]
            push edi
            mov eax, dword ptr [esi + 0x18]
            test eax, eax
            jne L0052d827
            mov eax, dword ptr [esi]
            mov edi, dword ptr [esi + 4]
            xor ebx, ebx
            test eax, eax
            jle L0052d827
    L0052d809:
            mov eax, dword ptr [edi + 4]
            test eax, eax
            je L0052d81d
            push 0
            push eax
            call BrTokenCreate
            add esp, 8
            mov dword ptr [edi], eax
    L0052d81d:
            mov eax, dword ptr [esi]
            add edi, 0x18
            inc ebx
            cmp ebx, eax
            jl L0052d809
    L0052d827:
            mov eax, dword ptr [esi + 4]
            mov edx, eax
            mov edi, dword ptr [eax]
            mov eax, dword ptr [esi]
            test eax, eax
            mov ecx, edi
            jle L0052d850
            mov ebx, eax
    L0052d838:
            mov eax, dword ptr [edx]
            test eax, eax
            je L0052d84a
            cmp eax, ecx
            jge L0052d844
            mov ecx, eax
    L0052d844:
            cmp eax, edi
            jle L0052d84a
            mov edi, eax
    L0052d84a:
            add edx, 0x18
            dec ebx
            jne L0052d838
    L0052d850:
            mov edx, dword ptr [esi + 0x1c]
            sub edi, ecx
            inc edi
            mov dword ptr [esi + 8], ecx
            push 0x21
            mov dword ptr [esi + 0xc], edi
            lea ecx, [edi*8]
            push ecx
            push edx
            call BrResAllocate
            mov dword ptr [esi + 0x10], eax
            lea eax, [eax + edi*4]
            mov dword ptr [esi + 0x14], eax
            add esp, 0xc
            xor eax, eax
            test edi, edi
            jle L0052d899
    L0052d87e:
            mov ecx, dword ptr [esi + 0x10]
            inc eax
            cmp eax, edi
            mov dword ptr [ecx + eax*4 - 4], 0
            mov edx, dword ptr [esi + 0x14]
            mov dword ptr [edx + eax*4 - 4], 0
            jl L0052d87e
    L0052d899:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 4]
            xor edx, edx
            test eax, eax
            jle L0052d8d0
            mov bl, 1
    L0052d8a6:
            mov eax, dword ptr [ecx]
            test eax, eax
            je L0052d8c6
            sub eax, dword ptr [esi + 8]
            test byte ptr [ecx + 0xc], bl
            je L0052d8ba
            mov edi, dword ptr [esi + 0x10]
            mov dword ptr [edi + eax*4], ecx
    L0052d8ba:
            test byte ptr [ecx + 0xc], 2
            je L0052d8c6
            mov edi, dword ptr [esi + 0x14]
            mov dword ptr [edi + eax*4], ecx
    L0052d8c6:
            mov eax, dword ptr [esi]
            add ecx, 0x18
            inc edx
            cmp edx, eax
            jl L0052d8a6
    L0052d8d0:
            pop edi
            pop esi
            pop ebx
            ret 4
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
