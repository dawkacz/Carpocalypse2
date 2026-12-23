/* Original assembly of GetFiveScalars. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00490350
void C2_NAKED C2_HOOK_FASTCALL GetFiveScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2, br_scalar* pS3, br_scalar* pS4, br_scalar* pS5) {
    __asm {
            sub esp, 0x114
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            call PossibleService
            lea edx, [esp + 0x1c]
            mov ecx, edi
            call GetALineWithNoPossibleService
            lea eax, [esp + 0x1c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            lea ecx, [esp + 0x18]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0x10]
            push edx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [esp + 8]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea edx, [esp + 0xc]
            push edx
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            push 0x58f41c
            push 0
            call strtok
            add esp, 8
            lea ecx, [esp + 0x14]
            push ecx
            push 0x65718c
            push eax
            call sscanf
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x12c]
            fld dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x130]
            mov dword ptr [esi], edx
            _emit 0xd9
        _emit 0x18
            fld dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x134]
            mov eax, dword ptr [esp + 0x138]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [esp + 0x18]
            add esp, 0xc
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [esp + 0x14]
            pop edi
            pop esi
            _emit 0xd9
        _emit 0x18
            add esp, 0x114
            ret 0x10
            nop
            nop
    }
}
