/* Original assembly of BrLexerTokenError. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052f960
void C2_NAKED C2_HOOK_CDECL BrLexerTokenError(br_lexer* l, br_lexer_token_id t) {
    __asm {
            sub esp, 0x100
            push esi
            mov esi, dword ptr [esp + 0x108]
            push edi
            mov edi, dword ptr [esp + 0x110]
            cmp dword ptr [esi + 4], 1
            je L0052fa50
            cmp edi, 5
            ja L0052f9c7
            jmp dword ptr [edi*4 + 0x52fa70]
            push offset gMatchFloat_0066c724
            jmp L0052fa49
            mov eax, dword ptr [esi + 8]
            push eax
            jmp L0052fa49
            push offset gMatchFloat_0066c73c
            jmp L0052fa49
            push offset gMatchFloat_0066c754
            jmp L0052fa49
            push offset gMatchFloat_0066c768
            jmp L0052fa49
            push offset gMatchFloat_0066c77c
            jmp L0052fa49
    L0052f9c7:
            cmp edi, 0x80
            jl L0052fa0e
            mov edx, dword ptr [esi + 0x10]
            xor eax, eax
            test edx, edx
            jle L0052f9ea
            mov ecx, dword ptr [esi + 0xc]
            add ecx, 4
    L0052f9de:
            cmp dword ptr [ecx], edi
            je L0052f9ea
            inc eax
            add ecx, 8
            cmp eax, edx
            jl L0052f9de
    L0052f9ea:
            cmp eax, edx
            jge L0052f9fc
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [ecx + eax*8]
            push edx
            push offset gMatchString_0066c794
            jmp L0052fa32
    L0052f9fc:
            push edi
            push offset gMatchFloat_0066c7a4
            lea ecx, [esp + 0x10]
            push 0x100
            push ecx
            jmp L0052fa3c
    L0052fa0e:
            push edi
            call BrIsPrint
            add esp, 4
            test eax, eax
            push edi
            je L0052fa2d
            push offset gMatchString_0066c7c0
            lea edx, [esp + 0x10]
            push 0x100
            push edx
            jmp L0052fa3c
    L0052fa2d:
            push offset gMatchFloat_0066c7d0
    L0052fa32:
            lea eax, [esp + 0x10]
            push 0x100
            push eax
    L0052fa3c:
            call BrSprintfN
            add esp, 0x10
            lea ecx, [esp + 8]
            push ecx
    L0052fa49:
            push esi
            call dword ptr [esi + 0x2c]
            add esp, 8
    L0052fa50:
            mov eax, dword ptr [esi + 4]
            cmp eax, edi
            je L0052fa66
    L0052fa57:
            test eax, eax
            je L0052fa66
            push esi
            call dword ptr [esi + 0x18]
            mov eax, dword ptr [esi + 4]
            cmp eax, edi
            jne L0052fa57
    L0052fa66:
            pop edi
            pop esi
            add esp, 0x100
            ret
    }
}
