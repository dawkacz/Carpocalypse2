/* Original assembly of FRONTEND_NetworkJoinMenuHandler. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00469320
int C2_NAKED C2_HOOK_FASTCALL FRONTEND_NetworkJoinMenuHandler(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [gFrontend_selected_item_index]
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [gTyping_slot], 0xffffffff
            call EdgeTriggerModeOn
            call KillSplashScreen
            mov eax, dword ptr [gTyping]
            test eax, eax
            je L004693d7
            call ProcessInputString
            mov ecx, ebx
            mov esi, eax
            call FuckWithWidths
            test esi, esi
            jge L00469710
            mov ecx, ebx
            call ToggleTyping
            mov eax, dword ptr [gTyping]
            test eax, eax
            jne L00469710
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            or ecx, 0xffffffff
            lea edx, [ebx + eax*8 + 0x189]
            xor eax, eax
            mov edi, edx
            repne scasb
            not ecx
            dec ecx
            je L00469710
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gProgram_state+0x1a10
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            call SaveOptions
            jmp L00469710
    L004693d7:
            call PollKeys
            call EdgeTriggerModeOff
            call PDAnyKeyDown
            cmp eax, -1
            je L00469404
            cmp eax, 4
            je L00469404
            mov dword ptr [gMouse_in_use], 0
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L00469404:
            call EdgeTriggerModeOn
            mov eax, dword ptr [gMouse_in_use]
            xor ebp, ebp
            test eax, eax
            je L00469461
            call PDGetTotalTime
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x18]
            mov dword ptr [gFrontend_time_last_input], eax
            call GetMousePosition
            call EitherMouseButtonDown
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov ebp, eax
            mov eax, dword ptr [esp + 0x14]
            push eax
            call GetItemAtMousePos
            mov edi, eax
            cmp edi, -1
            je L00469455
            mov dword ptr [gFrontend_selected_item_index], edi
            jmp L00469465
    L00469455:
            mov dword ptr [gFrontend_selected_item_index], 0x15
            jmp L00469465
    L00469461:
            mov edi, dword ptr [esp + 0x1c]
    L00469465:
            mov ecx, 0x48
            call PDKeyDown
            test eax, eax
            jne L00469485
            mov ecx, 0x59
            call PDKeyDown
            test eax, eax
            je L0046951c
    L00469485:
            mov ecx, dword ptr [gFrontend_selected_item_index]
            lea eax, [ecx - 1]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            test eax, eax
            jl L004694c3
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea edx, [edx + edx*2]
            lea edx, [eax + edx*2]
            lea edx, [ecx + edx*8 + 0x15c]
    L004694ac:
            mov esi, dword ptr [edx - 4]
            test esi, esi
            jle L004694b8
            cmp dword ptr [edx], 0
            jne L004694d4
    L004694b8:
            dec eax
            sub edx, 0x158
            test eax, eax
            jge L004694ac
    L004694c3:
            mov edx, dword ptr [ecx + 0x104]
            call FindPrevActiveItem
            mov ecx, dword ptr [gCurrent_frontend_spec]
    L004694d4:
            mov edx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            test edx, edx
            jne L0046951c
            cmp eax, dword ptr [ecx + 0x87a4]
            jl L0046951c
            cmp eax, dword ptr [ecx + 0x87a8]
            jg L0046951c
            mov ecx, ebx
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [ebx + ecx*8 + 0x134]
            test eax, eax
            je L0046951c
            mov ecx, ebx
            call eax
    L0046951c:
            mov ecx, 0x49
            call PDKeyDown
            test eax, eax
            jne L0046953c
            mov ecx, 0x53
            call PDKeyDown
            test eax, eax
            je L00469614
    L0046953c:
            mov edx, dword ptr [ebx + 0x104]
            mov eax, dword ptr [gFrontend_selected_item_index]
            dec edx
            cmp eax, edx
            jge L0046958e
            mov esi, dword ptr [gCurrent_frontend_spec]
            inc eax
            mov ecx, dword ptr [esi + 0x104]
            lea edx, [ecx - 1]
            cmp eax, edx
            jg L0046958a
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            lea ecx, [esi + ecx*8 + 0x15c]
    L00469574:
            cmp dword ptr [ecx - 4], 0
            jle L0046957f
            cmp dword ptr [ecx], 0
            jne L004695cc
    L0046957f:
            inc eax
            add ecx, 0x158
            cmp eax, edx
            jle L00469574
    L0046958a:
            xor eax, eax
            jmp L004695cc
    L0046958e:
            mov esi, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [gFrontend_selected_item_index], 0xffffffff
            xor ecx, ecx
            mov eax, dword ptr [esi + 0x104]
            lea edx, [eax - 1]
            test edx, edx
            jl L004695c8
            lea eax, [esi + 0x15c]
    L004695b3:
            cmp dword ptr [eax - 4], 0
            jle L004695be
            cmp dword ptr [eax], 0
            jne L004695ca
    L004695be:
            inc ecx
            add eax, 0x158
            cmp ecx, edx
            jle L004695b3
    L004695c8:
            xor ecx, ecx
    L004695ca:
            mov eax, ecx
    L004695cc:
            mov ecx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            test ecx, ecx
            jne L00469614
            cmp eax, dword ptr [esi + 0x87a4]
            jl L00469614
            cmp eax, dword ptr [esi + 0x87a8]
            jg L00469614
            mov ecx, ebx
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov eax, dword ptr [ebx + eax*8 + 0x134]
            test eax, eax
            je L00469614
            mov ecx, ebx
            call eax
    L00469614:
            mov ecx, 0x3f
            call PDKeyDown
            test eax, eax
            je L004696de
            call ShutdownNetIfRequired
            mov eax, dword ptr [gValid_stashed_save_game]
            test eax, eax
            je L00469659
            push -1
            mov edx, offset gNumber_of_races
            mov ecx, offset gRace_list
            call LoadRaces
            mov ecx, offset gStashed_save_game
            call DoLoadGame2
            mov dword ptr [gValid_stashed_save_game], 0
    L00469659:
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov edx, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [ecx + 0x118], edx
            mov ecx, ebx
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [ebx + 0x114]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov ecx, ebx
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov eax, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], eax
            mov eax, dword ptr [ecx + 0x8790]
            test eax, eax
            jle L004696cf
            xor eax, eax
    L004696af:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L004696af
    L004696cf:
            call UpdateScrollPositions
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004696de:
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L00469880
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            jne L00469880
            cmp ebp, 1
            jne L00469710
            cmp edi, -1
            jne L00469880
    L00469710:
            call ServiceGame
            xor esi, esi
            call PossibleService
            mov eax, offset gGames_to_join
    L00469721:
            cmp dword ptr [eax], 0
            je L0046972b
            mov esi, 1
    L0046972b:
            add eax, 8
            cmp eax, offset gINT_00688748
            jl L00469721
            test esi, esi
            je L004697fb
            mov ebp, dword ptr [ebx + 0x880c]
            mov eax, dword ptr [ebx + 0x8810]
            cmp ebp, eax
            jg L004697eb
            lea ecx, [ebp + 1]
            lea edi, [ebp*8]
            mov eax, ecx
            lea ebx, [ebp*8]
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [esp + 0x10]
            lea esi, [ecx + eax*8]
    L00469776:
            mov eax, edi
            sub eax, ebx
            mov ecx, dword ptr [eax + gGames_to_join+0x4]
            test ecx, ecx
            je L004697b9
            mov eax, edi
            sub eax, ebx
            mov ecx, dword ptr [eax + gGames_to_join]
            test ecx, ecx
            je L004697b9
            mov eax, edi
            sub eax, ebx
            mov edx, dword ptr [eax + gGames_to_join]
            lea eax, [esi + 0x31]
            add edx, 0xe
            push edx
            push offset gMatchData_006556fc
            push eax
            call sprintf
            add esp, 0xc
            mov dword ptr [esi], 1
            jmp L004697d5
    L004697b9:
            push 0x58f640
            lea ecx, [esi + 0x31]
            push offset gMatchData_006556fc
            push ecx
            call sprintf
            add esp, 0xc
            mov dword ptr [esi], 0xffffffff
    L004697d5:
            mov edx, dword ptr [esp + 0x10]
            inc ebp
            add edi, 8
            add esi, 0x158
            cmp ebp, dword ptr [edx + 0x8810]
            jle L00469776
    L004697eb:
            mov ebx, dword ptr [esp + 0x10]
            mov dword ptr [ebx + 0x2850], 1
            jmp L00469864
    L004697fb:
            mov ecx, 0xfd
            call IString_Get
            push eax
            lea eax, [ebx + 0x1c69]
            push offset gMatchData_006556fc
            push eax
            call sprintf
            _emit 0x66
        _emit 0x8b
        _emit 0x0d
        _emit 0x40
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            add esp, 0xc
            mov word ptr [ebx + 0x1dc1], cx
            _emit 0x66
        _emit 0x8b
        _emit 0x15
        _emit 0x40
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            mov word ptr [ebx + 0x1f19], dx
            _emit 0x66
        _emit 0xa1
        _emit 0x40
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            mov word ptr [ebx + 0x2071], ax
            or eax, 0xffffffff
            mov dword ptr [ebx + 0x2850], eax
            mov dword ptr [ebx + 0x1c38], eax
            mov dword ptr [ebx + 0x1d90], eax
            mov dword ptr [ebx + 0x1ee8], eax
            mov dword ptr [ebx + 0x2040], eax
    L00469864:
            mov ecx, ebx
            call FuckWithWidths
            mov ecx, dword ptr [gFrontend_leave_current_menu]
            xor eax, eax
            test ecx, ecx
            setne al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L00469880:
            mov ecx, ebx
            call ToggleSelection
            mov eax, dword ptr [gMouse_in_use]
            mov esi, dword ptr [gCurrent_frontend_spec]
            test eax, eax
            mov eax, dword ptr [gFrontend_selected_item_index]
            jne L004698b5
            cmp eax, dword ptr [esi + 0x87a4]
            jl L004698b5
            cmp eax, dword ptr [esi + 0x87a8]
            jg L004698b5
            mov eax, 0x15
            mov dword ptr [gFrontend_selected_item_index], eax
    L004698b5:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [ebx + edx*8 + 0x13c]
            cmp ecx, 2
            lea edx, [ebx + edx*8]
            jne L004698db
            mov eax, ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004698db:
            cmp ecx, 1
            jne L004698e6
            mov dword ptr [gFrontend_leave_current_menu], ecx
    L004698e6:
            mov edx, dword ptr [edx + 0x134]
            test edx, edx
            je L00469903
            mov ecx, ebx
            call edx
            mov esi, dword ptr [gCurrent_frontend_spec]
            mov edi, eax
            mov eax, dword ptr [gFrontend_selected_item_index]
            jmp L0046991b
    L00469903:
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, edx
            shl ecx, 3
            sub ecx, edx
            lea ecx, [ecx + ecx*2]
            lea edx, [edx + ecx*2]
            mov edi, dword ptr [ebx + edx*8 + 0x13c]
    L0046991b:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [ebx + edx*8 + 0x138]
            test ecx, ecx
            je L00469a17
            mov dword ptr [esi + 0x118], eax
            mov eax, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov ecx, dword ptr [eax + 0x8790]
            test ecx, ecx
            jle L0046996f
            xor ecx, ecx
    L00469950:
            mov esi, dword ptr [eax + ecx + 0x87a0]
            inc edx
            mov dword ptr [eax + ecx + 0x87c0], esi
            mov eax, dword ptr [gCurrent_frontend_spec]
            add ecx, 0x34
            cmp edx, dword ptr [eax + 0x8790]
            jl L00469950
    L0046996f:
            mov ecx, ebx
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov ecx, dword ptr [ebx + ecx*8 + 0x138]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [ebx + 0x114]
            cmp edx, eax
            je L004699b7
            mov dword ptr [edx + 0x114], ebx
            mov edx, dword ptr [gCurrent_frontend_spec]
    L004699b7:
            mov ecx, ebx
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp ecx, offset gFrontend_QUIT
            jne L004699d8
            mov dword ptr [gFrontend_selected_item_index], 0
            jmp L004699e4
    L004699d8:
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
    L004699e4:
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            test eax, eax
            jle L00469a12
            xor eax, eax
    L004699f2:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L004699f2
    L00469a12:
            call UpdateScrollPositions
    L00469a17:
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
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
            nop
            nop
    }
}
