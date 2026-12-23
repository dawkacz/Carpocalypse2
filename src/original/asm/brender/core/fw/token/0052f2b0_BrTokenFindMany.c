/* Original assembly of BrTokenFindMany. token.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052f2b0
br_int_32 C2_NAKED C2_HOOK_CDECL BrTokenFindMany(const char* pattern, br_token* tokens, br_int_32 max_tokens) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [fw+0x418]
            xor ebx, ebx
            push edi
            cmp dword ptr [esi], 0
            je L0052f2f2
            mov ebp, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x18]
    L0052f2c9:
            cmp ebx, ebp
            jge L0052f2f2
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esp + 0x14]
            push eax
            push ecx
            call BrNamePatternMatch
            add esp, 8
            test eax, eax
            je L0052f2eb
            mov edx, dword ptr [esi + 0x10]
            mov dword ptr [edi], edx
            add edi, 4
            inc ebx
    L0052f2eb:
            mov esi, dword ptr [esi]
            cmp dword ptr [esi], 0
            jne L0052f2c9
    L0052f2f2:
            pop edi
            pop esi
            mov eax, ebx
            pop ebp
            pop ebx
            ret
    }
}
