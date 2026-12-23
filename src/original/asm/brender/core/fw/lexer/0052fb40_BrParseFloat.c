/* Original assembly of BrParseFloat. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052fb40
br_float C2_NAKED C2_HOOK_CDECL BrParseFloat(br_lexer* l) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            push edi
            xor edi, edi
            cmp dword ptr [esi + 4], 0x2b
            jne L0052fb52
            push esi
            call dword ptr [esi + 0x18]
    L0052fb52:
            cmp dword ptr [esi + 4], 0x2d
            jne L0052fb61
            push esi
            mov edi, 1
            call dword ptr [esi + 0x18]
    L0052fb61:
            mov eax, dword ptr [esi + 4]
            cmp eax, 5
            jne L0052fb7a
            fld dword ptr [esi + 8]
            fstp dword ptr [esp + 0xc]
            push esi
            call dword ptr [esi + 0x18]
            fld dword ptr [esp + 0xc]
            jmp L0052fba6
    L0052fb7a:
            cmp eax, 4
            jne L0052fb90
            fild dword ptr [esi + 8]
            push esi
            fstp dword ptr [esp + 0x10]
            call dword ptr [esi + 0x18]
            fld dword ptr [esp + 0xc]
            jmp L0052fba6
    L0052fb90:
            push offset gMatchFloat_0066c808
            push esi
            call dword ptr [esi + 0x2c]
            add esp, 8
            push esi
            call dword ptr [esi + 0x18]
            fld dword ptr [gMatchData_0058b87c]
    L0052fba6:
            test edi, edi
            je L0052fbac
            fchs
    L0052fbac:
            pop edi
            pop esi
            ret
            nop
    }
}
