/* Original assembly of InitRace. init.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00481830
void C2_NAKED C2_HOOK_FASTCALL InitRace(void) {
    __asm {
            sub esp, 0x200
            mov dword ptr [gMap_view], 1
            push ebx
            push ebp
            push esi
            push edi
            call InitFogificateMaterials
            call InitSmashTargets
            call ClearAllRuntimeVariables
            call PHILInit
            call SetUpTestObjects
            call InitTargetLock
            call ReinitSmashing
            call InitRepairAnimations
            call ResetExplosions
            call ClearWobbles
            call ClearHeadups
            call ResetOilSpills
            call HideSkids
            call ResetPedNearness
            call PossibleService
            call InitPedsForRace
            mov ecx, dword ptr [gRender_palette]
            call BuildColourTable
            call PossibleService
            xor ebx, ebx
            mov dword ptr [gDAT_0074c6d0], ebx
            mov dword ptr [gINT_0074b780], ebx
            mov dword ptr [gLast_camera_special_volume], ebx
            call TranslationMode
            test eax, eax
            jne L004818d5
            mov ecx, 1
            call LoadFont
            mov ecx, 2
            call LoadFont
    L004818d5:
            mov ecx, 3
            call LoadFont
            mov ecx, 4
            call LoadFont
            mov ecx, 5
            call LoadFont
            call PossibleService
            mov ecx, 6
            call LoadFont
            mov ecx, 7
            call LoadFont
            mov ecx, 8
            call LoadFont
            mov ecx, 0x17
            call LoadFont
            call PossibleService
            call ResetRecoveryVouchers
            mov dword ptr [gMap_time], ebx
            mov dword ptr [gProgram_state+0x50], ebx
            call PossibleService
            mov dword ptr [gProgram_state+0x90], 2
            mov dword ptr [gProgram_state+0x94], ebx
            mov dword ptr [gProgram_state+0x8], ebx
            mov dword ptr [gPed_676914], ebx
            call InitPratcam
            mov dword ptr [gProgram_state+0xc], ebx
            mov dword ptr [gProgram_state+0x6c], 0x7d0
            mov dword ptr [gProgram_state+0x128], 0
            mov dword ptr [gProgram_state+0x54c], 0
            mov dword ptr [gProgram_state+0x554], 0
            mov dword ptr [gProgram_state+0x558], 0
            mov dword ptr [gProgram_state+0x55c], 0
            mov dword ptr [gProgram_state+0x560], 0
            call PossibleService
            mov dword ptr [gAuto_repair], ebx
            call SetIntegerMapRenders
            call AdjustRenderScreenSize
            mov edx, offset gMatchFloat_006571d4
            xor ecx, ecx
            call PrintMemoryDump
            mov edx, offset gProgram_state+0x1ba0
            mov ecx, offset gProgram_state+0x1a1e
            push offset gCurrent_race
            call LoadTrack
            fld dword ptr [gYon_multiplier]
            fcomp dword ptr [gMatchFloat_0058a21c]
            fnstsw ax
            test ah, 0x40
            jne L004819f5
            call AdjustRenderScreenSize
    L004819f5:
            mov edx, offset gMatchFloat_006571b4
            xor ecx, ecx
            call PrintMemoryDump
            call ResetCrushSystems
            mov ecx, offset gCurrent_race
            call LoadAIWorldForRace
            xor edi, edi
            mov esi, offset gRace_head_ups
    L00481a17:
            push 0x676920
            push -1
            push ebx
            xor edx, edx
            lea ecx, [edi + 0x10]
            call NewTextHeadupSlot
            mov dword ptr [esi], eax
            add esi, 4
            inc edi
            cmp esi, offset gMatchData_0074d098
            jl L00481a17
            mov eax, dword ptr [gNet_mode]
            push 0x676920
            cmp eax, ebx
            push -6
            push ebx
            je L00481abd
            xor edx, edx
            mov ecx, 0xd
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xe
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gNet_cash_headup], eax
            call NewTextHeadupSlot
            mov ecx, dword ptr [gProgram_state+0x20]
            mov ebp, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            mov dword ptr [gNet_ped_headup], eax
            xor edx, edx
            mov eax, offset gInitial_powerup_slots
            lea esi, [ecx*4 + gMax_APO]
    L00481a92:
            cmp ebp, ebx
            je L00481aa4
            mov ecx, dword ptr [edi + 0x74]
            add ecx, edx
            mov ecx, dword ptr [ecx*4 + gMax_APO+0xc]
            jmp L00481aa6
    L00481aa4:
            mov ecx, dword ptr [esi]
    L00481aa6:
            mov dword ptr [eax], ecx
            add eax, 4
            add edx, 0xb
            add esi, 0x2c
            cmp eax, offset gMatchData_0076213c
            jl L00481a92
            jmp L00481bf5
    L00481abd:
            xor edx, edx
            mov ecx, 1
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 2
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gCredits_won_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xc
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gPed_kill_count_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 7
            push 0x676920
            push -5
            push ebx
            mov dword ptr [gCar_kill_count_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xb
            push 0x676920
            push -2
            push ebx
            mov dword ptr [gTimer_headup], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 8
            push 0x676920
            push -6
            push ebx
            mov dword ptr [gTime_awarded_headup], eax
            call NewTextHeadupSlot
            mov edx, dword ptr [gNumber_of_races]
            mov edi, dword ptr [gCurrent_net_game]
            mov dword ptr [gLaps_headup], eax
            mov eax, dword ptr [gProgram_state+0x20]
            lea ebp, [edx - 1]
            mov edx, dword ptr [gNet_mode]
            xor esi, esi
            mov ecx, offset gInitial_powerup_slots
            lea ebx, [eax*4]
            jmp L00481b81
    L00481b75:
            mov edi, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [gNet_mode]
    L00481b81:
            test edx, edx
            je L00481b93
            mov eax, dword ptr [edi + 0x74]
            add eax, esi
            mov eax, dword ptr [eax*4 + gMax_APO+0xc]
            jmp L00481b99
    L00481b93:
            mov eax, dword ptr [ebx + gMax_APO]
    L00481b99:
            test edx, edx
            je L00481bab
            mov edx, dword ptr [edi + 0x74]
            add edx, esi
            mov edx, dword ptr [edx*4 + gInitial_APO_potential+0xc]
            jmp L00481bb1
    L00481bab:
            mov edx, dword ptr [ebx + gInitial_APO_potential]
    L00481bb1:
            cmp dword ptr [gNet_mode], 0
            je L00481bc8
            mov edi, dword ptr [edi + 0x74]
            add edi, esi
            mov edi, dword ptr [edi*4 + gInitial_APO_potential+0xc]
            jmp L00481bce
    L00481bc8:
            mov edi, dword ptr [ebx + gInitial_APO_potential]
    L00481bce:
            sub eax, edx
            add ecx, 4
            dec eax
            add esi, 0xb
            imul eax, dword ptr [gCurrent_race]
            cdq
            idiv ebp
            add ebx, 0x2c
            cmp ecx, offset gMatchData_0076213c
            lea eax, [eax + edi + 1]
            mov dword ptr [ecx - 4], eax
            jl L00481b75
            xor ebx, ebx
    L00481bf5:
            mov ecx, dword ptr [gProgram_state+0x1bd8]
            mov edx, dword ptr [gProgram_state+0x1bd4]
            mov eax, dword ptr [gProgram_state+0x1bd0]
            mov ebp, 1
            push ebp
            push ecx
            mov ecx, dword ptr [gProgram_state+0x1bcc]
            push edx
            mov edx, dword ptr [gProgram_state+0x1bc8]
            push eax
            push ecx
            mov ecx, dword ptr [gProgram_state+0x1bc4]
            push edx
            mov edx, dword ptr [gProgram_state+0x1bdc]
            call InstantDepthChange
            mov dword ptr [gSwap_sky_texture], ebx
            call GetSkyTextureOn
            test eax, eax
            jne L00481c42
            call ToggleSkyQuietly
    L00481c42:
            mov dword ptr [gSwap_depth_effect_type], 0xffffffff
            call GetDepthCueingOn
            test eax, eax
            jne L00481c5a
            call ToggleDepthCueingQuietly
    L00481c5a:
            mov edx, offset gMatchFloat_00657198
            xor ecx, ecx
            call PrintMemoryDump
            call SaveShadeTables
            mov eax, dword ptr [gProgram_state+0x20]
            mov dword ptr [gCountdown], 7
            mov dword ptr [gLap], ebp
            mov eax, dword ptr [eax*4 + gCurrent_race+0xc]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax*4]
            mov eax, dword ptr [gNet_mode]
            shl ecx, 3
            mov dword ptr [gTimer], ecx
            mov ecx, dword ptr [gCurrent_net_game]
            cmp eax, ebx
            je L00481cb3
            cmp dword ptr [ecx + 0x74], 5
            jne L00481cb3
            mov edx, dword ptr [ecx + 0x60]
            jmp L00481cb9
    L00481cb3:
            mov edx, dword ptr [gCurrent_race+0x4]
    L00481cb9:
            mov dword ptr [gTotal_laps], edx
            mov edx, dword ptr [gCurrent_race+0x8]
            cmp eax, ebx
            mov dword ptr [gCheckpoint], ebp
            mov dword ptr [gCheckpoint_count], edx
            mov dword ptr [gFreeze_timer], ebx
            mov dword ptr [gFree_repairs], ebx
            je L00481ceb
            mov eax, dword ptr [ecx + 0x44]
            mov dword ptr [gShow_opponents], eax
            jmp L00481cf1
    L00481ceb:
            mov dword ptr [gShow_opponents], ebp
    L00481cf1:
            mov ecx, dword ptr [gDefault_gravity]
            mov dword ptr [gOn_drugs], ebx
            mov dword ptr [gRace_finished], ebx
            mov dword ptr [gOpponent_speed_factor], 0x3f800000
            mov dword ptr [gCop_speed_factor], 0x3f800000
            mov dword ptr [gGravity_multiplier], ecx
            mov dword ptr [gPinball_factor], 0
            mov dword ptr [gInstant_handbrake], ebx
            mov dword ptr [gShow_peds_on_map], ebx
            call PossibleService
            mov ecx, offset gProgram_state+0xac
            push ebx
            push ebx
            push 0x3f800000
            push 0x3f800000
            push 0x3f800000
            call SetCarSuspGiveAndHeight
            call ResetPowerups
            call PossibleService
            call ResetSparks
            call PossibleService
            call PossibleService
            call InitPlayers
            cmp dword ptr [gNet_mode], ebx
            je L00481d8c
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x58]
            mov dword ptr [gProgram_state], eax
            call InitNetGameplayStuff
    L00481d8c:
            mov ecx, dword ptr [gAction_replay_camera_mode]
            mov dword ptr [gInitialised_grid], ebx
            call SetCameraType
            mov edx, dword ptr [gBack_screen]
            xor ecx, ecx
            mov esi, offset gFonts
            mov cl, byte ptr [edx + 0x2c]
            mov edi, ecx
    L00481daf:
            mov ecx, dword ptr [esi]
            mov edx, edi
            call BRPM_convert
            add esi, 0x3a0
            cmp esi, offset gTexture_maps
            jl L00481daf
            mov ecx, dword ptr [gIcons_pix]
            mov edx, edi
            call BRPM_convert
            mov ecx, dword ptr [gLit_op_stat]
            mov edx, edi
            call BRPM_convert
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x110]
            push offset gMatchString_00657190
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x110]
            call DRfopen
            mov esi, eax
            lea edx, [esp + 0x10]
            mov ecx, esi
            call GetALineAndDontArgue
            lea eax, [esp + 0x10]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            push offset gForce_feedback_upper_limit
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            lea edx, [esp + 0x10]
            mov ecx, esi
            call GetALineAndDontArgue
            lea ecx, [esp + 0x10]
            push 0x58f41c
            push ecx
            call strtok
            add esp, 8
            push offset Force_feedback_lower_limit
            push 0x65718c
            push eax
            call sscanf
            add esp, 0xc
            mov ecx, esi
            call PFfclose
            mov ecx, ebp
            call PossibleLock
            mov ecx, ebp
            call PossibleUnlock
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x200
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
