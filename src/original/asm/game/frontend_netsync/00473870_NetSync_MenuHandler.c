/* Original assembly of NetSync_MenuHandler. frontend_netsync.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00473870
int C2_NAKED C2_HOOK_FASTCALL NetSync_MenuHandler(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x94
            mov eax, dword ptr [gProgram_state+0xa4]
            push ebx
            push ebp
            mov ebx, ecx
            push esi
            cmp eax, 2
            push edi
            mov dword ptr [esp + 0x18], ebx
            jne L0047389a
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L0047389a:
            mov ebp, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [gTyping_slot], 0xffffffff
            call EdgeTriggerModeOn
            call KillSplashScreen
            call PollKeys
            call EdgeTriggerModeOff
            call PDAnyKeyDown
            xor edi, edi
            cmp eax, -1
            je L004738df
            cmp eax, 4
            je L004738df
            mov dword ptr [gMouse_in_use], edi
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L004738df:
            call EdgeTriggerModeOn
            mov eax, dword ptr [gMouse_in_use]
            mov dword ptr [esp + 0x10], edi
            cmp eax, edi
            je L0047393d
            call PDGetTotalTime
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x20]
            mov dword ptr [gFrontend_time_last_input], eax
            call GetMousePosition
            call EitherMouseButtonDown
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [esp + 0x1c]
            push eax
            call GetItemAtMousePos
            cmp eax, -1
            mov dword ptr [gFrontend_selected_item_index], eax
            mov dword ptr [esp + 0x14], eax
            jne L0047393d
            mov dword ptr [gFrontend_selected_item_index], 0x63
    L0047393d:
            mov ecx, 0x48
            call PDKeyDown
            test eax, eax
            jne L0047395d
            mov ecx, 0x59
            call PDKeyDown
            test eax, eax
            je L004739f1
    L0047395d:
            mov ecx, dword ptr [gFrontend_selected_item_index]
            lea eax, [ecx - 1]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp eax, edi
            jl L00473998
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea edx, [edx + edx*2]
            lea edx, [eax + edx*2]
            lea edx, [ecx + edx*8 + 0x15c]
    L00473984:
            cmp dword ptr [edx - 4], edi
            jle L0047398d
            cmp dword ptr [edx], edi
            jne L004739a9
    L0047398d:
            dec eax
            sub edx, 0x158
            cmp eax, edi
            jge L00473984
    L00473998:
            mov edx, dword ptr [ecx + 0x104]
            call FindPrevActiveItem
            mov ecx, dword ptr [gCurrent_frontend_spec]
    L004739a9:
            mov edx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            cmp edx, edi
            jne L004739f1
            cmp eax, dword ptr [ecx + 0x87a4]
            jl L004739f1
            cmp eax, dword ptr [ecx + 0x87a8]
            jg L004739f1
            mov ecx, ebx
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [ebx + ecx*8 + 0x134]
            cmp eax, edi
            je L004739f1
            mov ecx, ebx
            call eax
    L004739f1:
            mov ecx, 0x49
            call PDKeyDown
            test eax, eax
            jne L00473a11
            mov ecx, 0x53
            call PDKeyDown
            test eax, eax
            je L00473aab
    L00473a11:
            mov edx, dword ptr [ebx + 0x104]
            mov eax, dword ptr [gFrontend_selected_item_index]
            dec edx
            cmp eax, edx
            jge L00473eee
            mov esi, dword ptr [gCurrent_frontend_spec]
            inc eax
            mov ecx, dword ptr [esi + 0x104]
            lea edx, [ecx - 1]
            cmp eax, edx
            jg L00473a61
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            lea ecx, [esi + ecx*8 + 0x15c]
    L00473a4d:
            cmp dword ptr [ecx - 4], edi
            jle L00473a56
            cmp dword ptr [ecx], edi
            jne L00473a63
    L00473a56:
            inc eax
            add ecx, 0x158
            cmp eax, edx
            jle L00473a4d
    L00473a61:
            xor eax, eax
    L00473a63:
            mov ecx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            cmp ecx, edi
            jne L00473aab
            cmp eax, dword ptr [esi + 0x87a4]
            jl L00473aab
            cmp eax, dword ptr [esi + 0x87a8]
            jg L00473aab
            mov ecx, ebx
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov eax, dword ptr [ebx + eax*8 + 0x134]
            cmp eax, edi
            je L00473aab
            mov ecx, ebx
            call eax
    L00473aab:
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L00473d84
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            jne L00473d84
            cmp dword ptr [esp + 0x10], 1
            jne L00473ae1
            cmp dword ptr [esp + 0x14], -1
            jne L00473d84
    L00473ae1:
            call ServiceGame
            mov dword ptr [esp + 0x10], edi
            call PDGetTotalTime
            mov edx, dword ptr [gNumber_of_net_players]
            mov esi, eax
            xor eax, eax
            cmp edx, edi
            jle L00473b2c
            mov ebp, dword ptr [gThis_net_player_index]
            mov ecx, offset gNet_players+0x48
    L00473b08:
            cmp eax, ebp
            je L00473b21
            mov edi, esi
            sub edi, dword ptr [ecx - 0x34]
            cmp edi, 0xea60
            jbe L00473b1f
            mov dword ptr [ecx], 5
    L00473b1f:
            xor edi, edi
    L00473b21:
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L00473b08
    L00473b2c:
            cmp dword ptr [gNet_mode], 3
            jne L00473b5a
            cmp dword ptr [gLast_host_query], edi
            jne L00473b5a
            xor edx, edx
            mov cl, 0xe
            call NetBuildGuaranteedMessage
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            push edi
            call NetGuaranteedSendMessageToHost
            mov dword ptr [gLast_host_query], esi
    L00473b5a:
            mov ecx, 1
            call NetPlayerStatusChanged
            mov ecx, dword ptr [gNumber_of_net_players]
            mov dword ptr [esp + 0x14], edi
            cmp ecx, edi
            jle L00473c1d
            mov ebp, offset gNet_players+0x28
            add ebx, 0x142c
            jmp L00473b85
    L00473b83:
            xor edi, edi
    L00473b85:
            mov dword ptr [ebx - 0x1020], 1
            mov dword ptr [ebx], 1
            mov dword ptr [ebx - 0x1024], edi
            mov dword ptr [ebx - 4], edi
            cmp dword ptr [ebp - 8], edi
            jne L00473bca
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebx - 0xff3]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            jmp L00473bea
    L00473bca:
            mov ecx, 0x9a
            call IString_Get
            lea ecx, [ebx - 0xff3]
            push eax
            push ebp
            push offset gMatchString_00655b34
            push ecx
            call sprintf
            add esp, 0x10
    L00473bea:
            cmp dword ptr [ebp + 0x20], 1
            jne L00473bf4
            inc dword ptr [esp + 0x10]
    L00473bf4:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            add ebx, 0x158
            add ebp, 0xd4
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00473b83
            mov ebx, dword ptr [esp + 0x18]
            xor edi, edi
    L00473c1d:
            cmp ecx, 0xc
            jge L00473c5c
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov edx, 0xc
            sub edx, ecx
            lea eax, [ebx + eax*8 + 0x142c]
    L00473c3d:
            mov dword ptr [eax - 0x1020], edi
            mov dword ptr [eax], edi
            mov dword ptr [eax - 0x1024], edi
            mov dword ptr [eax - 4], edi
            add eax, 0x158
            dec edx
            jne L00473c3d
            mov ecx, dword ptr [gNumber_of_net_players]
    L00473c5c:
            cmp dword ptr [gNet_mode], 2
            jne L00473c92
            cmp dword ptr [esp + 0x10], ecx
            jne L00473c92
            cmp ecx, 1
            jle L00473c92
            cmp dword ptr [gNo_races_yet], edi
            je L00473c7d
            cmp ecx, 0xc
            jne L00473c92
    L00473c7d:
            call SignalToStartRace
            mov ecx, dword ptr [gNumber_of_net_players]
            mov dword ptr [gStart_race_sent], 1
    L00473c92:
            xor ebx, ebx
            cmp ecx, edi
            jle L00473cf5
            mov ecx, dword ptr [esp + 0x18]
            mov edi, offset gNet_players+0x48
            mov esi, 0x60
            lea ebp, [ecx + 0x3f0]
    L00473cac:
            mov ecx, dword ptr [edi + 4]
            lea edx, [esi + 3]
            push edx
            mov edx, 0x73
            call DrawThisCarIconNow
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [edi]
            push 1
            push 1
            push eax
            push esi
            add ecx, 0x4d
            call GetMiscString
            mov ecx, eax
            mov edx, 0x208
            call SolidPolyFontText
            mov eax, dword ptr [gNumber_of_net_players]
            inc ebx
            add ebp, 0x158
            add esi, 0x1a
            add edi, 0xd4
            cmp ebx, eax
            jl L00473cac
    L00473cf5:
            cmp dword ptr [gNet_mode], 2
            je L00473d43
            mov ecx, 0xfa
            call IString_Get
            lea ecx, [esp + 0x24]
            push eax
            push offset gMatchString_00655b28
            push ecx
            call sprintf
            mov edx, dword ptr [esp + 0x24]
            add esp, 0xc
            lea ecx, [ebx + ebx*2]
            mov eax, dword ptr [edx + 0x3f0]
            push 1
            lea edx, [ebx + ecx*4]
            push 2
            push eax
            lea ecx, [esp + 0x30]
            lea eax, [edx + edx + 0x60]
            mov edx, 0x140
            push eax
            call SolidPolyFontText
    L00473d43:
            mov ecx, dword ptr [esp + 0x18]
            call FuckWithWidths
            mov eax, dword ptr [gFrontend_leave_current_menu]
            test eax, eax
            jne L00473d74
            mov eax, dword ptr [gStart_race_sent]
            test eax, eax
            jne L00473d74
            cmp dword ptr [gProgram_state+0xa4], 4
            je L00473d74
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L00473d74:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L00473d84:
            mov eax, ebp
            shl eax, 3
            sub eax, ebp
            lea ecx, [eax + eax*2]
            lea edx, [ebp + ecx*2]
            mov ecx, ebx
            mov esi, dword ptr [ebx + edx*8 + 0x13c]
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            lea eax, [ebx + edx*8]
            mov edx, dword ptr [ebx + edx*8 + 0x13c]
            cmp edx, 2
            jne L00473dd2
            mov eax, 2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L00473dd2:
            mov eax, dword ptr [eax + 0x134]
            cmp eax, edi
            je L00473de8
            mov ecx, ebx
            call eax
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov esi, eax
    L00473de8:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            cmp dword ptr [ebx + edx*8 + 0x138], edi
            je L00473ee1
            mov eax, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov dword ptr [eax + 0x118], ecx
            mov eax, dword ptr [gCurrent_frontend_spec]
            cmp dword ptr [eax + 0x8790], edi
            jle L00473e3d
            xor ecx, ecx
    L00473e1e:
            mov ebp, dword ptr [eax + ecx + 0x87a0]
            inc edx
            mov dword ptr [eax + ecx + 0x87c0], ebp
            mov eax, dword ptr [gCurrent_frontend_spec]
            add ecx, 0x34
            cmp edx, dword ptr [eax + 0x8790]
            jl L00473e1e
    L00473e3d:
            mov ecx, ebx
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [ebx + eax*8 + 0x138]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [ebx + 0x114]
            cmp edx, eax
            je L00473e85
            mov dword ptr [edx + 0x114], ebx
            mov edx, dword ptr [gCurrent_frontend_spec]
    L00473e85:
            mov ecx, ebx
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp ecx, offset gFrontend_QUIT
            jne L00473ea2
            mov dword ptr [gFrontend_selected_item_index], edi
            jmp L00473eae
    L00473ea2:
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
    L00473eae:
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            cmp eax, edi
            jle L00473edc
            xor eax, eax
    L00473ebc:
            mov edi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], edi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L00473ebc
    L00473edc:
            call UpdateScrollPositions
    L00473ee1:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x94
            ret
    L00473eee:
            mov esi, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [gFrontend_selected_item_index], 0xffffffff
            xor ecx, ecx
            mov eax, dword ptr [esi + 0x104]
            lea edx, [eax - 1]
            cmp edx, edi
            jl L00473a61
            lea eax, [esi + 0x15c]
    L00473f17:
            cmp dword ptr [eax - 4], edi
            jle L00473f20
            cmp dword ptr [eax], edi
            jne L00473f2f
    L00473f20:
            inc ecx
            add eax, 0x158
            cmp ecx, edx
            jle L00473f17
            jmp L00473a61
    L00473f2f:
            mov eax, ecx
            jmp L00473a63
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
