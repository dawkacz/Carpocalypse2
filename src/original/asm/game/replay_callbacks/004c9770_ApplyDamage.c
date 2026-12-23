/* Original assembly of ApplyDamage. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c9770
void C2_NAKED C2_HOOK_FASTCALL ApplyDamage(tPipe_chunk** pChunk) {
    __asm {
            push esi
            mov esi, ecx
            push edi
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            test ecx, 0xffffff00
            jne L004c9787
            mov eax, offset gProgram_state+0xac
            jmp L004c9797
    L004c9787:
            mov edx, ecx
            and edx, 0xff
            shr ecx, 8
            call GetCarSpec
    L004c9797:
            xor ecx, ecx
            add eax, 0x4e0
    L004c979e:
            mov edx, dword ptr [esi]
            mov edi, dword ptr [eax]
            add eax, 0x2c
            movsx edx, byte ptr [edx + ecx + 4]
            add edi, edx
            inc ecx
            mov dword ptr [eax - 0x2c], edi
            cmp ecx, 0xc
            jl L004c979e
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
