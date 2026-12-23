/* Original assembly of BrParseInteger. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052fbb0
br_int_32 C2_NAKED C2_HOOK_CDECL BrParseInteger(br_lexer* l) {
    __asm {
            push ebx
            push esi
            mov esi, dword ptr [esp + 0xc]
            xor ebx, ebx
            push edi
            cmp dword ptr [esi + 4], 0x2b
            jne L0052fbc3
            push esi
            call dword ptr [esi + 0x18]
    L0052fbc3:
            cmp dword ptr [esi + 4], 0x2d
            jne L0052fbd2
            push esi
            mov ebx, 1
            call dword ptr [esi + 0x18]
    L0052fbd2:
            cmp dword ptr [esi + 4], 4
            jne L0052fbe1
            mov edi, dword ptr [esi + 8]
            push esi
            call dword ptr [esi + 0x18]
            jmp L0052fbf3
    L0052fbe1:
            push offset gMatchFloat_0066c81c
            push esi
            call dword ptr [esi + 0x2c]
            add esp, 8
            push esi
            call dword ptr [esi + 0x18]
            xor edi, edi
    L0052fbf3:
            test ebx, ebx
            mov eax, edi
            je L0052fbfb
            neg eax
    L0052fbfb:
            pop edi
            pop esi
            pop ebx
            ret
            nop
    }
}
