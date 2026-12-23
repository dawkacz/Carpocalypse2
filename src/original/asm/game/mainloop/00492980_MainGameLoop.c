/* Original assembly of MainGameLoop. mainloop.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00492980
tRace_result C2_NAKED C2_HOOK_FASTCALL MainGameLoop(void) {
    __asm {
            sub esp, 0x128
            mov eax, dword ptr [gTimer]
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            or esi, 0xffffffff
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [gCar_to_view], 0x75bc2c
            mov dword ptr [gCar_to_view_id], edi
            mov dword ptr [gOld_camera_time], edi
            mov dword ptr [gLast_net_auto_increase_credits], edi
            mov dword ptr [gLast_credit_headup__mainloop], edi
            mov dword ptr [gLast_time_headup], eax
            mov dword ptr [gRace_bonus_headup], esi
            mov dword ptr [gTime_bonus_headup], esi
            mov dword ptr [gTime_bonus_start], edi
            mov dword ptr [gTime_bonus_state], edi
            call ARMainLoopStart
            call PDGetTotalTime
            mov dword ptr [gLast_tick_count], eax
            mov dword ptr [gActual_last_tick_count], eax
            mov dword ptr [gFrame_period], 0x64
            mov dword ptr [gQueued_wasted_messages_count], edi
            mov dword ptr [gWasted_flash_state], edi
            mov dword ptr [gWasted_last_flash], edi
            call RevertPalette
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [gHost_abandon_game], edi
            cmp eax, edi
            mov dword ptr [gNo_races_yet], edi
            mov dword ptr [gRace_over_reason], esi
            mov dword ptr [gFLOAT_0068c778], edi
            mov dword ptr [gNo_credits_APO_restore], edi
            mov dword ptr [gReceived_game_scores], edi
            mov ebx, 1
            jne L00492a44
            mov dword ptr [gProgram_state+0x2c], ebx
    L00492a44:
            mov dword ptr [gCredits_post_race], esi
            call ShowSpecialVolumesIfRequ
            mov ecx, dword ptr [gNet_mode]
            mov eax, 2
            cmp ecx, eax
            mov dword ptr [gProgram_state+0x28], ebx
            jne L00492a6d
            mov ecx, dword ptr [gCurrent_net_game]
            mov dword ptr [ecx + 0x40], eax
    L00492a6d:
            mov ecx, 6
            call NetPlayerStatusChanged
            mov ecx, offset gCurrent_race
            call GetAverageGridPosition
            call ForceRebuildActiveCarList
            mov edx, offset gMatchFloat_00658998
            xor ecx, ecx
            call PrintMemoryDump
            mov ecx, offset gCamera_period
            call UpdateFramePeriod
            mov ecx, dword ptr [gCamera_period]
            mov dword ptr [gPrev_camera_position], 0x447a0000
            mov dword ptr [gPrev_camera_position+0x4], 0x447a0000
            mov dword ptr [gPrev_camera_position+0x8], 0x447a0000
            call CalculateCameraStuff
            _emit 0xff
        _emit 0x15
        _emit 0xa0
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov ebx, eax
            push 0x74
            push ebx
            _emit 0xff
        _emit 0x15
        _emit 0x78
        _emit 0x90
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L00492b58
            cmp word ptr [ebx + 0x72], 0x4948
            jne L00492b58
            cmp ebx, edi
            je L00492b58
            mov ecx, dword ptr [gPage_size]
    L00492aec:
            lea esi, [ebx + 0x74]
    L00492aef:
            mov eax, dword ptr [esi]
            mov ebp, eax
            and ebp, 0x5ffffffc
            je L00492b51
            test al, 1
            jne L00492b4b
            test ecx, ecx
            lea edi, [ebp - 4]
            jne L00492b1d
            push offset gSystem_info
            _emit 0xff
        _emit 0x15
        _emit 0x50
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [gSystem_info]
            mov dword ptr [gPage_size], ecx
    L00492b1d:
            mov eax, ecx
            shl eax, 4
            cmp eax, edi
            jae L00492b4b
    L00492b26:
            shl ecx, 4
            mov edx, eax
            sub edx, ecx
            lea ecx, [edx + esi + 0x10]
            mov dl, byte ptr [edx + esi + 0x10]
            mov byte ptr [ecx], dl
            mov cl, byte ptr [eax + esi + 0x10]
            mov byte ptr [eax + esi + 0x10], cl
            mov ecx, dword ptr [gPage_size]
            add eax, ecx
            cmp eax, edi
            jb L00492b26
    L00492b4b:
            add esi, ebp
            xor edi, edi
            jmp L00492aef
    L00492b51:
            mov ebx, dword ptr [ebx + 0x48]
            cmp ebx, edi
            jne L00492aec
    L00492b58:
            push 0x5dc
            _emit 0xff
        _emit 0x15
        _emit 0x94
        _emit 0x90
        _emit 0x58
        _emit 0x00
            call PDGetTotalTime
            mov dword ptr [gRace_start], eax
            call Timers_Init
            cmp dword ptr [gWait_for_it], edi
            je L00492b85
            call GetTotalTime
            add dword ptr [gWait_for_it], eax
    L00492b85:
            call ClearEntireScreen
            call ResetPalette
    L00492b8f:
            call Timers_StartFrame
            call EdgeTriggerModeOff
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00492bac
            mov ecx, offset gCamera_period
            call UpdateFramePeriod
    L00492bac:
            call GetTotalTime
            mov dword ptr [esp + 0x18], eax
            call CyclePollKeys
            call InitSmashQueue
            mov ecx, 1
            call CheckSystemKeys
            call InitialiseExtraRenders
            call NetReceiveAndProcessMessages
            mov eax, dword ptr [gHost_abandon_game]
            mov esi, 2
            test eax, eax
            jne L00493f04
            cmp dword ptr [gProgram_state+0xa4], esi
            je L00493f04
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00492c22
            mov edx, dword ptr [gCurrent_net_game]
            cmp dword ptr [edx + 0x74], 7
            jne L00492c22
            mov eax, dword ptr [gThis_net_player_index]
            mov ecx, dword ptr [gIt_or_fox]
            cmp eax, ecx
            jne L00492c22
            cmp dword ptr [gMap_view], esi
            jne L00492c22
            call ToggleMap
    L00492c22:
            call ResetGrooveFlags
            call ServiceGameInRace
            call EnterUserMessage
            call ARService
            call ResetLollipopQueue
            call MungePalette
            call PDIsWindowInactive
            mov esi, eax
            test esi, esi
            je L00492c8a
            call PDGetTotalTime
            mov ecx, dword ptr [gPrev_task_switched_message]
            add ecx, 0x3e8
            cmp eax, ecx
            jbe L00492ca2
            call GetTotalTime
            mov ecx, 0x8b
            mov dword ptr [gPrev_task_switched_message], eax
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x1f4
            call NewTextHeadupSlot
            jmp L00492ca2
    L00492c8a:
            mov eax, dword ptr [gWindow_inactive]
            test eax, eax
            je L00492ca2
            mov ecx, 4
            call ClearHeadupSlot
            call ClearQueuedHeadups
    L00492ca2:
            mov eax, dword ptr [gPed_676914]
            mov dword ptr [gWindow_inactive], esi
            test eax, eax
            jne L0049305b
            mov ecx, dword ptr [gFrame_period]
            call MungeAIWorld
            mov ecx, dword ptr [gFrame_period]
            call PollCarControls
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L0049305b
            mov ebp, dword ptr [gNum_active_cars]
            xor ecx, ecx
            xor esi, esi
            test ebp, ebp
            jle L00492d11
            mov edi, offset gActive_car_list
            mov ebx, 5
            mov edx, edi
    L00492cf2:
            mov eax, dword ptr [edx]
            test eax, eax
            je L00492d07
            cmp dword ptr [eax + 0xc], ebx
            jle L00492d07
            cmp esi, ecx
            je L00492d03
            mov dword ptr [edi], eax
    L00492d03:
            inc esi
            add edi, 4
    L00492d07:
            inc ecx
            add edx, 4
            cmp ecx, ebp
            jl L00492cf2
            jmp L00492d16
    L00492d11:
            mov ebx, 5
    L00492d16:
            mov eax, dword ptr [gTimers_stack_size]
            mov dword ptr [gNum_active_cars], esi
            test eax, eax
            mov dword ptr [eax*4 + gTimers_stack], ebx
            je L00492d50
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea ecx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor edx, edx
            mov dl, byte ptr [esi + gTimers+0x8]
            jmp L00492d6c
    L00492d50:
            mov eax, dword ptr [gTimers_max_index]
            xor edx, edx
            mov esi, eax
            mov ecx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl ecx, 3
            mov dl, byte ptr [esi + gTimers+0x8]
    L00492d6c:
            sub ecx, eax
            add edx, ecx
            lea edi, [edx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [gFrame_period]
            inc edi
            mov dword ptr [gTimers+0x98], eax
            mov dword ptr [gTimers_stack_size], edi
            call MungePedestrians
            mov edx, dword ptr [gTimers+0x94]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x90]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x98]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L00492df0
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            jmp L00492dfb
    L00492df0:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
    L00492dfb:
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov edx, dword ptr [gTimers_stack_size]
            dec edx
            mov dword ptr [gTimers_stack_size], edx
            call ControlOurCar
            mov eax, dword ptr [gTimers_stack_size]
            xor ebx, ebx
            cmp eax, ebx
            mov dword ptr [eax*4 + gTimers_stack], 4
            je L00492e5b
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor ecx, ecx
            mov cl, byte ptr [esi + gTimers+0x8]
            jmp L00492e77
    L00492e5b:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
    L00492e77:
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ebp, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [gLast_tick_count]
            mov edi, dword ptr [gRace_start]
            mov edx, dword ptr [gFrame_period]
            inc ebp
            sub ecx, edi
            mov dword ptr [gTimers+0x7c], eax
            mov dword ptr [gTimers_stack_size], ebp
            call ApplyPhysicsToCars
            mov eax, dword ptr [gTimers+0x78]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x74]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x7c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            mov ebp, 1
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, ebp
            mov dword ptr [esi], ecx
            jle L00492f0b
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            jmp L00492f16
    L00492f0b:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
    L00492f16:
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov edx, dword ptr [gTimers_stack_size]
            dec edx
            mov dword ptr [gTimers_stack_size], edx
            call MungeSomeOtherCarGraphics
            call PipeCarPositions
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, ebx
            mov dword ptr [eax*4 + gTimers_stack], 8
            je L00492f79
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor ecx, ecx
            mov cl, byte ptr [esi + gTimers+0x8]
            jmp L00492f95
    L00492f79:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
    L00492f95:
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0xec], eax
            inc edi
            mov dword ptr [gTimers_stack_size], edi
            call CrushBendFlapRend
            mov eax, dword ptr [gTimers+0xe8]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0xe4]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0xec]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, ebp
            mov dword ptr [esi], ecx
            jle L00493010
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            jmp L0049301b
    L00493010:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
    L0049301b:
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, dword ptr [gTimers_stack_size]
            dec ecx
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov dword ptr [gTimers_stack_size], ecx
            call DoNetGameManagement
            mov eax, dword ptr [gLast_tick_count]
            mov ecx, dword ptr [gFrame_period]
            add ecx, eax
            mov eax, dword ptr [gRace_start]
            sub ecx, eax
            call CheckRecoveryOfCars
            call NetSendMessageStacks
            jmp L0049306d
    L0049305b:
            mov ecx, dword ptr [gFrame_period]
            call DoActionReplay
            xor ebx, ebx
            mov ebp, 1
    L0049306d:
            mov ecx, dword ptr [gCamera_period]
            call PollCameraControls
            call MungeEngineNoise
            mov ecx, dword ptr [gCamera_period]
            call CalculateCameraStuff
            call MungeNapalm
            cmp dword ptr [gPed_676914], ebx
            jne L004930b2
            mov ecx, dword ptr [gFrame_period]
            call DoPowerupPeriodics
            cmp dword ptr [gPed_676914], ebx
            jne L004930b2
            call CheckCheckpoints
            call MungeEnvironmentalSound
    L004930b2:
            call ChangingView
            mov ecx, dword ptr [gFrame_period]
            call MungeCarGraphics
            call FunkThoseTronics
            call GrooveThoseDelics
            mov ecx, dword ptr [gFrame_period]
            call DoWheelDamage
            call PDGetTotalTime
            mov edi, eax
            _emit 0xa1
        _emit 0x34
        _emit 0xc7
        _emit 0x68
        _emit 0x00
            cmp edi, eax
            je L00493144
            mov ecx, edi
            xor edx, edx
            sub ecx, eax
            mov eax, 0x2710
            div ecx
            mov esi, eax
            mov eax, 0x68c790
            mov ecx, esi
    L004930fd:
            mov edx, dword ptr [eax]
            add eax, 4
            add ecx, edx
            cmp eax, offset gTime_bonus_headup
            jl L004930fd
            mov eax, 0x84210843
            imul ecx
            add edx, ecx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x68c790
            mov dword ptr [gFrame_rate], edx
    L00493129:
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [eax], ecx
            add eax, 4
            cmp eax, offset gMatchData_0068c804
            jl L00493129
            mov dword ptr [gMatchData_0068c804], esi
            _emit 0x89
        _emit 0x3d
        _emit 0x34
        _emit 0xc7
        _emit 0x68
        _emit 0x00
    L00493144:
            mov edx, dword ptr [gCamera_period]
            mov ecx, offset gProgram_state+0xac
            call CameraBugFix
            cmp dword ptr [gPed_676914], ebx
            jne L00493a06
            mov ecx, 3
            call ClearHeadupSlot
            call MungeJoystickHeadups
            mov edx, dword ptr [gFrame_period]
            mov ebp, dword ptr [gProgram_state]
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x34], ebx
            fild qword ptr [esp + 0x30]
            mov dword ptr [esp + 0x10], ebp
            fild dword ptr [esp + 0x10]
            fisub dword ptr [gLast_credit_headup__mainloop]
            fabs
            fdiv st(0), st(1)
            fcomp qword ptr [gMatchDouble_0058a2e8]
            fnstsw ax
            test ah, 0x41
            jne L00493210
            mov ecx, dword ptr [gLast_credit_headup__mainloop]
            mov eax, ebp
            sub eax, ecx
            cmp eax, ebx
            mov dword ptr [esp + 0x10], eax
            jle L004931e1
            fild dword ptr [gLast_credit_headup__mainloop]
            fild dword ptr [esp + 0x10]
            fsub qword ptr [gMatchDouble_0058a2f0]
            fmul st(0), st(2)
            fmul qword ptr [gMatchDouble_0058a2f8]
            fsubp st(1), st(0)
            call _ftol
            mov ebp, eax
            fstp st(0)
            mov dword ptr [esp + 0x10], ebp
            jmp L00493212
    L004931e1:
            fild dword ptr [gLast_credit_headup__mainloop]
            sub ecx, ebp
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            fsub qword ptr [gMatchDouble_0058a2f0]
            fmul st(0), st(2)
            fmul qword ptr [gMatchDouble_0058a300]
            fsubp st(1), st(0)
            call _ftol
            mov ebp, eax
            fstp st(0)
            mov dword ptr [esp + 0x10], ebp
            jmp L00493212
    L00493210:
            fstp st(0)
    L00493212:
            cmp dword ptr [gNet_mode], ebx
            je L00493340
            cmp dword ptr [gCountdown], ebx
            jne L00493340
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            shl eax, 2
            cmp dword ptr [eax + gNet_auto_increase_credits_dt], ebx
            je L00493340
            fild dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [eax + gRecovery_cost+0xc]
            fnstsw ax
            test ah, 1
            je L00493340
            call PDGetTotalTime
            mov edx, dword ptr [gLast_net_auto_increase_credits]
            mov ecx, dword ptr [gCurrent_net_game]
            sub eax, edx
            mov edx, dword ptr [ecx + 0x74]
            cmp eax, dword ptr [edx*4 + gNet_auto_increase_credits_dt]
            jb L00493340
            call PDGetTotalTime
            mov ecx, dword ptr [gProgram_state]
            mov esi, dword ptr [gProgram_state+0x20]
            mov edi, dword ptr [gCurrent_net_game]
            mov dword ptr [gLast_net_auto_increase_credits], eax
            mov eax, dword ptr [gNet_mode]
            add ecx, 0x32
            cmp eax, ebx
            mov dword ptr [gProgram_state], ecx
            je L004932b7
            mov eax, dword ptr [edi + 0x74]
            fld dword ptr [eax*4 + gRecovery_cost+0xc]
            jmp L004932be
    L004932b7:
            fld dword ptr [esi*4 + gRecovery_cost]
    L004932be:
            lea ecx, [ebp + 0x32]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0049333e
            cmp dword ptr [gNet_mode], ebx
            je L004932e8
            mov ecx, dword ptr [edi + 0x74]
            fld dword ptr [ecx*4 + gRecovery_cost+0xc]
            jmp L004932ef
    L004932e8:
            fld dword ptr [esi*4 + gRecovery_cost]
    L004932ef:
            fld dword ptr [esp + 0x1c]
            fsub st(0), st(1)
            fild dword ptr [gProgram_state]
            fxch st(1)
            fsub dword ptr [gMatchFloat_0058a308]
            fsubp st(1), st(0)
            call _ftol
            mov ecx, dword ptr [gNet_mode]
            mov dword ptr [gProgram_state], eax
            cmp ecx, ebx
            fstp st(0)
            je L0049332e
            mov edx, dword ptr [edi + 0x74]
            fld dword ptr [edx*4 + gRecovery_cost+0xc]
            call _ftol
            mov ebp, eax
            jmp L00493340
    L0049332e:
            fld dword ptr [esi*4 + gRecovery_cost]
            call _ftol
            mov ebp, eax
            jmp L00493340
    L0049333e:
            mov ebp, ecx
    L00493340:
            mov eax, dword ptr [gCountdown]
            mov dword ptr [gLast_credit_headup__mainloop], ebp
            cmp eax, ebx
            je L004933c1
            call GetRaceTime
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x24], ebx
            fild qword ptr [esp + 0x20]
            fmul qword ptr [gMatchDouble_0058a310]
            fsubr qword ptr [gMatchDouble_0058a318]
            call _ftol
            mov esi, eax
            cmp esi, ebx
            jge L00493379
            xor esi, esi
    L00493379:
            cmp esi, dword ptr [gCountdown]
            je L004933c1
            cmp esi, 5
            jg L004933c1
            lea eax, [esi + 4]
            xor edx, edx
            push eax
            push 0x320
            mov ecx, 5
            mov dword ptr [gCountdown], esi
            call NewImageHeadupSlot
            mov ecx, dword ptr [gCountdown]
            lea edx, [ecx + 0x1f40]
            mov ecx, dword ptr [gPedestrians_outlet]
            call DRS3StartSound
            cmp esi, ebx
            jne L004933c1
            call MakeFlagWavingBastardWaveHisFlagWhichIsTheProbablyTheLastThingHeWillEverDo
    L004933c1:
            fild dword ptr [gTimer]
            mov edx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x2c], ebx
            fild dword ptr [gLast_time_headup]
            mov dword ptr [esp + 0x28], edx
            fild qword ptr [esp + 0x28]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fabs
            fdiv st(0), st(1)
            fcomp qword ptr [gMatchDouble_0058a320]
            fnstsw ax
            test ah, 0x41
            jne L00493428
            mov eax, dword ptr [gTimer]
            mov esi, dword ptr [gLast_time_headup]
            mov ecx, eax
            sub ecx, esi
            test ecx, ecx
            jle L00493422
            fmul qword ptr [gMatchDouble_0058a328]
            fild dword ptr [gLast_time_headup]
            fxch st(1)
            fsubp st(1), st(0)
            call _ftol
            mov edi, eax
            jmp L00493430
    L00493422:
            fstp st(0)
            mov edi, eax
            jmp L00493430
    L00493428:
            mov edi, dword ptr [gTimer]
            fstp st(0)
    L00493430:
            mov eax, dword ptr [gNet_mode]
            mov dword ptr [gLast_time_headup], edi
            cmp eax, ebx
            je L0049344b
            mov ecx, ebp
            call DoNetworkHeadups
            jmp L004939ea
    L0049344b:
            cmp ebp, ebx
            jl L00493474
            xor ecx, ecx
            cmp ebp, 0x186a0
            setl cl
            dec ecx
            and ecx, 0x1f
            add ecx, 0x10
            call GetMiscString
            lea edx, [esp + 0x38]
            push eax
            push ebp
            push offset gMatchData_00658990
            push edx
            jmp L0049348e
    L00493474:
            mov ecx, 0x11
            call GetMiscString
            lea ecx, [esp + 0x38]
            push eax
            mov eax, ebp
            neg eax
            push eax
            push offset gMatchData_00658990
            push ecx
    L0049348e:
            call sprintf
            mov ecx, dword ptr [gCredits_won_headup]
            add esp, 0x10
            lea edx, [esp + 0x38]
            call ChangeHeadupText
            mov edx, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [edx + 0x210]
            cmp eax, ebx
            jne L004934c7
            mov ecx, 0x12
            call GetMiscString
            push eax
            mov eax, dword ptr [gPed_count]
            jmp L004934dc
    L004934c7:
            cmp eax, 2
            jne L00493505
            mov ecx, 0x12
            call GetMiscString
            push eax
            mov eax, dword ptr [gTotal_count_smash_peds]
    L004934dc:
            mov ecx, dword ptr [gCount_killed_peds]
            push eax
            push ecx
            lea edx, [esp + 0x44]
            push offset gMatchData_00658980
            push edx
            call sprintf
            mov ecx, dword ptr [gPed_kill_count_headup]
            add esp, 0x14
            lea edx, [esp + 0x38]
            call ChangeHeadupText
    L00493505:
            mov eax, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [eax + 0x210]
            cmp eax, ebx
            je L0049351d
            cmp eax, 1
            jne L00493630
    L0049351d:
            cmp dword ptr [gQueued_wasted_messages_count], ebx
            je L004935d9
            call GetTotalTime
            mov ecx, dword ptr [gLast_wasted_message_start]
            add ecx, 0x1388
            cmp eax, ecx
            jbe L0049356d
            mov edx, dword ptr [gQueued_wasted_messages_count]
            cmp edx, 1
            jle L0049355c
            mov eax, offset gQueued_wasted_messages+0x4
            lea ecx, [edx - 1]
    L00493551:
            mov esi, dword ptr [eax]
            mov dword ptr [eax - 4], esi
            add eax, 4
            dec ecx
            jne L00493551
    L0049355c:
            dec edx
            mov dword ptr [gQueued_wasted_messages_count], edx
            call GetTotalTime
            mov dword ptr [gLast_wasted_message_start], eax
    L0049356d:
            cmp dword ptr [gQueued_wasted_messages_count], ebx
            je L004935d9
            push offset gWasted_flash_state
            mov edx, offset gWasted_last_flash
            mov ecx, 0x96
            call Flash
            test eax, eax
            je L004935c5
            mov ecx, 0x2e
            call GetMiscString
            push eax
            mov eax, dword ptr [gQueued_wasted_messages]
            mov edx, eax
            shl edx, 3
            sub edx, eax
            mov eax, dword ptr [gOpponents]
            shl edx, 6
            lea ecx, [edx + eax + 0x18]
            lea edx, [esp + 0x3c]
            push ecx
            push offset gMatchFloat_00658978
            push edx
            call sprintf
            add esp, 0x10
            jmp L00493621
    L004935c5:
            lea eax, [esp + 0x38]
            push 0x58f640
            push eax
            call sprintf
            add esp, 8
            jmp L00493621
    L004935d9:
            mov ecx, dword ptr [gCurrent_race+0x98]
            cmp dword ptr [ecx + 0x210], ebx
            jne L004935f5
            mov ecx, 2
            call GetCarCount
            mov esi, eax
            jmp L004935fb
    L004935f5:
            mov esi, dword ptr [gCount_opponents]
    L004935fb:
            push esi
            call NumberOfOpponentsLeft
            sub esi, eax
            mov ecx, 0x13
            push esi
            call GetMiscString
            lea edx, [esp + 0x40]
            push eax
            push offset gMatchData_0065896c
            push edx
            call sprintf
            add esp, 0x14
    L00493621:
            mov ecx, dword ptr [gCar_kill_count_headup]
            lea edx, [esp + 0x38]
            call ChangeHeadupText
    L00493630:
            push ebx
            mov esi, 1
            push ebx
            push esi
            lea edx, [esp + 0x44]
            mov ecx, edi
            call TimerString
            mov ecx, dword ptr [gTimer_headup]
            lea edx, [esp + 0x38]
            call ChangeHeadupText
            mov eax, dword ptr [gHeadup_detail_level]
            cmp eax, esi
            je L00493660
            cmp eax, 4
            jne L0049368d
    L00493660:
            mov eax, dword ptr [gCount_killed_peds]
            push eax
            push ebp
            call NumberOfOpponentsLeft
            mov ecx, 2
            mov edi, eax
            call GetCarCount
            sub eax, edi
            push eax
            push offset gMatchString_00658960
            push offset gHeadup_oppo_ped_text
            call sprintf
            add esp, 0x14
    L0049368d:
            mov eax, dword ptr [gCurrent_race+0x98]
            mov ecx, dword ptr [eax + 0x210]
            cmp ecx, ebx
            je L004936a1
            cmp ecx, 3
            jne L004936f8
    L004936a1:
            mov ecx, dword ptr [gTotal_laps]
            mov edx, dword ptr [gLap]
            push ecx
            push edx
            mov ecx, 0x14
            call GetMiscString
            mov ecx, dword ptr [gCheckpoint]
            push eax
            mov eax, dword ptr [gCheckpoint_count]
            push eax
            push ecx
            mov ecx, 0x15
            call GetMiscString
            lea edx, [esp + 0x4c]
            push eax
            push offset gMatchData_00658944
            push edx
            call sprintf
            mov ecx, dword ptr [gLaps_headup]
            add esp, 0x20
            lea edx, [esp + 0x38]
            call ChangeHeadupText
            mov eax, dword ptr [gCurrent_race+0x98]
    L004936f8:
            cmp dword ptr [eax + 0x210], 4
            jl L00493740
            mov ecx, dword ptr [eax + 0x218]
            push ecx
            mov ecx, dword ptr [eax + 0x214]
            call GetRuntimeVariable
            mov ecx, 0x114
            push eax
            call GetMiscString
            lea edx, [esp + 0x40]
            push eax
            push offset gMatchData_0065896c
            push edx
            call sprintf
            mov ecx, dword ptr [gLaps_headup]
            add esp, 0x14
            lea edx, [esp + 0x38]
            call ChangeHeadupText
    L00493740:
            call GetTotalTime
            mov edi, dword ptr [gTime_bonus_start]
            mov ecx, dword ptr [gTime_bonus_state]
            sub eax, edi
            cmp ecx, 6
            ja L004939ea
            jmp dword ptr [ecx*4 + 0x4940bc]
            cmp eax, 0x1f4
            jb L004939c9
            mov eax, dword ptr [gCompletion_bonus_post_race]
            mov ecx, 0x16
            push eax
            call GetMiscString
            lea ecx, [esp + 0x3c]
            push eax
            push offset gMatchString_0058fd6c
            push ecx
            call sprintf
            mov ecx, dword ptr [gPedestrians_outlet]
            add esp, 0x10
            mov edx, 0x1f4f
            call DRS3StartSound
            mov ecx, dword ptr [gRace_bonus_headup]
            lea edx, [esp + 0x38]
            call ChangeHeadupText
            mov edx, dword ptr [gCompletion_bonus_post_race]
            mov eax, dword ptr [gProgram_state]
            add eax, edx
            mov dword ptr [gTime_bonus_state], 2
            mov dword ptr [gProgram_state], eax
            call GetTotalTime
            mov dword ptr [gTime_bonus_start], eax
            mov dword ptr [gRace_finished], 0x2710
            jmp L004939ea
            cmp eax, 0x7d0
            jb L004939c9
            mov dword ptr [gTime_bonus_state], 3
            jmp L004938ea
            mov esi, dword ptr [gTimer]
            cmp esi, ebx
            je L004938c9
            _emit 0x8b
        _emit 0x3d
        _emit 0x18
        _emit 0xc8
        _emit 0x68
        _emit 0x00
            mov ecx, eax
            sub ecx, edi
            cmp ecx, 0xf
            jbe L00493888
            mov eax, 0x88888889
            mul ecx
            mov ecx, edx
            shr ecx, 3
            mov eax, ecx
            neg eax
            shl eax, 2
            sub eax, ecx
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [esi + eax*8]
            cmp eax, ebx
            mov dword ptr [gTimer], eax
            jge L0049384a
            xor eax, eax
            mov dword ptr [gTimer], eax
    L0049384a:
            sub esi, eax
            mov eax, 0x10624dd3
            imul esi
            sar edx, 6
            mov eax, edx
            mov esi, dword ptr [gTime_bonus]
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [gProgram_state+0x20]
            imul edx, dword ptr [eax*4 + gCredits_per_second_time_bonus]
            lea eax, [ecx + ecx*2]
            add esi, edx
            mov ecx, eax
            mov dword ptr [gTime_bonus], esi
            add ecx, edi
            lea edx, [ecx + eax*4]
            _emit 0x89
        _emit 0x15
        _emit 0x18
        _emit 0xc8
        _emit 0x68
        _emit 0x00
    L00493888:
            mov eax, dword ptr [gTime_bonus]
            mov ecx, 0x17
            push eax
            call GetMiscString
            lea ecx, [esp + 0x3c]
            push eax
            push offset gMatchString_0058fd6c
            push ecx
            call sprintf
            mov ecx, dword ptr [gTime_bonus_headup]
            add esp, 0x10
            lea edx, [esp + 0x38]
            call ChangeHeadupText
            mov dword ptr [gRace_finished], 0x2710
            jmp L004939ea
    L004938c9:
            mov dword ptr [gTime_bonus_state], 4
            jmp L004938ea
            cmp eax, 0x3e8
            jb L004939c9
            mov dword ptr [gTime_bonus_state], 5
    L004938ea:
            call GetTotalTime
            mov dword ptr [gTime_bonus_start], eax
            _emit 0x89
        _emit 0x1d
        _emit 0x18
        _emit 0xc8
        _emit 0x68
        _emit 0x00
            mov dword ptr [gRace_finished], 0x2710
            jmp L004939ea
            mov edi, dword ptr [gTime_bonus]
            cmp edi, ebx
            je L004939b5
            _emit 0x8b
        _emit 0x2d
        _emit 0x18
        _emit 0xc8
        _emit 0x68
        _emit 0x00
            mov esi, eax
            sub esi, ebp
            cmp esi, 0xf
            jbe L0049397c
            mov edx, dword ptr [gProgram_state+0x20]
            mov eax, 0x88888889
            mov ecx, edi
            mov edx, dword ptr [edx*4 + gCredits_per_second_time_bonus]
            imul edx, esi
            mul edx
            shr edx, 3
            sub edi, edx
            mov dword ptr [gTime_bonus], edi
            jns L00493954
            xor edi, edi
            mov dword ptr [gTime_bonus], edi
    L00493954:
            mov eax, dword ptr [gProgram_state]
            sub ecx, edi
            add eax, ecx
            mov dword ptr [gProgram_state], eax
            mov eax, 0x88888889
            mul esi
            shr edx, 3
            lea eax, [edx + edx*2]
            mov ecx, eax
            add ecx, ebp
            lea edx, [ecx + eax*4]
            _emit 0x89
        _emit 0x15
        _emit 0x18
        _emit 0xc8
        _emit 0x68
        _emit 0x00
    L0049397c:
            push edi
            mov ecx, 0x17
            call GetMiscString
            push eax
            lea eax, [esp + 0x40]
            push offset gMatchString_0058fd6c
            push eax
            call sprintf
            mov ecx, dword ptr [gTime_bonus_headup]
            add esp, 0x10
            lea edx, [esp + 0x38]
            call ChangeHeadupText
            mov dword ptr [gRace_finished], 0x2710
            jmp L004939ea
    L004939b5:
            mov dword ptr [gTime_bonus_state], 6
            call GetTotalTime
            mov dword ptr [gTime_bonus_start], eax
    L004939c9:
            mov dword ptr [gRace_finished], 0x2710
            jmp L004939ea
            cmp eax, 0x7d0
            jb L004939ea
            cmp dword ptr [gRace_finished], esi
            jbe L004939ea
            mov dword ptr [gRace_finished], esi
    L004939ea:
            mov ecx, dword ptr [gFrame_period]
            call ProcessOilSpills
            call GetTotalTime
            mov ecx, eax
            call MungeSmashEdgeTriggers
            mov ebp, 1
    L00493a06:
            call MungeDelayedSideEffects
            mov ecx, dword ptr [gFrame_period]
            call MungeShrapnel
            cmp dword ptr [gPed_676914], ebx
            jne L00493a29
            mov ecx, dword ptr [gFrame_period]
            call MungePowerupStuff
    L00493a29:
            call ChangeDepthEffect
            call ServiceGameInRace
            call EnterUserMessage
            call SkidsPerFrame
            xor ecx, ecx
            call FlushSmashQueue
            call MungeGlassFragments
            call AnimateSky
            call MungeExplosions
            call LastChanceForPedEffects
            call DoLODCarModels
            call MungeLightingEffects
            mov ecx, dword ptr [gWait_for_it]
            cmp ecx, ebx
            je L00493a8b
            call GetTotalTime
            mov ecx, dword ptr [gWait_for_it]
            cmp eax, ecx
            jb L00493a83
            xor ecx, ecx
            mov dword ptr [gWait_for_it], ecx
    L00493a83:
            cmp ecx, ebx
            jne L00493b4c
    L00493a8b:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            mov dword ptr [gTimers_max_index], 3
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov ecx, ebp
            mov dword ptr [edx*4 + gTimers+0xc], eax
            call RenderAFrame
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            mov dword ptr [gTimers_max_index], 0x12
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov dword ptr [edx*4 + gTimers+0xc], eax
    L00493b4c:
            call DoComplexCarModels
            call CheckReplayTurnOn
            cmp dword ptr [gRecover_car], ebx
            jne L00493b9e
            cmp dword ptr [gProgram_state+0xa4], 5
            jne L00493b9e
            cmp dword ptr [gPalette_fade_time], ebx
            jne L00493b9e
            cmp dword ptr [gNet_mode], ebx
            je L00493b94
            cmp dword ptr [gPed_676914], ebx
            je L00493b94
            mov eax, dword ptr [gProgram_state+0xbc]
            fld dword ptr [eax + 0x50]
            fcomp dword ptr [gMatchFloat_0058a330]
            fnstsw ax
            test ah, 1
            je L00493b9e
    L00493b94:
            call EnsureRenderPalette
            call EnsurePaletteUp
    L00493b9e:
            xor ecx, ecx
            call KeyIsDown
            test eax, eax
            je L00493c05
            cmp dword ptr [gEntering_message], ebx
            jne L00493c05
            call WaitForNoKeys
            cmp dword ptr [gPed_676914], ebx
            je L00493bc9
            xor edx, edx
            xor ecx, ecx
            call ToggleReplay
            jmp L00493c05
    L00493bc9:
            cmp dword ptr [gMap_view], 2
            jne L00493bd7
            call ToggleMap
    L00493bd7:
            call PDGetTotalTime
            mov esi, eax
            call FadePaletteDown
            call ClearEntireScreen
            call GoingToInterfaceFromRace
            call DoOptionsMenu
            call GoingBackToRaceFromInterface
            call PDGetTotalTime
            mov ecx, eax
            sub ecx, esi
            call AddLostTime
    L00493c05:
            cmp dword ptr [gPed_676914], ebx
            jne L00493ca0
            cmp dword ptr [gFreeze_timer], ebx
            jne L00493caf
            cmp dword ptr [gCountdown], ebx
            jne L00493caf
            cmp dword ptr [gRace_finished], ebx
            jne L00493caf
            mov eax, dword ptr [gTimer]
            mov ecx, dword ptr [gFrame_period]
            cmp eax, ecx
            ja L00493c52
            mov ecx, 5
            mov dword ptr [gTimer], ebx
            call RaceCompleted
            jmp L00493caf
    L00493c52:
            cmp dword ptr [gNet_mode], ebx
            jne L00493c61
            sub eax, ecx
            mov dword ptr [gTimer], eax
    L00493c61:
            lea ecx, [eax + 0x1f4]
            mov eax, 0x10624dd3
            imul ecx
            sar edx, 6
            _emit 0xa1
        _emit 0x28
        _emit 0xc8
        _emit 0x68
        _emit 0x00
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov esi, edx
            cmp esi, eax
            je L00493c98
            cmp esi, 0xa
            jg L00493c98
            mov ecx, dword ptr [gPedestrians_outlet]
            mov edx, 0x3e9
            call DRS3StartSound
    L00493c98:
            _emit 0x89
        _emit 0x35
        _emit 0x28
        _emit 0xc8
        _emit 0x68
        _emit 0x00
            jmp L00493caf
    L00493ca0:
            mov edx, offset gAverage_frame_period
            mov ecx, offset gFrame_period
            call PollActionReplayControls
    L00493caf:
            cmp dword ptr [gPed_676914], ebx
            jne L00493ce5
            cmp dword ptr [gKnobbled_frame_period], ebx
            je L00493ce5
            call GetTotalTime
            mov esi, dword ptr [esp + 0x18]
            mov ecx, dword ptr [gKnobbled_frame_period]
            sub eax, esi
            cmp eax, ecx
            jae L00493ce5
    L00493cd4:
            call GetTotalTime
            mov ecx, dword ptr [gKnobbled_frame_period]
            sub eax, esi
            cmp eax, ecx
            jb L00493cd4
    L00493ce5:
            cmp dword ptr [esp + 0x14], ebx
            jne L00493d0c
            mov edx, offset gMatchFloat_0065892c
            xor ecx, ecx
            mov dword ptr [esp + 0x14], ebp
            call PrintMemoryDump
            call InitialiseActionReplay
            mov edx, offset gMatchFloat_00658908
            xor ecx, ecx
            call PrintMemoryDump
    L00493d0c:
            cmp dword ptr [gNet_mode], 3
            jne L00493d2d
            cmp dword ptr [gAbandon_game], ebx
            je L00493d2d
            mov dword ptr [gProgram_state+0xa4], 2
            mov dword ptr [gAbandon_game], ebx
    L00493d2d:
            call Timers_EndFrame
            cmp dword ptr [gProgram_state+0xa4], 5
            jne L00493eff
            cmp dword ptr [gRace_finished], ebx
            je L00493ee5
            cmp dword ptr [gPed_676914], ebx
            jne L00493ee5
            mov eax, dword ptr [gNet_mode]
            mov ecx, dword ptr [gRace_over_reason]
            cmp eax, ebx
            je L00493d6f
            cmp ecx, -1
            je L00493ee5
    L00493d6f:
            cmp eax, ebx
            jne L00493e1e
            cmp ecx, 3
            jg L00493e1e
            cmp dword ptr [gCredits_post_race], ebx
            jge L00493e1e
            mov edx, dword ptr [gProgram_state]
            mov eax, dword ptr [gCurrent_race+0x98]
            mov dword ptr [gCredits_post_race], edx
            mov eax, dword ptr [eax + 0x210]
            neg eax
            sbb eax, eax
            not eax
            and eax, ecx
            mov ecx, dword ptr [gProgram_state+0x20]
            lea edx, [ecx + eax*2]
            mov ecx, dword ptr [ecx*4 + gCredits_per_second_time_bonus]
            add eax, edx
            mov edx, dword ptr [gTimer]
            mov esi, dword ptr [eax*4 + gCurrent_race+0x18]
            mov eax, 0x10624dd3
            imul edx
            sar edx, 6
            mov eax, edx
            mov dword ptr [gCompletion_bonus_post_race], esi
            shr eax, 0x1f
            add edx, eax
            imul ecx, edx
            add ecx, esi
            mov dword ptr [gTotal_bonus_post_race], ecx
            mov ecx, 0x63
            call GetRuntimeVariable
            test eax, eax
            jne L00493e18
            mov ecx, 0x122
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0xbb8
            call NewTextHeadupSlot
    L00493e18:
            mov ecx, dword ptr [gRace_over_reason]
    L00493e1e:
            mov eax, dword ptr [gFrame_period]
            mov edx, dword ptr [gRace_finished]
            cmp edx, eax
            ja L00493ebf
            cmp dword ptr [gTimer], ebx
            je L00493eb5
            cmp dword ptr [gNet_mode], ebx
            jne L00493eb5
            cmp ecx, 6
            je L00493eb5
            mov ecx, 0x63
            call GetRuntimeVariable
            test eax, eax
            jne L00493eb5
            mov edx, dword ptr [gTimer]
            push 0x676920
            push -4
            push ebx
            lea eax, [edx + 0x12c]
            xor edx, edx
            mov ecx, 9
            lea eax, [eax + eax*2]
            lea eax, [eax + eax*4]
            mov dword ptr [gRace_finished], eax
            call NewTextHeadupSlot
            xor edx, edx
            mov ecx, 0xa
            push 0x676920
            push -4
            push ebx
            mov dword ptr [gRace_bonus_headup], eax
            call NewTextHeadupSlot
            mov dword ptr [gTime_bonus_headup], eax
            mov dword ptr [gTime_bonus], ebx
            call GetTotalTime
            mov dword ptr [gTime_bonus_start], eax
            mov dword ptr [gTime_bonus_state], ebp
            jmp L00493ec5
    L00493eb5:
            mov dword ptr [gRace_finished], ebx
            mov eax, ebp
            jmp L00493ee7
    L00493ebf:
            sub dword ptr [gRace_finished], eax
    L00493ec5:
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L00493ee1
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            je L00493ee5
    L00493ee1:
            mov eax, ebp
            jmp L00493ee7
    L00493ee5:
            xor eax, eax
    L00493ee7:
            cmp eax, ebx
            jne L00493eff
            cmp dword ptr [gAbandon_game], ebx
            jne L00493eff
            cmp dword ptr [gHost_abandon_game], ebx
            je L00492b8f
    L00493eff:
            mov esi, 2
    L00493f04:
            mov eax, dword ptr [gCredits_post_race]
            xor edi, edi
            cmp eax, edi
            jl L00493f1d
            mov ecx, dword ptr [gTotal_bonus_post_race]
            add ecx, eax
            mov dword ptr [gProgram_state], ecx
    L00493f1d:
            call PHILDisable
            mov edx, offset gMatchFloat_006588f0
            xor ecx, ecx
            call PrintMemoryDump
            call FadePaletteDown
            call ClearEntireScreen
            call SuspendPendingFlic
            call RevertPalette
            cmp dword ptr [gMap_view], esi
            jne L00493f4f
            call ToggleMap
    L00493f4f:
            call EnsureSpecialVolumesHidden
            call FadePaletteDown
            mov ecx, esi
            call NetPlayerStatusChanged
            mov eax, dword ptr [gAdditional_actors]
            cmp eax, edi
            je L00493f73
            cmp dword ptr [eax + 8], edi
            je L00493f73
            call AutoSaveAdditionalStuff
    L00493f73:
            mov eax, dword ptr [gProgram_state+0xa4]
            mov ebx, 5
            cmp eax, ebx
            jne L00493f86
            call ResetCarScreens
    L00493f86:
            cmp dword ptr [gAbandon_game], edi
            je L00493faf
            cmp dword ptr [gNet_mode], esi
            jne L00493faf
            cmp dword ptr [gRace_over_reason], 8
            jge L00493faf
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, 4
            call NetFinishRace
    L00493faf:
            cmp dword ptr [gPed_676914], edi
            je L00493fc0
            xor edx, edx
            xor ecx, ecx
            call ToggleReplay
    L00493fc0:
            cmp dword ptr [gHost_abandon_game], edi
            jne L00493ffc
            cmp dword ptr [gProgram_state+0xa4], ebx
            jne L00493ffc
            mov eax, dword ptr [gAbandon_game]
            mov ebp, 1
            cmp eax, ebp
            je L00493ffe
            mov eax, dword ptr [gRace_over_reason]
            cmp eax, ebx
            je L00493ff8
            cmp eax, 6
            je L00493ff8
            cmp eax, 7
            je L00493ff8
            mov ebp, 3
            jmp L00493ffe
    L00493ff8:
            mov ebp, esi
            jmp L00493ffe
    L00493ffc:
            xor ebp, ebp
    L00493ffe:
            cmp ebp, 3
            jge L00494011
            mov edx, dword ptr [gProgram_state+0x78]
            mov dword ptr [gProgram_state+0x7c], edx
            jmp L0049401b
    L00494011:
            mov dword ptr [gProgram_state+0x7c], 0xffffffff
    L0049401b:
            cmp dword ptr [gNet_mode], edi
            je L00494041
            cmp ebp, edi
            jne L00494041
            cmp dword ptr [gAbandon_game], edi
            jne L00494041
            cmp dword ptr [gProgram_state+0xa4], esi
            je L00494041
            mov dword ptr [gProgram_state+0xa4], 4
    L00494041:
            mov dword ptr [gAbandon_game], edi
            mov dword ptr [gStart_race_sent], edi
            mov dword ptr [gInitialised_grid], edi
            mov dword ptr [gHost_abandon_game], edi
            call DRS3StopAllOutletSoundsExceptCDA
            cmp dword ptr [gNet_mode], edi
            je L0049408d
            mov eax, dword ptr [gNumber_of_net_players]
            xor esi, esi
            test eax, eax
            jle L0049408d
            mov edi, offset gNet_players+0xc8
    L00494076:
            mov ecx, dword ptr [edi]
            call StopCarBeingIt
            mov eax, dword ptr [gNumber_of_net_players]
            inc esi
            add edi, 0xd4
            cmp esi, eax
            jl L00494076
    L0049408d:
            mov ecx, dword ptr [gNet_mode]
            xor eax, eax
            cmp ecx, 2
            mov dword ptr [gProgram_state+0x28], eax
            jne L004940a8
            mov ecx, dword ptr [gCurrent_net_game]
            mov dword ptr [ecx + 0x40], eax
    L004940a8:
            call WaitForNoKeys
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x128
            ret
            mov edi, edi
            _emit 0xea
            _emit 0x39
            _emit 0x49
            _emit 0x00
            _emit 0x63
            _emit 0x37
            _emit 0x49
            _emit 0x00
            _emit 0xe5
            _emit 0x37
            _emit 0x49
            _emit 0x00
            _emit 0xff
            _emit 0x37
            _emit 0x49
            _emit 0x00
            _emit 0xd5
            _emit 0x38
            _emit 0x49
            _emit 0x00
            _emit 0x09
            _emit 0x39
            _emit 0x49
            _emit 0x00
            _emit 0xd5
            _emit 0x39
            _emit 0x49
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
