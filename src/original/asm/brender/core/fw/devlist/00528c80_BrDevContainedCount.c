/* Original assembly of BrDevContainedCount. devlist.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00528c80
br_error C2_NAKED C2_HOOK_CDECL BrDevContainedCount(br_int_32* pcount, br_token type, const char* pattern, br_token_value* tv) {
    __asm {
            sub esp, 0x108
            mov eax, dword ptr [fw+0x46c]
            push ebx
            push ebp
            push esi
            xor esi, esi
            push edi
            cmp eax, esi
            mov dword ptr [esp + 0x10], esi
            jne L00528ccf
            lea eax, [esp + 0x18]
            push 0x100
            push eax
            push 0x1a4
            call BrSystemConfigQueryString
            mov al, byte ptr [esp + 0x24]
            add esp, 0xc
            test al, al
            je L00528cc5
            lea ecx, [esp + 0x18]
            push ecx
            call BrDevAddConfig
            add esp, 4
    L00528cc5:
            mov dword ptr [fw+0x46c], 1
    L00528ccf:
            cmp dword ptr [fw+0x464], esi
            jle L00528d26
            mov edi, dword ptr [esp + 0x128]
            mov ebx, dword ptr [esp + 0x124]
            mov ebp, dword ptr [esp + 0x120]
    L00528cec:
            mov edx, dword ptr [fw+0x460]
            mov eax, dword ptr [edx + esi*8]
            test eax, eax
            je L00528d1c
            mov ecx, dword ptr [eax]
            push edi
            push ebx
            lea edx, [esp + 0x1c]
            push ebp
            push edx
            push eax
            call dword ptr [ecx + 0x68]
            add esp, 0x14
            test eax, eax
            jne L00528d39
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x10]
            add ecx, eax
            mov dword ptr [esp + 0x10], ecx
    L00528d1c:
            mov eax, dword ptr [fw+0x464]
            inc esi
            cmp esi, eax
            jl L00528cec
    L00528d26:
            mov eax, dword ptr [esp + 0x11c]
            test eax, eax
            je L00528d37
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [eax], ecx
    L00528d37:
            xor eax, eax
    L00528d39:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x108
            ret
    }
}
