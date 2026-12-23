/* Original assembly of BrSystemConfigSetString. sys_conf.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00530d80
br_error C2_NAKED C2_HOOK_CDECL BrSystemConfigSetString(br_token t, const char* string) {
    __asm {
            mov eax, dword ptr [valid_system_config_tokens]
            mov ecx, dword ptr [esp + 4]
            xor edx, edx
            push esi
            test eax, eax
            je L00530daa
            mov eax, offset valid_system_config_tokens
    L00530d95:
            mov esi, dword ptr [eax]
            add eax, 4
            cmp ecx, esi
            je L00530da5
            cmp dword ptr [eax], 0
            jne L00530d95
            jmp L00530daa
    L00530da5:
            mov edx, 1
    L00530daa:
            test edx, edx
            jne L00530dc2
            push offset gMatchFloat_0066ca90
            call BrFailure
            add esp, 4
            mov eax, 0x1002
            pop esi
            ret
    L00530dc2:
            mov eax, dword ptr [esp + 0xc]
            push eax
            push ecx
            mov ecx, dword ptr [fw+0x468]
            push ecx
            call BrAssociativeArraySetEntry
            pop esi
            ret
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
