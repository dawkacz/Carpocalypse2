/* Original assembly of UndoShrapnelShower. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ca070
void C2_NAKED C2_HOOK_FASTCALL UndoShrapnelShower(tPipe_chunk** pChunk, tPipe_chunk* pPrev_chunk) {
    __asm {
            mov eax, ecx
            push esi
            mov ecx, dword ptr [eax]
            mov esi, dword ptr [ecx + 0x84]
            test esi, esi
            jne L004ca0f1
            test edx, edx
            je L004ca0f1
            mov ecx, dword ptr [edx + 4]
            test ecx, ecx
            je L004ca0f1
            mov ecx, dword ptr [edx + 0x84]
            test ecx, ecx
            je L004ca0f1
            push edi
            lea esi, [edx + 0xa4]
            mov ecx, 0xc
            mov edi, offset gMatrix34_006b78a0
            rep movsd
            lea ecx, [edx + 0x38]
            mov eax, dword ptr [eax]
            push ecx
            mov ecx, dword ptr [edx + 0xa0]
            push ecx
            lea ecx, [edx + 0x14]
            push ecx
            lea ecx, [edx + 0x88]
            push ecx
            lea ecx, [edx + 0x54]
            push ecx
            mov ecx, dword ptr [edx]
            push ecx
            mov ecx, dword ptr [edx + 0x48]
            push ecx
            mov ecx, dword ptr [edx + 0x50]
            push ecx
            lea ecx, [edx + 0x2c]
            push ecx
            lea ecx, [edx + 0x20]
            push ecx
            lea ecx, [edx + 8]
            push ecx
            mov ecx, dword ptr [edx + 0x44]
            push ecx
            mov ecx, dword ptr [edx + 0x84]
            mov edx, dword ptr [edx + 4]
            push ecx
            mov ecx, dword ptr [eax + 0x48]
            call FUN_004f0380
            pop edi
    L004ca0f1:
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
            nop
            nop
            nop
    }
}
