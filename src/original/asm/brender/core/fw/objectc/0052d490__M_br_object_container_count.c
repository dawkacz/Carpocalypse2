/* Original assembly of _M_br_object_container_count. objectc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052d490
br_error C2_NAKED C2_HOOK_CDECL _M_br_object_container_count(br_object_container* self, br_uint_32* pcount, br_token type, const char* pattern, br_token_value* tv) {
    __asm {
            push esi
            push edi
            mov edi, dword ptr [esp + 0xc]
            push edi
            mov eax, dword ptr [edi]
            call dword ptr [eax + 0x44]
            mov esi, eax
            add esp, 4
            test esi, esi
            jne L0052d4ad
            mov eax, 0x1002
            pop edi
            pop esi
            ret
    L0052d4ad:
            mov eax, dword ptr [esp + 0x1c]
            push ebp
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
            test eax, eax
            je L0052d4ca
            mov ecx, dword ptr [edi]
            push eax
            push ebx
            push edi
            call dword ptr [ecx + 0x48]
            add esp, 0xc
            mov ebp, eax
            jmp L0052d4ce
    L0052d4ca:
            mov ebp, dword ptr [esp + 0x24]
    L0052d4ce:
            mov esi, dword ptr [esi]
            mov dword ptr [esp + 0x14], 0
            test esi, esi
            je L0052d532
    L0052d4dc:
            test ebx, ebx
            je L0052d4f0
            mov eax, dword ptr [esi + 8]
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x18]
            add esp, 4
            cmp ebx, eax
            jne L0052d52c
    L0052d4f0:
            mov eax, dword ptr [esi + 8]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x14]
            mov edx, dword ptr [esp + 0x24]
            add esp, 4
            push eax
            push edx
            call BrNamePatternMatch
            add esp, 8
            test eax, eax
            je L0052d52c
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L0052d528
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [edi]
            push ebp
            push ecx
            push edi
            call dword ptr [eax + 0x4c]
            add esp, 0xc
            test eax, eax
            je L0052d52c
    L0052d528:
            inc dword ptr [esp + 0x14]
    L0052d52c:
            mov esi, dword ptr [esi]
            test esi, esi
            jne L0052d4dc
    L0052d532:
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L0052d544
            mov edx, dword ptr [edi]
            push ebp
            push edi
            call dword ptr [edx + 0x50]
            add esp, 8
    L0052d544:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x14]
            pop ebx
            pop ebp
            mov dword ptr [eax], ecx
            pop edi
            xor eax, eax
            pop esi
            ret
    }
}
