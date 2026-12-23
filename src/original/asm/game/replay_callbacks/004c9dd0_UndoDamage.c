/* Original assembly of UndoDamage. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c9dd0
void C2_NAKED C2_HOOK_FASTCALL UndoDamage(tPipe_chunk** pChunk, tPipe_chunk* pPrev_chunk) {
    __asm {
            push esi
            mov esi, ecx
            push edi
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            test ecx, 0xffffff00
            jne L004c9de7
            mov eax, offset gProgram_state+0xac
            jmp L004c9df7
    L004c9de7:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
    L004c9df7:
            xor ecx, ecx
            add eax, 0x4e0
    L004c9dfe:
            mov edx, dword ptr [esi]
            mov edi, dword ptr [eax]
            add eax, 0x2c
            movsx edx, byte ptr [ecx + edx + 4]
            sub edi, edx
            inc ecx
            mov dword ptr [eax - 0x2c], edi
            cmp ecx, 0xc
            jl L004c9dfe
            pop edi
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
    }
}
