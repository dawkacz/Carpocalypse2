/* Original assembly of MakeCharacterPhysicsForBone. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00408580
C2_NAKED tPhysics_object* C2_HOOK_FASTCALL MakeCharacterPhysicsForBone(tPed_character_instance* pCharacter, int pBone_index, undefined4 pArg3, undefined4 pArg4) {
    __asm {
            mov eax, dword ptr [ecx]
            push esi
            movsx esi, byte ptr [ecx + 6]
            mov eax, dword ptr [eax + 0x28]
            push edi
            push 0
            push 0
            mov edi, dword ptr [eax + 0x34]
            mov eax, dword ptr [eax + 0x30]
            push 0
            lea edi, [edi + esi*8]
            lea esi, [edx*4]
            movsx edx, byte ptr [ecx + 4]
            mov edx, dword ptr [eax + edx*8 + 4]
            mov eax, dword ptr [edx + esi]
            mov edx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [eax + 0x18]
            push 3
            add edx, 0x34
            push 0
            push edx
            push eax
            mov eax, dword ptr [edi + 4]
            mov edx, dword ptr [eax + esi]
            call MakeCharacterPhysics
            test eax, eax
            je L004085dc
            mov ecx, dword ptr [edi + 4]
            mov eax, dword ptr [ecx + esi]
            pop edi
            pop esi
            ret 8
    L004085dc:
            pop edi
            xor eax, eax
            pop esi
            ret 8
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
