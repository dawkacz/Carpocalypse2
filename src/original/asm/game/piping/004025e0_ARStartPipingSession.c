/* Original assembly of ARStartPipingSession. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004025e0
void C2_NAKED C2_HOOK_FASTCALL ARStartPipingSession(tPipe_chunk_type pType) {
    __asm {
            mov eax, dword ptr [gPipe_buffer_start]
            push esi
            test eax, eax
            mov esi, ecx
            je L00402655
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00402655
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L00402655
            mov eax, dword ptr [gReentrancy_count]
            test eax, eax
            je L0040261d
            mov ecx, dword ptr [gLocal_buffer]
            mov edx, dword ptr [ecx]
            xor ecx, ecx
            mov dword ptr [eax*4 + gReentrancy_array_base_minus_one], edx
            call EndPipingSession2
    L0040261d:
            mov eax, dword ptr [gReentrancy_count]
            inc eax
            mov dword ptr [gReentrancy_count], eax
            mov eax, dword ptr [gLocal_buffer]
            mov dword ptr [eax], esi
            mov ecx, dword ptr [gLocal_buffer]
            mov dword ptr [ecx + 4], 0
            mov edx, dword ptr [gLocal_buffer]
            add edx, 8
            mov dword ptr [gLocal_buffer_size], 8
            mov dword ptr [gMr_chunky], edx
    L00402655:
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
    }
}
