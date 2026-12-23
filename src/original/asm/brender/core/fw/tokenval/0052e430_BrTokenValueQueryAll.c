/* Original assembly of BrTokenValueQueryAll. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052e430
br_error C2_NAKED C2_HOOK_CDECL BrTokenValueQueryAll(br_token_value* buffer, br_size_t buffer_size, void* block, br_tv_template* template) {
    __asm {
            push ecx
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            mov eax, dword ptr [ebx + 0x18]
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x18], ebp
            jne L0052e471
            mov eax, dword ptr [ebx]
            mov esi, dword ptr [ebx + 4]
            xor edi, edi
            test eax, eax
            jle L0052e471
    L0052e453:
            mov eax, dword ptr [esi + 4]
            test eax, eax
            je L0052e467
            push 0
            push eax
            call BrTokenCreate
            add esp, 8
            mov dword ptr [esi], eax
    L0052e467:
            mov eax, dword ptr [ebx]
            add esi, 0x18
            inc edi
            cmp edi, eax
            jl L0052e453
    L0052e471:
            mov edx, dword ptr [ebx]
            mov esi, dword ptr [ebx + 4]
            test edx, edx
            mov edi, 1
            mov eax, esi
            jle L0052e495
            mov ecx, edx
    L0052e483:
            cmp dword ptr [eax], 0
            je L0052e48f
            test byte ptr [eax + 0xc], 4
            je L0052e48f
            inc edi
    L0052e48f:
            add eax, 0x18
            dec ecx
            jne L0052e483
    L0052e495:
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [edi*8]
            add ebp, ecx
            cmp eax, ecx
            mov dword ptr [esp + 0x10], ebp
            jae L0052e4b5
            mov eax, 0x1004
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0052e4b5:
            sub eax, ecx
            xor edi, edi
            test edx, edx
            mov dword ptr [esp + 0x24], eax
            jle L0052e4fc
            mov ebp, dword ptr [esp + 0x20]
    L0052e4c5:
            mov eax, dword ptr [esi]
            test eax, eax
            je L0052e4f2
            test byte ptr [esi + 0xc], 4
            je L0052e4f2
            mov ecx, dword ptr [esp + 0x18]
            push esi
            lea edx, [esp + 0x28]
            push ebp
            mov dword ptr [ecx], eax
            lea eax, [esp + 0x18]
            push edx
            push eax
            push ecx
            call ValueQuery
            test eax, eax
            jne L0052e508
            add dword ptr [esp + 0x18], 8
    L0052e4f2:
            mov eax, dword ptr [ebx]
            add esi, 0x18
            inc edi
            cmp edi, eax
            jl L0052e4c5
    L0052e4fc:
            mov ecx, dword ptr [esp + 0x18]
            xor eax, eax
            mov dword ptr [ecx], 0
    L0052e508:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
