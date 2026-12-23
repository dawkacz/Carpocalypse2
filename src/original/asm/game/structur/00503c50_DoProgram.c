/* Original assembly of DoProgram. structur.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00503c50
void C2_NAKED C2_HOOK_FASTCALL DoProgram(void) {
    __asm {
            mov eax, dword ptr [gMirror_on__structur]
            push ebx
            mov dword ptr [gProgram_state+0x44], eax
            mov eax, dword ptr [gAusterity_mode]
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov dword ptr [gProgram_state+0xa4], ebx
            mov dword ptr [gProgram_state+0x1c], ebx
            mov dword ptr [gProgram_state+0xa0], ebx
            mov dword ptr [gProgram_state+0xa8], ebx
            mov dword ptr [gProgram_state+0x28], ebx
            mov dword ptr [gProgram_state+0x30], ebx
            mov dword ptr [gProgram_state+0x34], ebx
            mov dword ptr [gProgram_state+0x38], ebx
            mov dword ptr [gProgram_state+0x3c], ebx
            mov dword ptr [gProgram_state+0x40], ebx
            mov dword ptr [gProgram_state+0x2c], ebx
            je L00503cb9
            mov dword ptr [gPratcam_on], ebx
            mov dword ptr [gProgram_state+0x48], ebx
            jmp L00503cc5
    L00503cb9:
            mov ecx, dword ptr [gPratcam_on]
            mov dword ptr [gProgram_state+0x48], ecx
    L00503cc5:
            mov edx, dword ptr [gCockpit_on]
            xor ecx, ecx
            mov dword ptr [gProgram_state+0x4c], edx
            mov byte ptr [gProgram_state+0x1a5e], bl
            call SetSoundVolumes
            mov eax, dword ptr [gProgram_state+0xa4]
            or ebp, 0xffffffff
    L00503ce6:
            cmp eax, 4
            ja L00504146
            jmp dword ptr [eax*4 + 0x504154]
            call DisposeGameIfNecessary
            call ClearEntireScreen
            call DoSCILogo
            call DoOpeningAnimation
            call DoStainlessLogo
            mov eax, 1
            jmp L00504141
            call DisposeGameIfNecessary
            jmp L00503d8b
            call DisposeGameIfNecessary
            cmp dword ptr [gNo_current_game], ebx
            je L00503d4d
            push ebp
            mov edx, offset gNumber_of_races
            mov ecx, offset gRace_list
            call LoadRaces
            mov ecx, dword ptr [gDev_initial_race]
            call InitGame
            call MaybeRestoreSavedGame
    L00503d4d:
            cmp dword ptr [gAuto_load], ebx
            je L00503d68
            cmp dword ptr [gLoad_last_save_game], ebx
            je L00503d68
            call DoLoadMostRecentGame
            mov dword ptr [gLoad_last_save_game], ebx
    L00503d68:
            call DoMainScreen
            mov eax, dword ptr [gProgram_state+0xa4]
            jmp L00504146
            call ClearEntireScreen
            call DoSCILogo
            call DoOpeningAnimation
            call DoStainlessLogo
    L00503d8b:
            mov ecx, dword ptr [gEffects_outlet]
            mov dword ptr [gProgram_state+0xa4], 2
            call DRS3StopOutletSound
            mov eax, dword ptr [gProgram_state+0xa4]
            jmp L00504146
            mov edx, offset gMatchFloat_00660dec
            xor ecx, ecx
            call PrintMemoryDump
            mov dword ptr [gAbandon_game], ebx
            mov dword ptr [gDisallow_abandon_race], ebx
            mov dword ptr [gCar_to_view], 0x75bc2c
            call StartLoadingScreen
            mov eax, dword ptr [gNet_mode_of_last_game]
            mov ecx, dword ptr [gNet_mode]
            cmp eax, ecx
            mov dword ptr [gProgram_state+0xa4], 5
            je L00503df4
            mov eax, 2
            jmp L00504141
    L00503df4:
            mov edx, offset gMatchFloat_00660dd0
            xor ecx, ecx
            call PrintMemoryDump
            mov ecx, dword ptr [gProgram_state+0x78]
            mov edx, offset gCurrent_race
            call LoadRaceInfo
            mov ecx, offset gCurrent_race
            call SelectOpponents
            mov eax, dword ptr [gNet_mode]
            mov ecx, offset gCurrent_race
            cmp eax, ebx
            je L00503e39
            call FillInRaceInfo
            mov ecx, offset gCurrent_race
            call DisposeRaceInfo
            jmp L00503e58
    L00503e39:
            call SelectOpponents
            mov ecx, dword ptr [gProgram_state+0x78]
            mov edx, offset gCurrent_race
            call LoadRaceInfo
            mov ecx, offset gCurrent_race
            call FillInRaceInfo
    L00503e58:
            mov edx, offset gMatchFloat_00660db8
            xor ecx, ecx
            call PrintMemoryDump
            cmp dword ptr [gNet_mode], ebx
            je L00503f00
            mov ecx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [ecx + 0x70]
            cmp eax, 2
            je L00503e83
            cmp eax, 1
            jne L00503f00
    L00503e83:
            cmp dword ptr [gNo_races_yet], ebx
            jne L00503f00
            call DisableNetService
            call AboutToLoadFirstCar
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebx
            jle L00503efb
            mov esi, offset gNet_players+0x8c
    L00503ea5:
            mov eax, dword ptr [esi]
            cmp eax, ebx
            jl L00503eae
            mov dword ptr [esi - 0x40], eax
    L00503eae:
            mov dword ptr [esi], ebp
            mov eax, dword ptr [esi - 0x40]
            mov ecx, dword ptr [esi + 0x3c]
            lea edx, [esi - 0x64]
            push offset gNet_cars_storage_space
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [gThis_net_player_index]
            xor edx, edx
            cmp edi, ecx
            lea ecx, [eax*8]
            sete dl
            sub ecx, eax
            mov eax, dword ptr [gOpponents]
            shl ecx, 6
            add edx, 7
            lea ecx, [ecx + eax + 0x50]
            call LoadCar
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L00503ea5
    L00503efb:
            call ReenableNetService
    L00503f00:
            mov edx, offset gMatchFloat_00660d9c
            xor ecx, ecx
            call PrintMemoryDump
            call InitRace
            mov eax, dword ptr [gNet_mode]
            mov ecx, dword ptr [gNet_mode_of_last_game]
            cmp ecx, eax
            je L00503f2a
            mov eax, 2
            jmp L00504141
    L00503f2a:
            cmp eax, ebx
            je L00503f4c
            mov ecx, 3
            call FrontEndProcessMenus
            push offset gMatchData_00660d7c
            call dr_dprintf
            add esp, 4
            call SwitchToLoresMode
            jmp L00503f5b
    L00503f4c:
            call SortOpponents
            mov ecx, offset gCurrent_race
            call SetInitialPositions
    L00503f5b:
            cmp dword ptr [gProgram_state+0xa4], 2
            jne L00503f9f
            push offset gMatchFloat_00660d64
            call dr_dprintf
            add esp, 4
            call DisposeRace
            push offset gMatchFloat_00660d4c
            call dr_dprintf
            add esp, 4
            call DisposeTrack
            push offset gMatchData_00660d34
            call dr_dprintf
            mov eax, dword ptr [gProgram_state+0xa4]
            add esp, 4
            jmp L00504146
    L00503f9f:
            mov ecx, offset gCurrent_race
            call InitialiseAIWorldForRace
            mov ecx, offset gCurrent_race
            call InitialiseCarsEtc
            call InitSoundSources
            call InitLastDamageArrayEtc
            mov ecx, 1
            call FogificateMaterials
            call EnableAutoFogification
            call RecordAPOAndCredits
            call DoRace
            mov esi, eax
            call DisableAutoFogification
            call DisposeRace
            mov edx, offset gMatchFloat_00660d1c
            xor ecx, ecx
            call PrintMemoryDump
            cmp dword ptr [gNet_mode], ebx
            je L00504023
            mov eax, dword ptr [gPending_race]
            mov ecx, dword ptr [gCurrent_net_game]
            mov dword ptr [gProgram_state+0x78], eax
            cmp esi, ebx
            mov dword ptr [ecx + 0x38], eax
            mov dword ptr [gPending_race], ebp
            je L0050404e
            cmp esi, 1
            je L0050404e
            xor edx, edx
            mov ecx, esi
            call DoEndRaceSummary
            jmp L0050404e
    L00504023:
            mov ecx, esi
            call DoPostRace
            cmp esi, 3
            mov edi, eax
            jne L0050404e
            mov dword ptr [gSave_game_out_of_sync], 1
            call DoEndRaceAnimation
            mov edx, edi
            mov ecx, esi
            call DoEndRaceSummary
            call DoSaveGame
    L0050404e:
            cmp dword ptr [gNet_mode], ebx
            je L0050407f
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebx
            jle L00504084
            mov esi, offset gNet_players+0xc8
    L00504066:
            mov ecx, dword ptr [esi]
            call TotallyRepairACar
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L00504066
            jmp L00504084
    L0050407f:
            call TotallyRepairCar
    L00504084:
            cmp dword ptr [gNet_mode], ebx
            jne L00504098
            mov ecx, offset gCurrent_race
            call DisposeOpponentsCars
            jmp L0050410b
    L00504098:
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x70]
            cmp eax, 2
            je L005040ab
            cmp eax, 1
            jne L0050410b
    L005040ab:
            cmp dword ptr [gNo_races_yet], ebx
            jne L0050410b
            call DisableNetService
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebx
            jle L005040f2
            mov esi, offset gNet_players+0x4c
    L005040c8:
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x7c]
            call DisposeCar
            mov eax, dword ptr [esi]
            cmp eax, ebx
            jl L005040e2
            lea eax, [eax + eax*4]
            mov dword ptr [eax*4 + gCar_details], ebx
    L005040e2:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L005040c8
    L005040f2:
            mov ecx, offset gOur_car_storage_space
            call ClearOutStorageSpace
            mov ecx, offset gNet_cars_storage_space
            call ClearOutStorageSpace
            call ReenableNetService
    L0050410b:
            mov edx, offset gMatchFloat_00660d04
            xor ecx, ecx
            call PrintMemoryDump
            call DisposeTrack
            mov edx, offset gMatchFloat_00660cec
            xor ecx, ecx
            call PrintMemoryDump
            mov eax, dword ptr [gProgram_state+0xa4]
            cmp eax, 5
            jne L00504146
            mov eax, dword ptr [gNet_mode]
            neg eax
            sbb eax, eax
            and eax, 2
            add eax, 2
    L00504141:
            mov dword ptr [gProgram_state+0xa4], eax
    L00504146:
            cmp eax, 6
            jne L00503ce6
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            _emit 0xf6
            _emit 0x3c
            _emit 0x50
            _emit 0x00
            _emit 0x19
            _emit 0x3d
            _emit 0x50
            _emit 0x00
            _emit 0x20
            _emit 0x3d
            _emit 0x50
            _emit 0x00
            _emit 0x77
            _emit 0x3d
            _emit 0x50
            _emit 0x00
            _emit 0xaa
            _emit 0x3d
            _emit 0x50
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
