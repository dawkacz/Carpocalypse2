/* Original assembly of BrParseVectorFixed. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052fc00
br_int_32 C2_NAKED C2_HOOK_CDECL BrParseVectorFixed(br_lexer* l, br_fixed_ls* v, br_int_32 max) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            cmp dword ptr [esi + 4], 0x5b
            je L0052fc1b
            push 0x5b
            push esi
            call BrLexerTokenError
            add esp, 8
            jmp L0052fc1f
    L0052fc1b:
            push esi
            call dword ptr [esi + 0x18]
    L0052fc1f:
            mov ebp, dword ptr [esp + 0x1c]
            xor ebx, ebx
            test ebp, ebp
            jle L0052fc5e
            mov edi, dword ptr [esp + 0x18]
    L0052fc2d:
            push esi
            call BrParseFixed
            mov dword ptr [edi], eax
            mov eax, dword ptr [esi + 4]
            add esp, 4
            add edi, 4
            cmp eax, 0x5d
            je L0052fc5e
            cmp eax, 0x2c
            je L0052fc55
            push 0x2c
            push esi
            call BrLexerTokenError
            add esp, 8
            jmp L0052fc59
    L0052fc55:
            push esi
            call dword ptr [esi + 0x18]
    L0052fc59:
            inc ebx
            cmp ebx, ebp
            jl L0052fc2d
    L0052fc5e:
            cmp dword ptr [esi + 4], 0x5d
            je L0052fc77
            push 0x5d
            push esi
            call BrLexerTokenError
            add esp, 8
            lea eax, [ebx + 1]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0052fc77:
            push esi
            call dword ptr [esi + 0x18]
            pop edi
            pop esi
            lea eax, [ebx + 1]
            pop ebp
            pop ebx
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
            nop
            nop
            nop
    }
}
