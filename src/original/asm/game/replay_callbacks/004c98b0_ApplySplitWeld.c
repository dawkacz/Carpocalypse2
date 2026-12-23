/* Original assembly of ApplySplitWeld. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c98b0
void C2_NAKED C2_HOOK_FASTCALL ApplySplitWeld(tPipe_chunk** pChunk) {
    __asm {
            push esi
            mov esi, ecx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0x14]
            test ecx, ecx
            mov ecx, dword ptr [eax]
            je L004c98f7
            test ecx, 0xffffff00
            jne L004c98d9
            mov edx, dword ptr [esi]
            mov eax, offset gProgram_state+0xac
            add edx, 4
            mov ecx, eax
            call FUN_0043c240
            pop esi
            ret
    L004c98d9:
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
    L004c98f7:
            test ecx, 0xffffff00
            jne L004c990d
            mov eax, offset gProgram_state+0xac
            mov ecx, eax
            call ARUndoSplitWeld
            pop esi
            ret
    L004c990d:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
            mov ecx, eax
            call ARUndoSplitWeld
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
