/* Original assembly of BrParseVectorFloat. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052fc90
br_int_32 C2_NAKED C2_HOOK_CDECL BrParseVectorFloat(br_lexer* l, br_float* v, br_int_32 max) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            cmp dword ptr [esi + 4], 0x5b
            je L0052fcab
            push 0x5b
            push esi
            call BrLexerTokenError
            add esp, 8
            jmp L0052fcaf
    L0052fcab:
            push esi
            call dword ptr [esi + 0x18]
    L0052fcaf:
            mov eax, dword ptr [esp + 0x1c]
            xor ebp, ebp
            test eax, eax
            jle L0052fd59
            mov ebx, dword ptr [esp + 0x18]
    L0052fcc1:
            mov eax, dword ptr [esi + 4]
            xor edi, edi
            cmp eax, 0x2b
            jne L0052fccf
            push esi
            call dword ptr [esi + 0x18]
    L0052fccf:
            cmp dword ptr [esi + 4], 0x2d
            jne L0052fcde
            push esi
            mov edi, 1
            call dword ptr [esi + 0x18]
    L0052fcde:
            mov eax, dword ptr [esi + 4]
            cmp eax, 5
            jne L0052fcf7
            fld dword ptr [esi + 8]
            fstp dword ptr [esp + 0x14]
            push esi
            call dword ptr [esi + 0x18]
            fld dword ptr [esp + 0x14]
            jmp L0052fd23
    L0052fcf7:
            cmp eax, 4
            jne L0052fd0d
            fild dword ptr [esi + 8]
            push esi
            fstp dword ptr [esp + 0x18]
            call dword ptr [esi + 0x18]
            fld dword ptr [esp + 0x14]
            jmp L0052fd23
    L0052fd0d:
            push offset gMatchFloat_0066c808
            push esi
            call dword ptr [esi + 0x2c]
            add esp, 8
            push esi
            call dword ptr [esi + 0x18]
            fld dword ptr [gMatchData_0058b87c]
    L0052fd23:
            test edi, edi
            je L0052fd29
            fchs
    L0052fd29:
            _emit 0xd9
        _emit 0x1b
            mov eax, dword ptr [esi + 4]
            add ebx, 4
            cmp eax, 0x5d
            je L0052fd59
            cmp eax, 0x2c
            je L0052fd48
            push 0x2c
            push esi
            call BrLexerTokenError
            add esp, 8
            jmp L0052fd4c
    L0052fd48:
            push esi
            call dword ptr [esi + 0x18]
    L0052fd4c:
            mov eax, dword ptr [esp + 0x1c]
            inc ebp
            cmp ebp, eax
            jl L0052fcc1
    L0052fd59:
            cmp dword ptr [esi + 4], 0x5d
            je L0052fd72
            push 0x5d
            push esi
            call BrLexerTokenError
            add esp, 8
            lea eax, [ebp + 1]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0052fd72:
            push esi
            call dword ptr [esi + 0x18]
            pop edi
            lea eax, [ebp + 1]
            pop esi
            pop ebp
            pop ebx
            ret
            nop
            nop
    }
}
