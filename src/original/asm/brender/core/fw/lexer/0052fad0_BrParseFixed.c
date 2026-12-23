/* Original assembly of BrParseFixed. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052fad0
br_fixed_ls C2_NAKED C2_HOOK_CDECL BrParseFixed(br_lexer* l) {
    __asm {
            push ebx
            push esi
            mov esi, dword ptr [esp + 0xc]
            xor ebx, ebx
            push edi
            cmp dword ptr [esi + 4], 0x2b
            jne L0052fae3
            push esi
            call dword ptr [esi + 0x18]
    L0052fae3:
            cmp dword ptr [esi + 4], 0x2d
            jne L0052faf2
            push esi
            mov ebx, 1
            call dword ptr [esi + 0x18]
    L0052faf2:
            mov eax, dword ptr [esi + 4]
            cmp eax, 5
            jne L0052fb10
            fld dword ptr [esi + 8]
            fmul dword ptr [gMatchFloat_0058b878]
            call _ftol
            push esi
            mov edi, eax
            call dword ptr [esi + 0x18]
            jmp L0052fb33
    L0052fb10:
            cmp eax, 4
            jne L0052fb21
            mov edi, dword ptr [esi + 8]
            push esi
            shl edi, 0x10
            call dword ptr [esi + 0x18]
            jmp L0052fb33
    L0052fb21:
            push offset gMatchFloat_0066c7f4
            push esi
            call dword ptr [esi + 0x2c]
            add esp, 8
            push esi
            call dword ptr [esi + 0x18]
            xor edi, edi
    L0052fb33:
            test ebx, ebx
            mov eax, edi
            je L0052fb3b
            neg eax
    L0052fb3b:
            pop edi
            pop esi
            pop ebx
            ret
            nop
    }
}
