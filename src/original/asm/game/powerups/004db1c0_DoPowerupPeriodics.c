/* Original assembly of DoPowerupPeriodics. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004db1c0
void C2_NAKED C2_HOOK_FASTCALL DoPowerupPeriodics(tU32 pFrame_period) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x18], ecx
            call GetTotalTime
            mov esi, eax
            mov eax, dword ptr [gNext_goody_time]
            xor ebp, ebp
            mov dword ptr [esp + 0x14], esi
            cmp eax, ebp
            mov ebx, 2
            jne L004db200
            mov edx, dword ptr [gNet_powerup_time_between_goodies_max]
            mov ecx, dword ptr [gNet_powerup_time_between_goodies_min]
            call IRandomBetween
            add eax, esi
            mov dword ptr [gNext_goody_time], eax
            jmp L004db262
    L004db200:
            cmp dword ptr [gNet_mode], ebp
            je L004db262
            cmp dword ptr [gRace_finished], ebp
            jne L004db262
            cmp dword ptr [gProgram_state+0x280], ebp
            jne L004db262
            mov ecx, dword ptr [gCurrent_net_game]
            cmp dword ptr [ecx + 0x68], ebp
            je L004db262
            cmp esi, eax
            jbe L004db262
            mov edx, dword ptr [gNet_powerup_time_between_goodies_max]
            mov ecx, dword ptr [gNet_powerup_time_between_goodies_min]
            call IRandomBetween
            mov edx, dword ptr [gNet_count_powerup_goodies]
            add eax, esi
            push ebp
            push ebx
            dec edx
            xor ecx, ecx
            mov dword ptr [gNext_goody_time], eax
            call IRandomBetween
            mov ecx, dword ptr [gNet_powerup_goodies]
            mov edx, dword ptr [ecx + eax*4]
            mov ecx, offset gProgram_state+0xac
            call GotPowerupEarwig
    L004db262:
            cmp dword ptr [gNet_mode], ebp
            je L004db28e
            mov eax, dword ptr [gCount_cloaked_cars]
            xor esi, esi
            cmp eax, ebp
            jle L004db28e
            mov edi, offset gCloaked_cars
    L004db27a:
            mov ecx, dword ptr [edi]
            call DoCamouflageThing
            mov eax, dword ptr [gCount_cloaked_cars]
            inc esi
            add edi, 4
            cmp esi, eax
            jl L004db27a
    L004db28e:
            mov eax, dword ptr [gNumber_of_powerups]
            mov dword ptr [esp + 0x10], ebp
            cmp eax, ebp
            jle L004db4b4
            mov edx, dword ptr [gPowerup_array]
            lea edi, [edx + 0x40]
    L004db2a8:
            cmp dword ptr [edi - 0x3c], ebp
            je L004db497
            mov eax, dword ptr [edi - 0x40]
            lea esi, [edi - 0x40]
            cmp eax, ebx
            jne L004db399
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edi - 0x34]
            cmp eax, ecx
            jb L004db399
            cmp dword ptr [edi - 0xc], ebp
            jne L004db399
            mov eax, dword ptr [edi]
            cmp eax, ebp
            je L004db2e4
            mov edx, dword ptr [edi + 0xc]
            mov ecx, esi
            call eax
    L004db2e4:
            test byte ptr [edi - 8], 0x80
            je L004db2f4
            mov edx, dword ptr [edi + 0xc]
            mov ecx, esi
            call ARPowerupLose
    L004db2f4:
            cmp dword ptr [gNet_mode], ebp
            je L004db33e
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            push ebp
            mov dword ptr [ecx + 0x28], ebx
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [ecx + 0x1c], edx
            mov eax, dword ptr [gPowerup_array]
            mov edx, esi
            sub edx, eax
            mov eax, 0x2fa0be83
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [ecx + 0x20], edx
            mov edx, ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetGuaranteedSendMessageToAllPlayers
    L004db33e:
            mov edx, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            sub esi, edx
            imul esi
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [edx*4 + gProgram_state+0x17bc], ebp
            mov eax, dword ptr [edi - 0xc]
            cmp eax, ebp
            jne L004db483
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004db483
            mov ecx, offset gPickedup_powerups
    L004db37e:
            lea esi, [edi - 0x40]
            cmp esi, dword ptr [ecx]
            je L004db45e
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004db37e
            mov dword ptr [edi - 0x3c], ebp
            jmp L004db497
    L004db399:
            cmp dword ptr [edi - 0x18], ebp
            jne L004db488
            cmp dword ptr [edi - 0xc], ebp
            jne L004db488
            mov eax, dword ptr [edi]
            cmp eax, ebp
            je L004db3b8
            mov edx, dword ptr [edi + 0xc]
            mov ecx, esi
            call eax
    L004db3b8:
            test byte ptr [edi - 8], 0x80
            je L004db3c8
            mov edx, dword ptr [edi + 0xc]
            mov ecx, esi
            call ARPowerupLose
    L004db3c8:
            cmp dword ptr [gNet_mode], ebp
            je L004db412
            xor edx, edx
            mov cl, 0x16
            call NetBuildGuaranteedMessage
            mov ecx, eax
            push ebp
            mov dword ptr [ecx + 0x28], ebx
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [ecx + 0x1c], edx
            mov eax, dword ptr [gPowerup_array]
            mov edx, esi
            sub edx, eax
            mov eax, 0x2fa0be83
            imul edx
            sar edx, 5
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov dword ptr [ecx + 0x20], edx
            mov edx, ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetGuaranteedSendMessageToAllPlayers
    L004db412:
            mov edx, dword ptr [gPowerup_array]
            mov eax, 0x2fa0be83
            sub esi, edx
            imul esi
            sar edx, 5
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov dword ptr [edx*4 + gProgram_state+0x17bc], ebp
            mov eax, dword ptr [edi - 0xc]
            cmp eax, ebp
            jne L004db483
            mov edx, dword ptr [gNumber_of_icons]
            xor eax, eax
            cmp edx, ebp
            jle L004db483
            mov ecx, offset gPickedup_powerups
    L004db44a:
            lea esi, [edi - 0x40]
            cmp esi, dword ptr [ecx]
            je L004db45e
            inc eax
            add ecx, 0x14
            cmp eax, edx
            jl L004db44a
            mov dword ptr [edi - 0x3c], ebp
            jmp L004db497
    L004db45e:
            lea esi, [eax + eax*4]
            shl esi, 2
            mov dword ptr [esi + gPickedup_powerups+0x4], 3
            mov dword ptr [esi + gPickedup_powerups+0x8], 0xffffffff
            call GetTotalTime
            mov dword ptr [esi + gPickedup_powerups+0xc], eax
    L004db483:
            mov dword ptr [edi - 0x3c], ebp
            jmp L004db497
    L004db488:
            mov eax, dword ptr [edi + 4]
            cmp eax, ebp
            je L004db497
            mov edx, dword ptr [esp + 0x18]
            mov ecx, esi
            call eax
    L004db497:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_powerups]
            inc eax
            add edi, 0xac
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L004db2a8
    L004db4b4:
            mov eax, dword ptr [gInventory_selected]
            cmp eax, ebp
            jl L004db615
            cmp dword ptr [gCountdown], ebp
            jne L004db615
            cmp dword ptr [gRace_finished], ebp
            jne L004db615
            cmp dword ptr [gProgram_state+0x280], ebp
            jne L004db615
            mov ecx, dword ptr [eax*4 + gInventory]
            mov edi, 1
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [gPowerup_array]
            lea esi, [ecx + eax*4]
            mov eax, dword ptr [gINT_006a0a5c]
            cmp eax, ebp
            mov ecx, 0x3d
            je L004db524
            call KeyIsDown
            mov dword ptr [gINT_006a0a5c], eax
            jmp L004db5eb
    L004db524:
            call KeyIsDown
            mov ecx, dword ptr [gINT_006a0a6c]
            cmp eax, ecx
            je L004db5eb
            cmp ecx, ebp
            jne L004db61d
            cmp dword ptr [gProgram_state+0x280], ebp
            jne L004db61d
            mov edx, dword ptr [gInventory_selected]
            mov eax, dword ptr [gNet_mode]
            cmp eax, ebp
            mov dword ptr [gINT_006a0a6c], edi
            mov edx, dword ptr [edx*4 + gInventory]
            je L004db57d
            mov eax, offset gProgram_state+0xac
            test eax, eax
            je L004db57d
            cmp dword ptr [gProgram_state+0xb8], 8
            jne L004db57d
            mov eax, edi
            jmp L004db57f
    L004db57d:
            xor eax, eax
    L004db57f:
            push ebp
            push edi
            push eax
            mov ecx, offset gProgram_state+0xac
            call GotPowerupX
            test eax, eax
            jl L004db5eb
            cmp dword ptr [esi + 0x34], ebp
            jge L004db5ee
            mov eax, dword ptr [esi + 0x30]
            inc eax
            mov dword ptr [esi + 0x30], eax
            js L004db5eb
            mov edx, edi
            mov ecx, esi
            call LosePowerupX
            mov ecx, dword ptr [gInventory_selected]
            or eax, 0xffffffff
            mov dword ptr [gInventory_selected], eax
            mov dword ptr [gINT_006a0a5c], edi
            mov dword ptr [ecx*4 + gInventory], eax
            xor ecx, ecx
            mov eax, offset gInventory
    L004db5c9:
            cmp dword ptr [eax], ebp
            jge L004db5da
            add eax, 4
            inc ecx
            cmp eax, offset gFizzle_in
            jl L004db5c9
            jmp L004db5eb
    L004db5da:
            mov dword ptr [gInventory_selected], ecx
            jmp L004db5eb
    L004db5e2:
            mov edx, edi
            mov ecx, esi
            call LosePowerupX
    L004db5eb:
            cmp dword ptr [esi + 0x34], ebp
    L004db5ee:
            jle L004db615
            cmp dword ptr [gINT_006a0a6c], ebp
            je L004db615
            mov edx, dword ptr [gFrame_period]
            mov ecx, dword ptr [esi + 0x30]
            sub ecx, edx
            mov eax, ecx
            mov dword ptr [esi + 0x30], ecx
            cmp eax, ebp
            jg L004db615
            mov edx, edi
            mov ecx, esi
            call KeyboardPowerupFinished
    L004db615:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L004db61d:
            mov dword ptr [gINT_006a0a6c], ebp
            jmp L004db5e2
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
