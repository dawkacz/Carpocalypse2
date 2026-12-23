/* Original assembly of DisposeReplayPixelmaps. replay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e70d0
void C2_NAKED C2_HOOK_FASTCALL DisposeReplayPixelmaps(void) {
    __asm {
            push esi
            mov esi, offset gReplay_headup_graphics
    L004e70d6:
            mov eax, dword ptr [esi]
            test eax, eax
            je L004e70f6
            push eax
            call BrMapRemove
            mov eax, dword ptr [esi]
            add esp, 4
            push eax
            call BrPixelmapFree
            add esp, 4
            mov dword ptr [esi], 0
    L004e70f6:
            add esi, 4
            cmp esi, offset gMatchData_006a23b4
            jl L004e70d6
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
