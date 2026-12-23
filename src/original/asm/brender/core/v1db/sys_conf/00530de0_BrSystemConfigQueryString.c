/* Original assembly of BrSystemConfigQueryString. sys_conf.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00530de0
br_error C2_NAKED C2_HOOK_CDECL BrSystemConfigQueryString(br_token t, char* string, int max_size) {
    __asm {
            mov eax, dword ptr [valid_system_config_tokens]
            mov ecx, dword ptr [esp + 4]
            xor edx, edx
            push esi
            test eax, eax
            je L00530e0a
            mov eax, offset valid_system_config_tokens
    L00530df5:
            mov esi, dword ptr [eax]
            add eax, 4
            cmp ecx, esi
            je L00530e05
            cmp dword ptr [eax], 0
            jne L00530df5
            jmp L00530e0a
    L00530e05:
            mov edx, 1
    L00530e0a:
            test edx, edx
            jne L00530e22
            push offset gMatchFloat_0066cabc
            call BrFailure
            add esp, 4
            mov eax, 0x1002
            pop esi
            ret
    L00530e22:
            lea eax, [esp + 8]
            push eax
            push ecx
            mov ecx, dword ptr [fw+0x468]
            push ecx
            call BrAssociativeArrayQuery
            mov esi, eax
            test esi, esi
            jne L00530e64
            mov eax, dword ptr [esp + 8]
            test eax, eax
            je L00530e59
            mov edx, dword ptr [esp + 0x10]
            push edx
            push eax
            mov eax, dword ptr [esp + 0x14]
            push eax
            call BrStrNCpy
            add esp, 0xc
            mov eax, esi
            pop esi
            ret
    L00530e59:
            mov ecx, dword ptr [esp + 0xc]
            mov eax, esi
            mov byte ptr [ecx], 0
            pop esi
            ret
    L00530e64:
            mov edx, dword ptr [esp + 0xc]
            mov eax, esi
            pop esi
            mov byte ptr [edx], 0
            ret
            nop
    }
}
