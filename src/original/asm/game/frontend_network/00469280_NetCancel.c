/* Original assembly of NetCancel. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00469280
int C2_NAKED C2_HOOK_FASTCALL NetCancel(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push esi
            push edi
            call NetEndJoinList
            mov ebx, dword ptr [gLast_graph_sel]
            xor edi, edi
            mov esi, offset gGames_to_join
    L00469295:
            cmp edi, ebx
            je L004692aa
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L004692aa
            call NetDisposeGameDetails
            mov dword ptr [esi], 0
    L004692aa:
            add esi, 8
            inc edi
            cmp esi, offset gINT_00688748
            jl L00469295
            call ShutdownNetIfRequired
            mov edx, offset gNumber_of_races
            mov ecx, offset gRace_list
            push -1
            mov dword ptr [gNet_mode], 0
            call LoadRaces
            mov ecx, dword ptr [gDev_initial_race]
            call InitGame
            mov eax, dword ptr [gValid_stashed_save_game]
            test eax, eax
            je L0046930f
            push -1
            mov edx, offset gNumber_of_races
            mov ecx, offset gRace_list
            call LoadRaces
            mov ecx, offset gStashed_save_game
            call DoLoadGame2
            mov dword ptr [gValid_stashed_save_game], 0
    L0046930f:
            pop edi
            pop esi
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
            nop
            nop
    }
}
