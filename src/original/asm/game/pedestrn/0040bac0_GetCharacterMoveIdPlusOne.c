/* Original assembly of GetCharacterMoveIdPlusOne. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040bac0
int C2_NAKED C2_HOOK_FASTCALL GetCharacterMoveIdPlusOne(tPed_character_instance* pCharacter) {
    __asm {
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 7]
            mov ecx, dword ptr [edx + 0x40]
            mov eax, dword ptr [ecx + eax*8]
            inc eax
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
            nop
            nop
    }
}
