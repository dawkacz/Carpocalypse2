/* Original assembly of BrTokenFindType. token.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052f300
br_token C2_NAKED C2_HOOK_CDECL BrTokenFindType(br_token* ptype, const char* base, br_token* types, br_int_32 ntypes) {
    __asm {
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            push esi
            push edi
            push ebp
            call BrStrLen
            mov esi, dword ptr [fw+0x418]
            mov dword ptr [esp + 0x1c], eax
            add esp, 4
            cmp dword ptr [esi], 0
            je L0052f383
            mov edi, dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
    L0052f328:
            mov eax, dword ptr [esi + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            cmp ecx, eax
            jne L0052f35c
            push eax
            mov eax, dword ptr [esi + 8]
            push ebp
            push eax
            call BrStrNICmp
            add esp, 0xc
            test eax, eax
            jne L0052f35c
            xor ecx, ecx
            test edi, edi
            jle L0052f35c
            mov edx, dword ptr [esi + 0xc]
            mov eax, ebx
    L0052f350:
            cmp edx, dword ptr [eax]
            je L0052f36c
            inc ecx
            add eax, 4
            cmp ecx, edi
            jl L0052f350
    L0052f35c:
            mov esi, dword ptr [esi]
            cmp dword ptr [esi], 0
            jne L0052f328
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L0052f36c:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0052f379
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax], ecx
    L0052f379:
            mov eax, dword ptr [esi + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x10
    L0052f383:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 0x10
    }
}
