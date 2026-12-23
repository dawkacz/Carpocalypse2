/* Original assembly of InitPlayers. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049b720
void C2_NAKED C2_HOOK_FASTCALL InitPlayers(void) {
    __asm {
            mov eax, dword ptr [gNumber_of_net_players]
            push ebx
            push esi
            push edi
            xor edi, edi
            xor ebx, ebx
            cmp eax, edi
            jle L0049b783
            mov esi, offset gNet_players+0x64
    L0049b735:
            call PossibleService
            mov ecx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [ecx + 0x74]
            cmp eax, 7
            ja L0049b761
            jmp dword ptr [eax*4 + 0x49b7c0]
            mov dword ptr [esi], 0x64
            jmp L0049b761
            mov dword ptr [esi], 0xffff
            jmp L0049b761
            mov dword ptr [esi], edi
    L0049b761:
            mov eax, dword ptr [ecx + 0x58]
            mov dword ptr [esi + 8], edi
            mov dword ptr [esi + 4], eax
            mov eax, dword ptr [gNumber_of_net_players]
            mov dword ptr [esi - 0x4c], edi
            mov dword ptr [esi + 0x6c], edi
            mov dword ptr [esi + 0x1c], edi
            inc ebx
            add esi, 0xd4
            cmp ebx, eax
            jl L0049b735
    L0049b783:
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [gIt_or_fox], 0xffffffff
            cmp eax, 2
            jne L0049b7a3
            mov dword ptr [gLast_it_change], edi
            mov dword ptr [gLast_lepper], edi
    L0049b7a3:
            mov dword ptr [gTime_for_punishment], edi
            mov dword ptr [gWinner_declared], edi
            pop edi
            pop esi
            mov dword ptr [gNot_shown_race_type_headup], 1
            pop ebx
            ret
            lea ecx, [ecx]
            _emit 0x4f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x57
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
            _emit 0x5f
            _emit 0xb7
            _emit 0x49
            _emit 0x00
    }
}
