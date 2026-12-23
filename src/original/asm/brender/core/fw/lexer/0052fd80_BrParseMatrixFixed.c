/* Original assembly of BrParseMatrixFixed. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052fd80
br_int_32 C2_NAKED C2_HOOK_CDECL BrParseMatrixFixed(br_lexer* l, br_fixed_ls* m, br_int_32 width, br_int_32 max_h) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            push edi
            cmp dword ptr [esi + 4], 0x5b
            je L0052fd9b
            push 0x5b
            push esi
            call BrLexerTokenError
            add esp, 8
            jmp L0052fd9f
    L0052fd9b:
            push esi
            call dword ptr [esi + 0x18]
    L0052fd9f:
            mov eax, dword ptr [esp + 0x20]
            xor ebp, ebp
            test eax, eax
            jle L0052fde6
            mov ebx, dword ptr [esp + 0x1c]
            mov edi, dword ptr [esp + 0x18]
    L0052fdb1:
            push ebx
            push edi
            push esi
            call BrParseVectorFixed
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            cmp eax, 0x5d
            je L0052fde6
            cmp eax, 0x2c
            je L0052fdd6
            push 0x2c
            push esi
            call BrLexerTokenError
            add esp, 8
            jmp L0052fdda
    L0052fdd6:
            push esi
            call dword ptr [esi + 0x18]
    L0052fdda:
            mov eax, dword ptr [esp + 0x20]
            inc ebp
            cmp ebp, eax
            lea edi, [edi + ebx*4]
            jl L0052fdb1
    L0052fde6:
            cmp dword ptr [esi + 4], 0x5d
            je L0052fdfe
            push 0x5d
            push esi
            call BrLexerTokenError
            add esp, 8
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0052fdfe:
            push esi
            call dword ptr [esi + 0x18]
            pop edi
            mov eax, ebp
            pop esi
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
    }
}
