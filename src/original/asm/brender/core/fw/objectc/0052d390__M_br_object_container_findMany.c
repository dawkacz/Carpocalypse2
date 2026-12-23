/* Original assembly of _M_br_object_container_findMany. objectc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052d390
br_error C2_NAKED C2_HOOK_CDECL _M_br_object_container_findMany(br_object_container* self, br_object** objects, br_int_32 max_objects, br_int_32* num_objects, br_token type, const char* pattern, br_token_value* tv) {
    __asm {
            push ecx
            push esi
            push edi
            mov edi, dword ptr [esp + 0x10]
            mov dword ptr [esp + 8], 0
            push edi
            mov eax, dword ptr [edi]
            call dword ptr [eax + 0x44]
            mov esi, eax
            add esp, 4
            test esi, esi
            jne L0052d3b7
            mov eax, 0x1002
            pop edi
            pop esi
            pop ecx
            ret
    L0052d3b7:
            push ebp
            mov ebp, dword ptr [esp + 0x24]
            push ebx
            mov ebx, dword ptr [esp + 0x30]
            test ebx, ebx
            je L0052d3d4
            mov ecx, dword ptr [edi]
            push ebx
            push ebp
            push edi
            call dword ptr [ecx + 0x48]
            add esp, 0xc
            mov dword ptr [esp + 0x18], eax
    L0052d3d4:
            mov esi, dword ptr [esi]
            test esi, esi
            je L0052d450
            mov ebx, dword ptr [esp + 0x1c]
    L0052d3de:
            test ebp, ebp
            je L0052d3f2
            mov eax, dword ptr [esi + 8]
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x18]
            add esp, 4
            cmp ebp, eax
            jne L0052d446
    L0052d3f2:
            mov eax, dword ptr [esi + 8]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x14]
            mov edx, dword ptr [esp + 0x30]
            add esp, 4
            push eax
            push edx
            call BrNamePatternMatch
            add esp, 8
            test eax, eax
            je L0052d446
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L0052d42e
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edi]
            push ecx
            push edx
            push edi
            call dword ptr [eax + 0x4c]
            add esp, 0xc
            test eax, eax
            je L0052d446
    L0052d42e:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x20]
            cmp eax, ecx
            jge L0052d442
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ebx], ecx
            add ebx, 4
    L0052d442:
            inc dword ptr [esp + 0x10]
    L0052d446:
            mov esi, dword ptr [esi]
            test esi, esi
            jne L0052d3de
            mov ebx, dword ptr [esp + 0x30]
    L0052d450:
            test ebx, ebx
            je L0052d462
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [edi]
            push eax
            push edi
            call dword ptr [edx + 0x50]
            add esp, 8
    L0052d462:
            mov eax, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x24]
            xor edx, edx
            cmp eax, edi
            pop ebx
            setg dl
            dec edx
            pop ebp
            and edx, 0xffffeffc
            mov dword ptr [ecx], eax
            add edx, 0x1004
            pop edi
            mov eax, edx
            pop esi
            pop ecx
            ret
    }
}
