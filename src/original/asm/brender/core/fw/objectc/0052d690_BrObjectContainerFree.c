/* Original assembly of BrObjectContainerFree. objectc.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052d690
br_error C2_NAKED C2_HOOK_CDECL BrObjectContainerFree(br_object_container* self, br_token type, const char* pattern, br_token_value* tv) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0x10]
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            mov edi, dword ptr [esp + 0x20]
            mov eax, dword ptr [esi]
            push edi
            push ebx
            lea ecx, [esp + 0x1c]
            push ebp
            push ecx
            push esi
            call dword ptr [eax + 0x68]
            add esp, 0x14
            test eax, eax
            jne L0052d72e
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0052d72c
            lea edx, [eax*4]
            push 0x24
            push edx
            call BrMemAllocate
            add esp, 8
            mov ecx, dword ptr [esi]
            lea edx, [esp + 0x20]
            mov dword ptr [esp + 0x1c], eax
            push edi
            push ebx
            push ebp
            push edx
            mov edx, dword ptr [esp + 0x24]
            push edx
            push eax
            push esi
            call dword ptr [ecx + 0x64]
            mov eax, dword ptr [esp + 0x3c]
            add esp, 0x1c
            xor ebx, ebx
            test eax, eax
            jle L0052d71f
            mov edi, dword ptr [esp + 0x1c]
    L0052d6fc:
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [esi]
            push ecx
            push esi
            call dword ptr [eax + 0x5c]
            mov eax, dword ptr [edi]
            add esp, 8
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x10]
            mov eax, dword ptr [esp + 0x24]
            add esp, 4
            inc ebx
            add edi, 4
            cmp ebx, eax
            jl L0052d6fc
    L0052d71f:
            mov eax, dword ptr [esp + 0x1c]
            push eax
            call BrMemFree
            add esp, 4
    L0052d72c:
            xor eax, eax
    L0052d72e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    }
}
