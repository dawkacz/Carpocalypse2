/* Original assembly of UndoSplitWeld. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c9fd0
void C2_NAKED C2_HOOK_FASTCALL UndoSplitWeld(tPipe_chunk** pChunk, tPipe_chunk* pPrev_chunk) {
    __asm {
            push esi
            mov esi, ecx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x14]
            test ecx, ecx
            mov ecx, dword ptr [eax]
            je L004ca00d
            test ecx, 0xffffff00
            jne L004c9ff4
            mov eax, offset gProgram_state+0xac
            mov ecx, eax
            call ARUndoSplitWeld
            pop esi
            ret
    L004c9ff4:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
            mov ecx, eax
            call ARUndoSplitWeld
            pop esi
            ret
    L004ca00d:
            test ecx, 0xffffff00
            jne L004ca028
            mov edx, dword ptr [esi]
            mov eax, offset gProgram_state+0xac
            add edx, 4
            mov ecx, eax
            call FUN_0043c240
            pop esi
            ret
    L004ca028:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
            mov edx, dword ptr [esi]
            mov ecx, eax
            add edx, 4
            call FUN_0043c240
            pop esi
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
    }
}
