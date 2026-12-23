/* Original assembly of FoundSoundSource. sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00457260
intptr_t C2_NAKED C2_HOOK_FASTCALL FoundSoundSource(br_actor* pActor, void* pContext) {
    __asm {
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [edx]
            cmp ecx, 0x14
            jge L004572e3
            push edi
            lea eax, [ecx*8]
            push esi
            mov esi, dword ptr [edx + 4]
            sub eax, ecx
            inc ecx
            mov dword ptr [edx], ecx
            lea eax, [esi + eax*8]
            mov dword ptr [eax + 0x28], ebx
            mov ecx, dword ptr [ebx + 0x18]
            mov ecx, dword ptr [ecx + 4]
            movsx edx, byte ptr [ecx + 1]
            movsx ecx, byte ptr [ecx + 2]
            lea edx, [edx + edx*4]
            lea ecx, [ecx + edx*2 - 0x210]
            mov edx, ecx
            shl edx, 5
            sub edx, ecx
            mov ecx, dword ptr [gProgram_state+0x1c08]
            lea ecx, [ecx + edx*4]
            mov dword ptr [eax + 0x24], ecx
            cmp dword ptr [ecx], 0
            jne L004572bf
            mov edx, dword ptr [ebx + 0x14]
            cmp byte ptr [edx + 3], 0x21
            jne L004572bf
            lea esi, [ecx + 0x4c]
            jmp L004572c2
    L004572bf:
            lea esi, [ecx + 4]
    L004572c2:
            mov ecx, 9
            mov edi, eax
            add ebx, 0x50
            add eax, 0x2c
            rep movsd
            mov ecx, dword ptr [ebx]
            pop esi
            mov dword ptr [eax], ecx
            pop edi
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [eax + 8], ecx
    L004572e3:
            xor eax, eax
            pop ebx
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
    }
}
