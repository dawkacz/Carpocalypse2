/* Original assembly of CalcPlayerScores. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049abf0
void C2_NAKED C2_HOOK_FASTCALL CalcPlayerScores(void) {
    __asm {
            sub esp, 0x120
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [gCurrent_net_game]
            mov ebp, 0
            mov eax, dword ptr [eax + 0x74]
            sub eax, 2
            je L0049ad3b
            sub eax, 5
            jne L0049ada1
            mov ecx, dword ptr [gIt_or_fox]
            cmp ecx, ebp
            jge L0049acb9
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            cmp edx, ebp
            mov dword ptr [gLast_lepper], ebp
            jle L0049ac64
            xor ecx, ecx
    L0049ac44:
            cmp ecx, 0xffffff2c
            je L0049ac59
            mov edi, dword ptr [ecx + gNet_players+0x94]
            lea esi, [edx - 1]
            cmp edi, esi
            je L0049ac9d
    L0049ac59:
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049ac44
    L0049ac64:
            dec edx
            xor ecx, ecx
            call IRandomBetween
            cmp eax, -1
            jne L0049ac9d
    L0049ac71:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov ecx, dword ptr [edx*4 + gNet_players+0xc8]
            cmp dword ptr [ecx + 0x1d4], ebp
            jne L0049ac9d
            mov edx, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            cmp eax, -1
            je L0049ac71
    L0049ac9d:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea ecx, [ecx*4 + gNet_players]
            call PlayerIsIt
            mov ecx, dword ptr [gIt_or_fox]
    L0049acb9:
            mov eax, dword ptr [gLast_lepper]
            cmp eax, ebp
            je L0049ada1
            cmp ecx, ebp
            jl L0049ada1
            mov eax, dword ptr [eax + 0xc8]
            lea edx, [ecx + ecx*2]
            fld dword ptr [eax + 0x4c]
            lea edx, [edx + edx*8]
            shl edx, 1
            fld dword ptr [eax + 0x50]
            fxch st(1)
            sub edx, ecx
            lea ecx, [edx*4 + gNet_players]
            mov ecx, dword ptr [edx*4 + gNet_players+0xc8]
            fsub dword ptr [ecx + 0x4c]
            fxch st(1)
            fsub dword ptr [ecx + 0x50]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ecx + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp qword ptr [gDOUBLE_0058a3f0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L0049ada1
            mov dword ptr [gLast_lepper], ebp
            jmp L0049ada1
    L0049ad3b:
            mov eax, dword ptr [gNumber_of_net_players]
            xor esi, esi
            xor edi, edi
            cmp eax, ebp
            jle L0049ad6a
            mov ecx, offset gNet_players+0x64
            mov edx, eax
    L0049ad4f:
            mov eax, dword ptr [ecx]
            cmp eax, esi
            jle L0049ad5b
            mov edi, esi
            mov esi, eax
            jmp L0049ad61
    L0049ad5b:
            cmp eax, edi
            jle L0049ad61
            mov edi, eax
    L0049ad61:
            add ecx, 0xd4
            dec edx
            jne L0049ad4f
    L0049ad6a:
            mov ecx, 1
            call GetRuntimeVariable
            lea ecx, [edi + esi]
            mov esi, dword ptr [gCount_smashable_race_targets]
            add ecx, esi
            sub ecx, eax
            mov eax, ecx
            cdq
            sub eax, edx
            mov edx, dword ptr [gCurrent_net_game]
            sar eax, 1
            inc eax
            mov dword ptr [gINT_0068d920], eax
            mov ecx, dword ptr [edx + 0x60]
            cmp eax, ecx
            jle L0049ada1
            mov dword ptr [gINT_0068d920], ecx
    L0049ada1:
            mov ebx, dword ptr [gNumber_of_net_players]
            xor edi, edi
            xor ecx, ecx
            cmp ebx, ebp
            mov dword ptr [esp + 0x18], 0x270f
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x10], ecx
            jle L0049b1df
            jmp L0049adc9
    L0049adc5:
            mov ecx, dword ptr [esp + 0x10]
    L0049adc9:
            lea eax, [ecx + ecx*2]
            lea esi, [eax + eax*8]
            shl esi, 1
            sub esi, ecx
            shl esi, 2
            mov eax, dword ptr [esi + gNet_players+0x18]
            mov ebx, dword ptr [esi + gNet_players+0xc8]
            cmp eax, ebp
            je L0049af3e
            cmp dword ptr [esp + 0x1c], eax
            jl L0049af3e
            cmp dword ptr [gRace_finished], ebp
            je L0049ae09
            cmp dword ptr [gRace_over_reason], -1
            jne L0049af3e
    L0049ae09:
            mov eax, dword ptr [gCurrent_net_game]
            mov dword ptr [esi + gNet_players+0x6c], ebp
            mov dword ptr [esi + gNet_players+0x18], ebp
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 2
            je L0049ae45
            cmp eax, 3
            je L0049ae45
            cmp eax, 4
            je L0049ae45
            mov ecx, dword ptr [esi + gNet_players+0x50]
            mov edx, dword ptr [esi + gNet_players+0x5c]
            push ecx
            mov ecx, offset gCurrent_race
            call SetInitialPosition
            jmp L0049ae5b
    L0049ae45:
            mov eax, dword ptr [ebx + 0x10]
            lea edx, [esi + gNet_players+0x98]
            add eax, 0x2c
            push edx
            push eax
            call BrMatrix34Copy
            add esp, 8
    L0049ae5b:
            mov ecx, ebx
            call StopCarSmokingInstantly
            mov ecx, ebx
            call CloseDownPowerUpsForCar
            mov ecx, ebx
            call InitialiseCar
            mov ecx, ebx
            call TotallyRepairACar
            cmp ebx, ebp
            je L0049ae95
            cmp dword ptr [ebx + 0xc], 8
            jne L0049ae95
            call PDGetTotalTime
            add eax, 0x7d0
            mov dword ptr [gTime_for_punishment], eax
            call EmptyInventory
    L0049ae95:
            mov ecx, ebx
            call SetFlipUpCar
            call GetRaceTime
            mov ecx, dword ptr [ebx + 8]
            add eax, 0x64
            xor edx, edx
            mov dword ptr [ecx + 0x49c], eax
            mov cl, 0x32
            mov dword ptr [gSynch_race_start], ebp
            mov dword ptr [gINT_0074b780], 1
            call NetBuildGuaranteedMessage
            mov edx, dword ptr [gProgram_state+0x28]
            mov edi, eax
            mov al, byte ptr [esp + 0x10]
            mov dword ptr [edi + 0x1c], edx
            mov dword ptr [esi + gNet_players+0x1c], ebp
            mov dword ptr [esi + gNet_players+0x70], ebp
            mov byte ptr [edi + 0x24], al
            mov ecx, dword ptr [esi + gNet_players+0x5c]
            shl ecx, 4
            mov edx, dword ptr [ecx + gCurrent_race+0xcf0]
            lea ecx, [edi + 0x26]
            mov eax, dword ptr [edx + 0x10]
            lea edx, [edi + 0x20]
            add eax, 0x2c
            push eax
            call CompressMatrix34
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, edi
            push ebp
            call NetGuaranteedSendMessageToAllPlayers
            cmp dword ptr [gProgram_state+0x28], ebp
            je L0049af20
            call SendCurrentPowerups
    L0049af20:
            cmp ebx, ebp
            je L0049af3e
            cmp dword ptr [ebx + 0xc], 8
            jne L0049af3e
            call CancelPendingCunningStunt
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [ecx + 0x58]
            mov dword ptr [gProgram_state], edx
    L0049af3e:
            mov eax, dword ptr [esi + gNet_players+0x1c]
            cmp eax, ebp
            je L0049afa9
            cmp dword ptr [esi + gNet_players+0x70], ebp
            jne L0049afa9
            mov ecx, dword ptr [esp + 0x1c]
            sub ecx, eax
            cmp ecx, 0x1f4
            jle L0049afa9
            mov ecx, 0xac
            call GetMiscString
            lea edx, [esi + gNet_players+0x28]
            push eax
            push edx
            lea eax, [esp + 0x38]
            push 0x659b50
            push eax
            call sprintf
            mov ecx, dword ptr [gCurrent_net_game]
            mov dword ptr [esi + gNet_players+0x1c], ebp
            mov dword ptr [esi + gNet_players+0x70], ebp
            add esp, 0x10
            cmp dword ptr [ecx + 0x74], 1
            jne L0049afa0
            dec dword ptr [esi + gNet_players+0x64]
    L0049afa0:
            lea ecx, [esp + 0x30]
            call NetSendHeadupToEverybody
    L0049afa9:
            mov ecx, ebx
            call SetKnackeredFlag
            cmp dword ptr [ebx + 0x1d4], ebp
            je L0049b0b6
            cmp dword ptr [esi + gNet_players+0x6c], ebp
            jne L0049b0b6
            xor edx, edx
            mov cl, 0x19
            mov dword ptr [esi + gNet_players+0x6c], 1
            call NetBuildGuaranteedMessage
            mov edx, dword ptr [esi + gNet_players+0x24]
            mov dword ptr [eax + 0x20], 0xffffffff
            mov dword ptr [eax + 0x1c], edx
            mov ecx, dword ptr [gCurrent_net_game]
            push ebp
            mov edx, eax
            call NetGuaranteedSendMessageToEverybody
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 7
            ja L0049b0b6
            jmp dword ptr [eax*4 + 0x49b4f4]
            mov edi, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            xor eax, eax
            cmp edi, ebp
            jle L0049b03a
            mov edx, offset gNet_players+0x6c
    L0049b024:
            cmp dword ptr [edx], ebp
            jne L0049b02f
            inc ecx
            mov dword ptr [esp + 0x20], eax
            xor ebp, ebp
    L0049b02f:
            inc eax
            add edx, 0xd4
            cmp eax, edi
            jl L0049b024
    L0049b03a:
            mov edi, dword ptr [esi + gNet_players+0x90]
            lea edx, [ecx*4]
            mov eax, offset gScores_for_places+0x14
            sub eax, edx
            mov edx, dword ptr [eax]
            add edi, edx
            cmp ecx, 1
            mov dword ptr [esi + gNet_players+0x90], edi
            jne L0049b068
            mov ecx, dword ptr [esp + 0x20]
            call DeclareWinner
            jmp L0049b0b6
    L0049b068:
            cmp ecx, ebp
            jg L0049b0b4
            mov eax, dword ptr [gNumber_of_net_players]
            xor ebp, ebp
            test eax, eax
            jle L0049b0b4
            mov edi, offset gNet_players+0x7c
    L0049b07c:
            mov edx, dword ptr [edi]
            mov cl, 0xa
            inc edx
            mov dword ptr [edi], edx
            xor edx, edx
            call NetBuildGuaranteedMessage
            mov dword ptr [eax + 0x1c], 9
            mov ecx, dword ptr [edi - 0x58]
            push 0
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            call NetGuaranteedSendMessageToPlayer
            mov eax, dword ptr [gNumber_of_net_players]
            inc ebp
            add edi, 0xd4
            cmp ebp, eax
            jl L0049b07c
    L0049b0b4:
            xor ebp, ebp
    L0049b0b6:
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            cmp eax, 7
            ja L0049b1c2
            jmp dword ptr [eax*4 + 0x49b514]
            cmp dword ptr [ebx + 0x1d4], ebp
            je L0049b0e6
            mov dword ptr [esi + gNet_players+0x64], 0xfff0bdc0
            jmp L0049b1c2
    L0049b0e6:
            mov ecx, ebx
            call GetAverageCrushLevel
            mov dword ptr [esi + gNet_players+0x64], eax
            jmp L0049b1c2
            mov eax, dword ptr [esi + gNet_players+0x64]
            mov ecx, dword ptr [gINT_0068d920]
            cmp eax, ecx
            jl L0049b1c2
            jmp L0049b148
            mov eax, dword ptr [esi + gNet_players+0x64]
            mov edi, dword ptr [gCurrent_race+0x8]
            xor ecx, ecx
            and eax, 0xffff
            cmp edi, ebp
            mov dword ptr [esi + gNet_players+0x64], eax
            mov edx, eax
            jle L0049b137
    L0049b12d:
            test al, 1
            je L0049b132
            inc ecx
    L0049b132:
            sar eax, 1
            dec edi
            jne L0049b12d
    L0049b137:
            mov eax, ecx
            shl eax, 0x10
            or eax, edx
            cmp ecx, ebp
            mov dword ptr [esi + gNet_players+0x64], eax
            jne L0049b1c2
    L0049b148:
            cmp dword ptr [gRace_finished], ebp
            jne L0049b1c2
            mov ecx, dword ptr [esp + 0x10]
            jmp L0049b1bd
            mov eax, dword ptr [esi + gNet_players+0x64]
            cmp eax, ebp
            jl L0049b1c2
            mov ecx, dword ptr [esp + 0x18]
            cmp eax, ecx
            jge L0049b178
            lea ecx, [esi + gNet_players]
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], ecx
            jmp L0049b1c2
    L0049b178:
            jne L0049b1c2
            mov dword ptr [esp + 0x14], ebp
            jmp L0049b1c2
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [gIt_or_fox]
            cmp ecx, eax
            jne L0049b1c2
            cmp dword ptr [gCountdown], ebp
            jne L0049b1c2
            cmp dword ptr [gRace_finished], ebp
            jne L0049b1c2
            mov edx, dword ptr [gFrame_period]
            mov edi, dword ptr [esi + gNet_players+0x64]
            mov eax, dword ptr [gCurrent_net_game]
            add edi, edx
            mov dword ptr [esi + gNet_players+0x64], edi
            mov esi, edi
            cmp esi, dword ptr [eax + 0x60]
            jl L0049b1c2
    L0049b1bd:
            call DeclareWinner
    L0049b1c2:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L0049adc5
            mov edi, dword ptr [esp + 0x14]
            mov ebx, ecx
    L0049b1df:
            mov ecx, dword ptr [gCurrent_net_game]
            cmp dword ptr [ecx + 0x74], 4
            jne L0049b339
            cmp edi, ebp
            je L0049b339
            cmp dword ptr [edi + 0x64], ebp
            jl L0049b339
            or ecx, 0xffffffff
            xor esi, esi
            xor eax, eax
            cmp ebx, ebp
            jle L0049b231
            mov edx, offset gNet_players
    L0049b210:
            cmp dword ptr [edx + 0x64], ebp
            jl L0049b226
            cmp edi, edx
            je L0049b226
            inc esi
            cmp ecx, -1
            mov ecx, eax
            je L0049b226
            mov ecx, 0xfffffffe
    L0049b226:
            inc eax
            add edx, 0xd4
            cmp eax, ebx
            jl L0049b210
    L0049b231:
            cmp esi, ebp
            je L0049b339
            mov edx, dword ptr [edi + 0xc8]
            mov eax, 1
            mov dword ptr [edx + 0x1d4], eax
            mov dword ptr [edi + 0x6c], eax
            lea eax, [esi*4]
            mov edx, offset gScores_for_places+0x14
            sub edx, eax
            mov dword ptr [edi + 0x64], 0xffffffff
            mov eax, dword ptr [edx]
            mov edx, dword ptr [edi + 0x90]
            add edx, eax
            cmp ecx, -1
            mov dword ptr [edi + 0x90], edx
            jne L0049b2cd
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebp
            jle L0049b339
            mov esi, offset gNet_players+0x7c
    L0049b28b:
            mov edx, dword ptr [esi]
            mov cl, 0xa
            inc edx
            mov dword ptr [esi], edx
            xor edx, edx
            call NetBuildGuaranteedMessage
            mov dword ptr [eax + 0x1c], 9
            mov ecx, dword ptr [esi - 0x58]
            push ebp
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            call NetGuaranteedSendMessageToPlayer
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L0049b28b
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x120
            ret
    L0049b2cd:
            cmp ecx, ebp
            jl L0049b2e1
            call DeclareWinner
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x120
            ret
    L0049b2e1:
            mov esi, dword ptr [edi + 0x24]
            xor edx, edx
            mov cl, 0x1b
            call NetBuildGuaranteedMessage
            mov dword ptr [eax + 0x1c], 2
            mov dword ptr [eax + 0x20], ebp
            mov dword ptr [eax + 0x24], ebp
            mov dword ptr [eax + 0x28], ebp
            mov dword ptr [eax + 0x2c], ebp
            mov ecx, dword ptr [gCurrent_net_game]
            push ebp
            push esi
            mov edx, eax
            call NetGuaranteedSendMessageToPlayer
            mov ecx, 0xb8
            call GetMiscString
            add edi, 0x28
            lea edx, [esp + 0x30]
            push eax
            push edi
            push 0x659b50
            push edx
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x30]
            call NetSendHeadupToEverybody
    L0049b339:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x120
            ret
            mov edx, dword ptr [esi + gNet_players+0x64]
            mov eax, dword ptr [gCurrent_race+0x8]
            sar edx, 0x10
            cmp edx, eax
            je L0049b39a
            lea edx, [eax - 1]
            xor ecx, ecx
            call IRandomBetween
            mov ecx, eax
            mov eax, dword ptr [esi + gNet_players+0x64]
            mov edx, 1
            shl edx, cl
            test edx, eax
            je L0049b38b
            mov edx, dword ptr [gCurrent_race+0x8]
    L0049b379:
            inc ecx
            cmp ecx, edx
            jl L0049b380
            xor ecx, ecx
    L0049b380:
            mov edi, 1
            shl edi, cl
            test edi, eax
            jne L0049b379
    L0049b38b:
            mov edx, 1
            shl edx, cl
            or edx, eax
            mov dword ptr [esi + gNet_players+0x64], edx
    L0049b39a:
            call GetTotalTime
            add eax, 0x1388
            mov dword ptr [esi + gNet_players+0x18], eax
            jmp L0049b0b6
            call GetTotalTime
            add eax, 0x1388
            mov dword ptr [esi + gNet_players+0x18], eax
            mov eax, dword ptr [esi + gNet_players+0x80]
            cmp eax, ebp
            jne L0049b0b6
            lea ecx, [esi + gNet_players]
            call PlayerIsInfected
            jmp L0049b0b6
            call GetTotalTime
            add eax, 0x1388
            mov ecx, dword ptr [gNumber_of_net_players]
            mov dword ptr [esi + gNet_players+0x18], eax
            mov eax, dword ptr [esi + gNet_players+0x64]
            cdq
            sub eax, edx
            sar eax, 1
            cmp ecx, 1
            mov dword ptr [esi + gNet_players+0x64], eax
            jle L0049b0b6
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [gIt_or_fox]
            cmp eax, edx
            jne L0049b0b6
            xor eax, eax
            cmp ecx, ebp
            mov dword ptr [gLast_lepper], ebp
            jle L0049b475
            mov ecx, offset gNet_players+0x94
    L0049b430:
            cmp eax, dword ptr [esp + 0x10]
            je L0049b443
            mov edx, dword ptr [gNumber_of_net_players]
            mov edi, dword ptr [ecx]
            dec edx
            cmp edi, edx
            je L0049b45a
    L0049b443:
            mov edx, dword ptr [gNumber_of_net_players]
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049b430
            xor ebp, ebp
            mov ecx, edx
            jmp L0049b475
    L0049b45a:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea ecx, [ecx*4 + gNet_players]
            call PlayerIsIt
            jmp L0049b0b4
    L0049b475:
            lea edx, [ecx - 1]
            xor ecx, ecx
            call IRandomBetween
            cmp eax, dword ptr [esp + 0x10]
            jne L0049b4b2
    L0049b485:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov ecx, dword ptr [edx*4 + gNet_players+0xc8]
            cmp dword ptr [ecx + 0x1d4], ebp
            jne L0049b4b2
            mov edx, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            dec edx
            call IRandomBetween
            cmp eax, dword ptr [esp + 0x10]
            je L0049b485
    L0049b4b2:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea ecx, [ecx*4 + gNet_players]
            call PlayerIsIt
            jmp L0049b0b6
            call GetTotalTime
            add eax, 0x1388
            mov dword ptr [esi + gNet_players+0x18], eax
            mov eax, dword ptr [esi + gNet_players+0x64]
            cdq
            sub eax, edx
            sar eax, 1
            mov dword ptr [esi + gNet_players+0x64], eax
            jmp L0049b0b6
            nop
            _emit 0x11
            _emit 0xb0
            _emit 0x49
            _emit 0x00
            _emit 0x9a
            _emit 0xb3
            _emit 0x49
            _emit 0x00
            _emit 0xcd
            _emit 0xb4
            _emit 0x49
            _emit 0x00
            _emit 0x44
            _emit 0xb3
            _emit 0x49
            _emit 0x00
            _emit 0x9a
            _emit 0xb3
            _emit 0x49
            _emit 0x00
            _emit 0x9a
            _emit 0xb3
            _emit 0x49
            _emit 0x00
            _emit 0xaf
            _emit 0xb3
            _emit 0x49
            _emit 0x00
            _emit 0xdd
            _emit 0xb3
            _emit 0x49
            _emit 0x00
            _emit 0xcf
            _emit 0xb0
            _emit 0x49
            _emit 0x00
            _emit 0xc2
            _emit 0xb1
            _emit 0x49
            _emit 0x00
            _emit 0xf8
            _emit 0xb0
            _emit 0x49
            _emit 0x00
            _emit 0x0e
            _emit 0xb1
            _emit 0x49
            _emit 0x00
            _emit 0x56
            _emit 0xb1
            _emit 0x49
            _emit 0x00
            _emit 0xc2
            _emit 0xb1
            _emit 0x49
            _emit 0x00
            _emit 0xc2
            _emit 0xb1
            _emit 0x49
            _emit 0x00
            _emit 0x80
            _emit 0xb1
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
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
