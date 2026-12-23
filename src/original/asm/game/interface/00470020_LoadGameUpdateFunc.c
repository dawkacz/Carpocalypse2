/* Original assembly of LoadGameUpdateFunc. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00470020
int C2_NAKED C2_HOOK_FASTCALL LoadGameUpdateFunc(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0xc4
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x20], edi
            call ServiceGame
            mov eax, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [esp + 0x28], eax
            call PDGetTotalTime
            mov edx, dword ptr [gFrontend_scroll_last_update]
            mov ecx, eax
            mov dword ptr [gFrontend_scroll_last_update], eax
            mov eax, dword ptr [gFrontend_scroll_time_left]
            sub ecx, edx
            mov esi, 0
            sub eax, ecx
            mov dword ptr [gFrontend_scroll_time_left], eax
            jns L0047006b
            mov dword ptr [gFrontend_scroll_time_left], esi
    L0047006b:
            mov eax, dword ptr [gMouse_in_use]
            or ebx, 0xffffffff
            cmp eax, esi
            mov dword ptr [gFrontend_mouse_down], esi
            mov dword ptr [gFrontend_scroll_time_increment], 0x32
            je L004700f9
            mov dword ptr [gFrontend_selected_item_index], esi
            call PDGetTotalTime
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x24]
            mov dword ptr [gFrontend_time_last_input], eax
            call GetMousePosition
            mov ecx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x24]
            push ecx
            mov ecx, edi
            call GetItemAtMousePos
            cmp eax, ebx
            mov dword ptr [gNet_join_host_result], eax
            je L004700c2
            mov dword ptr [gFrontend_selected_item_index], eax
    L004700c2:
            mov edx, dword ptr [gFrontend_mouse_down]
            mov dword ptr [gPrev_frontend_mouse_down], edx
            call EitherMouseButtonDown
            cmp eax, esi
            mov dword ptr [gFrontend_mouse_down], eax
            je L004700ef
            mov eax, dword ptr [gPrev_frontend_mouse_down]
            mov dword ptr [gFrontend_scroll_time_increment], 0xaf
            cmp eax, esi
            je L004700f9
    L004700ef:
            mov dword ptr [gFrontend_scroll_time_increment], 0x19
    L004700f9:
            mov ecx, dword ptr [gFrontend_load_game_index_top]
            mov eax, 1
            cmp ecx, esi
            jle L00470110
            mov dword ptr [edi + 0x1830], eax
            jmp L00470116
    L00470110:
            mov dword ptr [edi + 0x1830], ebx
    L00470116:
            mov ecx, dword ptr [gFrontend_load_game_index_top]
            mov edx, dword ptr [gFrontend_count_saved_games]
            add ecx, 8
            cmp ecx, edx
            jge L00470131
            mov dword ptr [edi + 0x1988], eax
            jmp L00470137
    L00470131:
            mov dword ptr [edi + 0x1988], ebx
    L00470137:
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x14], 0x763940
            mov dword ptr [esp + 0x10], 0x7d
    L0047014b:
            mov edx, dword ptr [gFrontend_selected_item_index]
            mov eax, dword ptr [gFrontend_load_game_index_top]
            dec edx
            xor ebx, ebx
            cmp esi, edx
            lea ecx, [esi + eax]
            sete bl
            mov dword ptr [esp + 0x18], ebx
            call GetNthSavedGame
            mov ebp, eax
            test ebp, ebp
            je L00470600
            mov ecx, 0x20
            xor eax, eax
            lea edi, [esp + 0x44]
            lea edx, [esp + 0x34]
            rep stosd
            lea edi, [ebp + 0x32]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0xc4]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            lea edi, [ebp + 0x52]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            lea edi, [esp + 0x34]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            xor esi, esi
            test ecx, ecx
            mov dword ptr [esp + 0x30], ecx
            jle L00470236
            lea edi, [esp + 0x44]
    L004701e6:
            _emit 0xa1
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
            mov bl, byte ptr [esp + esi + 0x34]
            cmp eax, 1
            jle L0047020b
            movsx ecx, bl
            push 0x107
            push ecx
            call _isctype
            mov ecx, dword ptr [esp + 0x38]
            add esp, 8
            jmp L0047021c
    L0047020b:
            _emit 0xa1
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            movsx edx, bl
            mov ax, word ptr [eax + edx*2]
            and eax, 0x107
    L0047021c:
            test eax, eax
            je L00470224
            mov byte ptr [edi], bl
            jmp L0047022c
    L00470224:
            cmp bl, 0x2f
            jne L0047022d
            mov byte ptr [edi], 0x2d
    L0047022c:
            inc edi
    L0047022d:
            inc esi
            cmp esi, ecx
            jl L004701e6
            mov ebx, dword ptr [esp + 0x18]
    L00470236:
            mov esi, dword ptr [esp + 0x10]
            push 1
            push 0
            push ebx
            push esi
            mov edx, 0x2a
            lea ecx, [esp + 0x54]
            call SolidPolyFontText
            mov ecx, 0x20
            xor eax, eax
            lea edi, [esp + 0x44]
            push 5
            rep stosd
            lea ecx, [esp + 0xc8]
            lea edx, [esp + 0x48]
            push ecx
            push edx
            call strncpy
            add esp, 0xc
            mov edx, 0x78
            lea ecx, [esp + 0x44]
            push 1
            push 0
            push ebx
            push esi
            call SolidPolyFontText
            mov ecx, 0x20
            xor eax, eax
            lea edi, [esp + 0x44]
            lea edx, [esp + 0x44]
            rep stosd
            lea edi, [ebp + 4]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x44]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, ebx
            call PolyFontTextWidth
            cmp eax, 0x7f
            jle L004702e7
    L004702c5:
            lea edi, [esp + 0x44]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x44]
            repne scasb
            not ecx
            dec ecx
            mov byte ptr [esp + ecx + 0x43], al
            mov ecx, ebx
            call PolyFontTextWidth
            cmp eax, 0x7f
            jg L004702c5
    L004702e7:
            mov ecx, dword ptr [esp + 0x10]
            push 1
            push 0
            push ebx
            push ecx
            mov edx, 0xbe
            lea ecx, [esp + 0x54]
            call SolidPolyFontText
            mov eax, dword ptr [ebp + 0x20c]
            test eax, eax
            je L00470340
            mov eax, dword ptr [ebp + 0x308]
            lea edx, [eax + eax*8]
            shl edx, 4
            add edx, eax
            mov eax, 0x2aaaaaab
            mov ecx, dword ptr [edx*4 + gRace_list+0x240]
            mov edx, dword ptr [gRace_groups]
            sub ecx, edx
            imul ecx
            sar edx, 1
            mov eax, edx
            shr eax, 0x1f
            lea ecx, [edx + eax + 1]
            push ecx
            push offset gMatchString_00655aac
            jmp L004703bc
    L00470340:
            mov eax, dword ptr [ebp + 0x30c]
            test eax, eax
            mov eax, dword ptr [ebp + 0x308]
            lea ecx, [eax + eax*8]
            je L00470390
            mov edi, dword ptr [gRace_groups]
            shl ecx, 4
            add ecx, eax
            mov eax, 0x2aaaaaab
            mov ecx, dword ptr [ecx*4 + gRace_list+0x240]
            sub ecx, edi
            imul ecx
            sar edx, 1
            mov eax, edx
            shr eax, 0x1f
            lea ecx, [edx + eax + 1]
            lea edx, [esp + 0x44]
            push ecx
            push 0x1f
            push offset gMatchString_00655aa4
            push edx
            call sprintf
            add esp, 0x10
            jmp L004703c9
    L00470390:
            mov edx, dword ptr [gRace_groups]
            shl ecx, 4
            add ecx, eax
            mov eax, 0x2aaaaaab
            mov ecx, dword ptr [ecx*4 + gRace_list+0x240]
            sub ecx, edx
            imul ecx
            sar edx, 1
            mov eax, edx
            shr eax, 0x1f
            lea ecx, [edx + eax + 1]
            push ecx
            push 0x655aa0
    L004703bc:
            lea edx, [esp + 0x4c]
            push edx
            call sprintf
            add esp, 0xc
    L004703c9:
            mov esi, dword ptr [esp + 0x10]
            push 1
            push 1
            push ebx
            push esi
            mov edx, 0x145
            lea ecx, [esp + 0x54]
            call SolidPolyFontText
            mov ecx, dword ptr [ebp + 0x204]
            push 1
            push 0
            push ebx
            push esi
            call MungeCommas
            mov ecx, eax
            mov edx, 0x16e
            call SolidPolyFontText
            mov eax, dword ptr [ebp + 0x310]
            mov edi, dword ptr [ebp + 0x31c]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x18], eax
            push 0
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [edx + 0x1c]
            mov ebx, dword ptr [eax + 0x40]
            push ebx
            call BrPixelmapFill
            add esp, 8
            xor esi, esi
    L00470427:
            mov eax, esi
            mov ecx, 0xa
            cdq
            idiv ecx
            mov eax, 0x66666667
            mov ecx, edx
            imul esi
            sar edx, 2
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            shl ecx, 2
            shl edx, 2
            cmp esi, edi
            jl L00470455
            mov eax, dword ptr [gFrontend_APO_Colour_2]
            jmp L00470467
    L00470455:
            mov eax, dword ptr [esp + 0x18]
            cmp esi, eax
            mov eax, dword ptr [gFrontend_APO_Colour_3]
            jge L00470467
            mov eax, dword ptr [gFrontend_APO_Colour_1]
    L00470467:
            push eax
            push 3
            push 3
            push edx
            push ecx
            push ebx
            call BrPixelmapRectangleFill
            add esp, 0x18
            inc esi
            cmp esi, 0x1e
            jl L00470427
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebp + 0x314]
            mov edi, dword ptr [ebp + 0x320]
            mov dword ptr [esp + 0x18], ecx
            mov eax, dword ptr [edx]
            xor esi, esi
            mov ecx, dword ptr [eax + 0x1c]
            mov ebx, dword ptr [ecx + 0x40]
    L0047049b:
            mov eax, esi
            mov ecx, 0xa
            cdq
            idiv ecx
            mov eax, 0x66666667
            mov ecx, edx
            imul esi
            sar edx, 2
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            shl ecx, 2
            shl edx, 2
            cmp esi, edi
            jl L004704c9
            mov eax, dword ptr [gFrontend_APO_Colour_2]
            jmp L004704db
    L004704c9:
            mov eax, dword ptr [esp + 0x18]
            cmp esi, eax
            mov eax, dword ptr [gFrontend_APO_Colour_3]
            jge L004704db
            mov eax, dword ptr [gFrontend_APO_Colour_1]
    L004704db:
            push eax
            push 3
            add edx, 0xc
            push 3
            push edx
            push ecx
            push ebx
            call BrPixelmapRectangleFill
            add esp, 0x18
            inc esi
            cmp esi, 0x1e
            jl L0047049b
            mov ecx, dword ptr [esp + 0x14]
            mov edi, dword ptr [ebp + 0x324]
            mov ebp, dword ptr [ebp + 0x318]
            xor esi, esi
            mov edx, dword ptr [ecx]
            mov eax, dword ptr [edx + 0x1c]
            mov ebx, dword ptr [eax + 0x40]
    L0047050e:
            mov eax, esi
            mov ecx, 0xa
            cdq
            idiv ecx
            mov eax, 0x66666667
            mov ecx, edx
            imul esi
            sar edx, 2
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            shl ecx, 2
            shl edx, 2
            cmp esi, edi
            jl L0047053c
            mov eax, dword ptr [gFrontend_APO_Colour_2]
            jmp L0047054a
    L0047053c:
            mov eax, dword ptr [gFrontend_APO_Colour_3]
            cmp esi, ebp
            jge L0047054a
            mov eax, dword ptr [gFrontend_APO_Colour_1]
    L0047054a:
            push eax
            push 3
            add edx, 0x18
            push 3
            push edx
            push ecx
            push ebx
            call BrPixelmapRectangleFill
            add esp, 0x18
            inc esi
            cmp esi, 0x1e
            jl L0047050e
            mov ecx, dword ptr [esp + 0x14]
            push 0xfff
            mov eax, dword ptr [ecx]
            mov esi, dword ptr [eax + 0x1c]
            mov ebx, dword ptr [eax + 0x18]
            mov edx, dword ptr [esi + 0x40]
            push edx
            call BrMapUpdate
            add esp, 8
            push 0x7fff
            push esi
            call BrMaterialUpdate
            add esp, 8
            push 0x40
            push ebx
            call BrModelUpdate
            mov eax, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x24]
            add esp, 8
            mov ecx, 0x1c2
            lea esi, [eax + 3]
            push 0
            push edi
            mov edx, esi
            call PrintAPO
            mov edx, esi
            mov ecx, 0x1f4
            push 1
            push edi
            call PrintAPO
            mov edx, esi
            mov ecx, 0x226
            push 2
            push edi
            call PrintAPO
            mov eax, dword ptr [gFrontend_load_game_index_top]
            mov ecx, dword ptr [gFrontend_count_saved_games]
            push ecx
            lea edx, [eax + 8]
            inc eax
            push edx
            push eax
            mov eax, dword ptr [esp + 0x2c]
            push offset gMatchString_00655a94
            add eax, 0x15b1
            push eax
            call sprintf
            mov esi, edi
            mov edi, dword ptr [esp + 0x34]
            add esp, 0x14
    L00470600:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            add eax, 4
            inc esi
            add edx, 0x1b
            cmp eax, offset gNet_settings
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edx
            jl L0047014b
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L0047066c
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            jne L0047066c
            mov eax, dword ptr [gFrontend_mouse_down]
            test eax, eax
            je L00470654
            cmp dword ptr [gNet_join_host_result], -1
            jne L0047066c
    L00470654:
            mov ecx, dword ptr [gFrontend_leave_current_menu]
            xor eax, eax
            test ecx, ecx
            setne al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc4
            ret
    L0047066c:
            mov ecx, edi
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            lea edx, [edi + eax*8]
            mov eax, dword ptr [edi + eax*8 + 0x13c]
            cmp eax, 2
            jne L004706a0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc4
            ret
    L004706a0:
            cmp eax, 1
            jne L004706aa
            mov dword ptr [gFrontend_leave_current_menu], eax
    L004706aa:
            mov edx, dword ptr [edx + 0x134]
            test edx, edx
            je L004706c2
            mov ecx, edi
            call edx
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov ebp, eax
            jmp L004706da
    L004706c2:
            mov edx, dword ptr [esp + 0x28]
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea eax, [eax + eax*2]
            lea edx, [edx + eax*2]
            mov ebp, dword ptr [edi + edx*8 + 0x13c]
    L004706da:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            mov eax, dword ptr [edi + edx*8 + 0x138]
            cmp eax, 1
            lea edx, [edi + edx*8]
            jne L00470700
            mov ebx, dword ptr [edi + 0x114]
            mov esi, eax
            jmp L00470704
    L00470700:
            mov ebx, eax
            xor esi, esi
    L00470704:
            mov edx, dword ptr [edx + 0x134]
            test edx, edx
            je L00470746
            test ebx, ebx
            jne L00470730
            cmp edx, offset temp
            je L00470730
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbc
            call DRS3StartSound
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L00470730:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            mov ecx, edi
            call dword ptr [edi + edx*8 + 0x134]
    L00470746:
            test ebx, ebx
            je L00470849
            test esi, esi
            mov edx, 0xbbe
            je L0047075c
            mov edx, 0xbbf
    L0047075c:
            mov ecx, dword ptr [gEffects_outlet]
            call DRS3StartSound
            mov eax, dword ptr [gCurrent_frontend_spec]
            mov ecx, dword ptr [gFrontend_selected_item_index]
            xor edx, edx
            mov dword ptr [eax + 0x118], ecx
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [ecx + 0x8790]
            test eax, eax
            jle L004707ac
            xor eax, eax
    L0047078c:
            mov esi, dword ptr [ecx + eax + 0x87a0]
            inc edx
            mov dword ptr [ecx + eax + 0x87c0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L0047078c
    L004707ac:
            mov ecx, edi
            call FRONTEND_DestroyMenu
            mov ecx, ebx
            mov dword ptr [gCurrent_frontend_spec], ebx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [edi + 0x114]
            cmp edx, eax
            je L004707dc
            mov dword ptr [edx + 0x114], edi
            mov edx, dword ptr [gCurrent_frontend_spec]
    L004707dc:
            mov ecx, edi
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp ecx, offset gFrontend_QUIT
            jne L004707fd
            mov dword ptr [gFrontend_selected_item_index], 0
            jmp L00470809
    L004707fd:
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
    L00470809:
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            test eax, eax
            jle L00470837
            xor eax, eax
    L00470817:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L00470817
    L00470837:
            call UpdateScrollPositions
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc4
            ret
    L00470849:
            test esi, esi
            mov eax, 1
            jne L00470854
            mov eax, ebp
    L00470854:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc4
            ret
            nop
    }
}
