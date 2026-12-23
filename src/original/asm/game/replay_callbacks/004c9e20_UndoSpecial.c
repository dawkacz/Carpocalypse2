/* Original assembly of UndoSpecial. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c9e20
void C2_NAKED C2_HOOK_FASTCALL UndoSpecial(tPipe_chunk** pChunk, tPipe_chunk* pPrev_chunk) {
    __asm {
            mov eax, dword ptr [ecx]
            mov eax, dword ptr [eax]
            test eax, eax
            jne L004c9e41
            call ARGetReplayRate
            fabs
            _emit 0xdc
        _emit 0x1d
        _emit 0x68
        _emit 0xa9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L004c9e49
            jmp FadePaletteDown
    L004c9e41:
            dec eax
            jne L004c9e49
            jmp UndoInitialTail
    L004c9e49:
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
