/* Original assembly of Generic_MenuHandler. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00470c20

int C2_NAKED C2_HOOK_FASTCALL Generic_MenuHandler(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x30
            mov eax, dword ptr [gTyping]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov ebp, ecx
            mov dword ptr [esp + 0x30], 0
            je L00470cb5
            call ProcessInputString
            mov ecx, ebp
            mov esi, eax
            call FuckWithWidths
            test esi, esi
            jge L00470ca9
            mov ecx, ebp
            call ToggleTyping
            mov eax, dword ptr [gTyping]
            test eax, eax
            jne L00470ca9
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            xor eax, eax
            lea edx, [ebp + ecx*8 + 0x189]
            or ecx, 0xffffffff
            mov edi, edx
            repne scasb
            not ecx
            dec ecx
            je L00470ca9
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
    L00470ca9:
            mov ecx, ebp
            call FuckWithWidths
            jmp L004718de
    L00470cb5:
            mov eax, dword ptr [ebp + 0x100]
            test eax, eax
            je L00470cde
            call PDGetTotalTime
            mov ecx, dword ptr [gFrontend_time_last_input]
            mov esi, dword ptr [ebp + 0x100]
            add ecx, esi
            cmp eax, ecx
            jb L00470cde
            mov dword ptr [esp + 0x30], 1
    L00470cde:
            mov eax, dword ptr [gFrontend_scrollbars_updated]
            test eax, eax
            jne L00470ead
            mov esi, dword ptr [gCurrent_frontend_scrollbars]
            mov dword ptr [gFrontend_scrollbars_updated], 1
            test esi, esi
            je L00470ead
    L00470d03:
            mov ecx, dword ptr [esi + 4]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea edx, [ecx + edx*2]
            mov ecx, dword ptr [esi + 8]
            mov eax, ecx
            shl eax, 3
            mov edx, dword ptr [ebp + edx*8 + 0x148]
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov dword ptr [ebp + ecx*8 + 0x148], edx
            mov ecx, dword ptr [esi + 8]
            mov eax, ecx
            mov edx, 8
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov dword ptr [ebp + ecx*8 + 0x150], edx
            mov ecx, dword ptr [esi + 4]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov edi, dword ptr [ebp + ecx*8 + 0x148]
            mov ecx, dword ptr [esi + 8]
            mov eax, ecx
            add edi, edx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov dword ptr [ebp + ecx*8 + 0x2a0], edi
            mov ecx, dword ptr [esi + 8]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [ebp + ecx*8 + 0x2a8], eax
            mov ecx, dword ptr [esi + 4]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [ebp + ecx*8 + 0x148]
            mov ecx, dword ptr [esi + 0xc]
            lea edi, [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov dword ptr [ebp + ecx*8 + 0x3f8], edi
            mov ecx, dword ptr [esi + 8]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov dword ptr [ebp + ecx*8 + 0x400], edx
            fld dword ptr [esi + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0x98
        _emit 0xa0
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L00470dfc
            mov dword ptr [esi + 0x10], 0
            jmp L00470e13
    L00470dfc:
            fld dword ptr [esi + 0x10]
            fcomp qword ptr [gMatchDouble_0058a0e0]
            fnstsw ax
            test ah, 0x41
            jne L00470e13
            mov dword ptr [esi + 0x10], 0x3f800000
    L00470e13:
            mov eax, dword ptr [esi + 4]
            fild dword ptr [esi + 0xc]
            lea edx, [eax + eax*4]
            fmul dword ptr [esi + 0x10]
            lea eax, [eax + edx*2]
            mov edi, dword ptr [eax*4 + gFrontend_brender_items+0x30]
            mov ebx, dword ptr [edi + 8]
            fadd dword ptr [ebx + 0x28]
            call _ftol
            mov dword ptr [esp + 0x24], eax
            push 1
            fild dword ptr [esp + 0x28]
            push edi
            fst dword ptr [esp + 0x3c]
            fstp dword ptr [ebx + 0x78]
            mov eax, dword ptr [edi + 8]
            mov ecx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], ecx
            call BrModelUpdate
            mov eax, dword ptr [esi + 4]
            add esp, 8
            lea edx, [eax + eax*4]
            push 1
            lea eax, [eax + edx*2]
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [eax*4 + gFrontend_brender_items+0x5c]
            push eax
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x28], edx
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [ecx], edx
            mov ecx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [eax + 8]
            add ecx, 8
            mov dword ptr [esp + 0x3c], ecx
            fild dword ptr [esp + 0x3c]
            fstp dword ptr [edx + 0x78]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x78]
            mov dword ptr [ecx + 0x50], edx
            call BrModelUpdate
            mov esi, dword ptr [esi + 0x20]
            add esp, 8
            test esi, esi
            jne L00470d03
    L00470ead:
            mov eax, dword ptr [gFrontend_selected_item_index]
            xor ebx, ebx
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [gTyping_slot], 0xffffffff
            call EdgeTriggerModeOn
            call KillSplashScreen
            call PollKeys
            call EdgeTriggerModeOff
            call PDAnyKeyDown
            cmp eax, -1
            je L00470ef9
            cmp eax, 4
            je L00470ef9
            mov dword ptr [gMouse_in_use], ebx
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L00470ef9:
            call EdgeTriggerModeOn
            mov eax, dword ptr [gINT_00688444]
            mov ecx, dword ptr [gFrontend_selected_item_index]
            cmp eax, ebx
            mov edi, ecx
            je L00470f95
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x14]
            call GetMousePosition
            call EitherMouseButtonDown
            test eax, eax
            jne L00470f8b
            mov eax, dword ptr [gMouse_in_use]
            mov dword ptr [gINT_00688444], ebx
            cmp eax, ebx
            je L00471042
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
            call EitherMouseButtonDown
            mov edx, dword ptr [esp + 0x18]
            xor ecx, ecx
            cmp eax, ebx
            push edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x28], eax
            setne cl
            mov ebx, ecx
            mov ecx, dword ptr [gCurrent_frontend_spec]
            call Ians_GetItemAtMousePos
            cmp eax, -1
            mov edi, 0x63
            mov dword ptr [gFrontend_selected_item_index], eax
            jne L00470f81
            mov dword ptr [gFrontend_selected_item_index], edi
    L00470f81:
            mov eax, dword ptr [esp + 0x18]
            push eax
            jmp L00471020
    L00470f8b:
            mov ebx, 1
            jmp L00471046
    L00470f95:
            cmp dword ptr [gMouse_in_use], ebx
            je L0047103c
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x14]
            call GetMousePosition
            call EitherMouseButtonDown
            mov esi, eax
            cmp esi, ebx
            mov dword ptr [esp + 0x24], esi
            je L00470fc7
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L00470fc7:
            mov ecx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x14]
            cmp ecx, eax
            jne L00470fdf
            mov edx, dword ptr [esp + 0x3c]
            mov eax, dword ptr [esp + 0x18]
            cmp edx, eax
            je L00470fe9
    L00470fdf:
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L00470fe9:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            xor eax, eax
            cmp esi, ebx
            setne al
            push ecx
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov ebx, eax
            call Ians_GetItemAtMousePos
            cmp eax, -1
            mov edi, 0x63
            mov dword ptr [gFrontend_selected_item_index], eax
            jne L0047101b
            mov dword ptr [gFrontend_selected_item_index], edi
    L0047101b:
            mov edx, dword ptr [esp + 0x18]
            push edx
    L00471020:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            call GetItemAtMousePos
            cmp eax, -1
            mov dword ptr [esp + 0x34], eax
            je L00471046
            mov edi, eax
            jmp L00471046
    L0047103c:
            mov ebx, dword ptr [esp + 0x34]
            jmp L0047104c
    L00471042:
            mov ebx, dword ptr [esp + 0x34]
    L00471046:
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L0047104c:
            mov esi, dword ptr [gCurrent_frontend_scrollbars]
            test esi, esi
            je L0047107e
    L00471056:
            test byte ptr [esi], 1
            jne L00471077
            mov eax, dword ptr [esi + 4]
            cmp ecx, eax
            jl L00471069
            add eax, 3
            cmp ecx, eax
            jl L00471080
    L00471069:
            mov eax, dword ptr [esi + 8]
            cmp ecx, eax
            jl L00471077
            add eax, 3
            cmp ecx, eax
            jl L00471080
    L00471077:
            mov esi, dword ptr [esi + 0x20]
            test esi, esi
            jne L00471056
    L0047107e:
            xor esi, esi
    L00471080:
            test esi, esi
            je L00471242
            cmp ebx, 1
            jne L004710be
            mov edx, dword ptr [esi + 4]
            mov edi, dword ptr [gCurrent_frontend_spec]
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea eax, [eax + eax*2]
            lea edx, [edx + eax*2]
            mov eax, dword ptr [esp + 0x14]
            mov ebx, dword ptr [edi + edx*8 + 0x2a0]
            mov edi, 1
            sub eax, ebx
            mov dword ptr [esp + 0x10], eax
            jmp L00471154
    L004710be:
            mov ecx, 0x46
            call PDKeyDown
            test eax, eax
            je L00471103
            mov ecx, dword ptr [esi + 0xc]
            mov eax, 0x66666667
            imul ecx
            sar edx, 2
            mov eax, edx
            mov dword ptr [esp + 0x1c], ecx
            fild dword ptr [esp + 0x1c]
            shr eax, 0x1f
            add edx, eax
            mov edi, 1
            fmul dword ptr [esi + 0x10]
            mov dword ptr [esp + 0x2c], edx
            fisub dword ptr [esp + 0x2c]
            call _ftol
            mov dword ptr [esp + 0x10], eax
            jmp L0047114e
    L00471103:
            mov ecx, 0x47
            call PDKeyDown
            test eax, eax
            je L00471148
            mov ecx, dword ptr [esi + 0xc]
            mov eax, 0x66666667
            imul ecx
            sar edx, 2
            mov dword ptr [esp + 0x1c], ecx
            mov ecx, edx
            fild dword ptr [esp + 0x1c]
            shr ecx, 0x1f
            add edx, ecx
            mov edi, 1
            fmul dword ptr [esi + 0x10]
            mov dword ptr [esp + 0x2c], edx
            fiadd dword ptr [esp + 0x2c]
            call _ftol
            mov dword ptr [esp + 0x10], eax
            jmp L0047114e
    L00471148:
            mov eax, dword ptr [esp + 0x10]
            xor edi, edi
    L0047114e:
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L00471154:
            test edi, edi
            je L0047122f
            test eax, eax
            mov dword ptr [gINT_00688444], 1
            jge L00471174
            mov dword ptr [esp + 0x10], 0
            jmp L0047117f
    L00471174:
            mov ecx, dword ptr [esi + 0xc]
            cmp eax, ecx
            jle L0047117f
            mov dword ptr [esp + 0x10], ecx
    L0047117f:
            mov eax, dword ptr [esi + 4]
            fild dword ptr [esp + 0x10]
            lea edx, [eax + eax*4]
            fstp dword ptr [esp + 0x1c]
            lea eax, [eax + edx*2]
            mov edi, dword ptr [eax*4 + gFrontend_brender_items+0x30]
            mov ebx, dword ptr [edi + 8]
            fld dword ptr [ebx + 0x28]
            fadd dword ptr [esp + 0x1c]
            call _ftol
            mov dword ptr [esp + 0x20], eax
            push 1
            fild dword ptr [esp + 0x24]
            push edi
            fst dword ptr [esp + 0x34]
            fstp dword ptr [ebx + 0x78]
            mov eax, dword ptr [edi + 8]
            mov ecx, dword ptr [eax + 0x78]
            mov dword ptr [eax + 0x50], ecx
            call BrModelUpdate
            mov eax, dword ptr [esi + 4]
            add esp, 8
            lea edx, [eax + eax*4]
            push 1
            lea eax, [eax + edx*2]
            mov edx, dword ptr [esp + 0x30]
            mov eax, dword ptr [eax*4 + gFrontend_brender_items+0x5c]
            push eax
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x28], edx
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [ecx], edx
            mov ecx, dword ptr [esp + 0x28]
            mov edx, dword ptr [eax + 8]
            add ecx, 8
            mov dword ptr [esp + 0x34], ecx
            fild dword ptr [esp + 0x34]
            fstp dword ptr [edx + 0x78]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x78]
            mov dword ptr [ecx + 0x50], edx
            call BrModelUpdate
            fild dword ptr [esi + 0xc]
            mov eax, dword ptr [esi + 0x1c]
            add esp, 8
            test eax, eax
            fdivr dword ptr [esp + 0x1c]
            fstp dword ptr [esi + 0x10]
            je L00471229
            mov ecx, esi
            call eax
    L00471229:
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L0047122f:
            mov esi, dword ptr [esi + 4]
            cmp ecx, esi
            jl L0047123f
            lea eax, [esi + 3]
            mov edi, ecx
            cmp ecx, eax
            jl L00471242
    L0047123f:
            lea edi, [esi + 2]
    L00471242:
            mov ecx, 0x48
            mov dword ptr [gFrontend_selected_item_index], edi
            call PDKeyDown
            test eax, eax
            jne L00471268
            mov ecx, 0x59
            call PDKeyDown
            test eax, eax
            je L004715d7
    L00471268:
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbc
            call DRS3StartSound
            mov eax, dword ptr [gCurrent_frontend_scrollbars]
            mov edx, dword ptr [gFrontend_selected_item_index]
            mov ebx, dword ptr [gCurrent_frontend_spec]
            xor esi, esi
            cmp eax, esi
            mov edi, edx
            je L004712bc
    L00471291:
            mov ecx, dword ptr [eax + 4]
            cmp edx, ecx
            jl L004712a3
            add ecx, 3
            cmp edx, ecx
            jl L00471b90
    L004712a3:
            mov ecx, dword ptr [eax + 8]
            cmp edx, ecx
            jl L004712b5
            add ecx, 3
            cmp edx, ecx
            jl L00471b90
    L004712b5:
            mov eax, dword ptr [eax + 0x20]
            cmp eax, esi
            jne L00471291
    L004712bc:
            mov dword ptr [esp + 0x1c], esi
    L004712c0:
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea ecx, [eax + eax*2]
            lea eax, [edx + ecx*2]
            mov ecx, dword ptr [ebx + eax*8 + 0x170]
            mov eax, dword ptr [gPTR_00686508]
            cmp eax, esi
            mov dword ptr [esp + 0x38], ecx
            je L004712fe
    L004712e1:
            cmp edx, dword ptr [eax]
            je L004712f8
            cmp edx, dword ptr [eax + 4]
            je L004712f8
            cmp edx, dword ptr [eax + 8]
            je L004712f8
            mov eax, dword ptr [eax + 0xc]
            cmp eax, esi
            jne L004712e1
            jmp L004712fe
    L004712f8:
            mov dword ptr [esp + 0x28], eax
            jmp L00471302
    L004712fe:
            mov dword ptr [esp + 0x28], esi
    L00471302:
            mov eax, dword ptr [gConnected_items]
            cmp eax, esi
            mov dword ptr [esp + 0x10], eax
            je L00471342
    L0047130f:
            mov ecx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ecx, dword ptr [ecx + 0xc]
            test ecx, ecx
            jle L0047132f
            mov esi, dword ptr [esp + 0x10]
            add esi, 0x10
    L00471323:
            cmp edx, dword ptr [esi]
            je L0047132f
            inc eax
            add esi, 4
            cmp eax, ecx
            jl L00471323
    L0047132f:
            cmp eax, ecx
            jl L00471342
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 0x2c]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jne L0047130f
    L00471342:
            mov esi, dword ptr [esp + 0x10]
            test esi, esi
            je L00471370
            mov ecx, esi
            call ScrollSet_TranslateItemToIndex
            mov ecx, dword ptr [esi + 8]
            cmp eax, ecx
            jne L00471370
            test ecx, ecx
            jle L00471370
            mov edx, esi
            dec ecx
            mov dword ptr [edx + 8], ecx
            mov ecx, ebx
            call RefreshScrollSet
            mov esi, edi
            jmp L00471534
    L00471370:
            mov eax, dword ptr [ebx + 0x104]
            mov dword ptr [esp + 0x2c], 1
            cmp eax, 1
            jle L00471532
            dec edi
            mov dword ptr [esp + 0x20], edi
    L0047138c:
            mov esi, dword ptr [esp + 0x20]
            test esi, esi
            jge L00471396
            add esi, eax
    L00471396:
            lea ecx, [esi + 1]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            cmp dword ptr [ebx + ecx*8], 1
            jl L00471512
            mov eax, esi
            shl eax, 3
            sub eax, esi
            lea edx, [eax + eax*2]
            lea eax, [esi + edx*2]
            lea edi, [ebx + eax*8]
            mov eax, dword ptr [ebx + eax*8 + 0x15c]
            test eax, eax
            je L00471512
            mov dword ptr [gFrontend_selected_item_index], esi
            call GetAnyActiveSlider
            mov ecx, dword ptr [esp + 0x1c]
            test ecx, ecx
            je L004713ea
            cmp eax, ecx
            je L00471512
    L004713ea:
            test eax, eax
            je L004713f7
            test byte ptr [eax], 1
            jne L00471512
    L004713f7:
            mov eax, dword ptr [ebx + 0xad18]
            test eax, eax
            je L004714bf
            mov ecx, dword ptr [esp + 0x38]
            test ecx, ecx
            je L0047146b
            mov edx, dword ptr [edi + 0x170]
            cmp ecx, edx
            je L00471512
            test edx, edx
            je L004714bf
            lea eax, [esi - 1]
            test eax, eax
            jge L00471431
            mov eax, dword ptr [ebx + 0x104]
            dec eax
    L00471431:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            cmp dword ptr [ebx + ecx*8 + 0x170], edx
            jne L004714bf
    L00471447:
            mov esi, eax
            dec eax
            jns L00471453
            mov eax, dword ptr [ebx + 0x104]
            dec eax
    L00471453:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            cmp dword ptr [ebx + ecx*8 + 0x170], edx
            je L00471447
            jmp L004714bf
    L0047146b:
            test eax, eax
            je L004714bf
            mov edx, dword ptr [edi + 0x170]
            test edx, edx
            je L004714bf
            lea eax, [esi - 1]
            test eax, eax
            jge L00471487
            mov eax, dword ptr [ebx + 0x104]
            dec eax
    L00471487:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            cmp dword ptr [ebx + ecx*8 + 0x170], edx
            jne L004714bf
    L0047149d:
            mov esi, eax
            dec eax
            jns L004714a9
            mov eax, dword ptr [ebx + 0x104]
            dec eax
    L004714a9:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            cmp dword ptr [ebx + ecx*8 + 0x170], edx
            je L0047149d
    L004714bf:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L004714d4
            mov ecx, esi
            call GetScrollSet
            cmp eax, dword ptr [esp + 0x10]
            je L00471512
    L004714d4:
            mov eax, dword ptr [gPTR_00686508]
            test eax, eax
            je L004714f2
    L004714dd:
            cmp esi, dword ptr [eax]
            je L004714f4
            cmp esi, dword ptr [eax + 4]
            je L004714f4
            cmp esi, dword ptr [eax + 8]
            je L004714f4
            mov eax, dword ptr [eax + 0xc]
            test eax, eax
            jne L004714dd
    L004714f2:
            xor eax, eax
    L004714f4:
            mov ecx, dword ptr [esp + 0x28]
            test ecx, ecx
            je L0047150a
            cmp ecx, eax
            je L00471512
            test eax, eax
            je L00471534
            cmp dword ptr [eax], esi
            je L00471534
            jmp L00471512
    L0047150a:
            test eax, eax
            je L00471534
            cmp dword ptr [eax], esi
            je L00471534
    L00471512:
            mov ecx, dword ptr [esp + 0x2c]
            mov esi, dword ptr [esp + 0x20]
            mov eax, dword ptr [ebx + 0x104]
            inc ecx
            dec esi
            cmp ecx, eax
            mov dword ptr [esp + 0x2c], ecx
            mov dword ptr [esp + 0x20], esi
            jl L0047138c
    L00471532:
            xor esi, esi
    L00471534:
            mov eax, dword ptr [gMouse_in_use]
            mov ecx, esi
            test eax, eax
            mov dword ptr [gFrontend_selected_item_index], ecx
            jne L00471589
            mov eax, dword ptr [gCurrent_frontend_spec]
            cmp esi, dword ptr [eax + 0x87a4]
            jl L00471589
            cmp esi, dword ptr [eax + 0x87a8]
            jg L00471589
            mov ecx, ebp
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov eax, dword ptr [ebp + eax*8 + 0x134]
            test eax, eax
            je L00471589
            mov ecx, ebp
            call eax
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L00471589:
            mov eax, dword ptr [gCurrent_frontend_scrollbars]
            test eax, eax
            je L004715ba
    L00471592:
            test byte ptr [eax], 1
            jne L004715b3
            mov edx, dword ptr [eax + 4]
            cmp ecx, edx
            jl L004715a5
            add edx, 3
            cmp ecx, edx
            jl L004715bc
    L004715a5:
            mov edx, dword ptr [eax + 8]
            cmp ecx, edx
            jl L004715b3
            add edx, 3
            cmp ecx, edx
            jl L004715bc
    L004715b3:
            mov eax, dword ptr [eax + 0x20]
            test eax, eax
            jne L00471592
    L004715ba:
            xor eax, eax
    L004715bc:
            test eax, eax
            je L004715d7
            mov eax, dword ptr [eax + 4]
            cmp ecx, eax
            jl L004715ce
            lea edx, [eax + 3]
            cmp ecx, edx
            jl L004715d1
    L004715ce:
            lea ecx, [eax + 2]
    L004715d1:
            mov dword ptr [gFrontend_selected_item_index], ecx
    L004715d7:
            mov ecx, 0x49
            call PDKeyDown
            test eax, eax
            jne L004717bb
            mov ecx, 0x53
            call PDKeyDown
            test eax, eax
            jne L004717bb
            mov ecx, 0x46
            call PDKeyDown
            test eax, eax
            jne L004716fd
            mov ecx, 0x55
            call PDKeyDown
            test eax, eax
            jne L004716fd
            mov ecx, 0x47
            call PDKeyDown
            test eax, eax
            jne L0047163f
            mov ecx, 0x57
            call PDKeyDown
            test eax, eax
            je L00471890
    L0047163f:
            mov eax, dword ptr [gPTR_00686508]
            mov ecx, dword ptr [gFrontend_selected_item_index]
            test eax, eax
            je L00471663
    L0047164e:
            cmp ecx, dword ptr [eax]
            je L00471665
            cmp ecx, dword ptr [eax + 4]
            je L00471665
            cmp ecx, dword ptr [eax + 8]
            je L00471665
            mov eax, dword ptr [eax + 0xc]
            test eax, eax
            jne L0047164e
    L00471663:
            xor eax, eax
    L00471665:
            test eax, eax
            je L004716af
            mov edx, dword ptr [eax + 4]
            lea esi, [edx*8]
            sub esi, edx
            lea esi, [esi + esi*2]
            lea esi, [edx + esi*2]
            mov edi, dword ptr [ebp + esi*8 + 0x134]
            test edi, edi
            je L004716af
            mov esi, ecx
            mov dword ptr [gFrontend_selected_item_index], edx
            mov ecx, dword ptr [eax + 4]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            mov ecx, ebp
            call dword ptr [ebp + edx*8 + 0x134]
            mov ecx, esi
            mov dword ptr [gFrontend_selected_item_index], ecx
    L004716af:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            mov eax, dword ptr [ebp + edx*8 + 0x170]
            test eax, eax
            je L00471890
            lea edx, [eax + eax*4]
            lea eax, [eax + edx*2]
            mov edx, dword ptr [ebp + eax*4 + 0x9bc8]
            cmp ecx, edx
            lea eax, [ebp + eax*4]
            jne L004716f1
            mov ecx, dword ptr [eax + 0x9bc4]
            mov dword ptr [gFrontend_selected_item_index], ecx
            jmp L00471890
    L004716f1:
            inc ecx
            mov dword ptr [gFrontend_selected_item_index], ecx
            jmp L00471890
    L004716fd:
            mov eax, dword ptr [gPTR_00686508]
            mov ecx, dword ptr [gFrontend_selected_item_index]
            test eax, eax
            je L00471721
    L0047170c:
            cmp ecx, dword ptr [eax]
            je L00471723
            cmp ecx, dword ptr [eax + 4]
            je L00471723
            cmp ecx, dword ptr [eax + 8]
            je L00471723
            mov eax, dword ptr [eax + 0xc]
            test eax, eax
            jne L0047170c
    L00471721:
            xor eax, eax
    L00471723:
            test eax, eax
            je L0047176d
            mov edx, dword ptr [eax + 8]
            lea esi, [edx*8]
            sub esi, edx
            lea esi, [esi + esi*2]
            lea esi, [edx + esi*2]
            mov edi, dword ptr [ebp + esi*8 + 0x134]
            test edi, edi
            je L0047176d
            mov esi, ecx
            mov dword ptr [gFrontend_selected_item_index], edx
            mov ecx, dword ptr [eax + 8]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, ebp
            call dword ptr [ebp + eax*8 + 0x134]
            mov ecx, esi
            mov dword ptr [gFrontend_selected_item_index], ecx
    L0047176d:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov eax, dword ptr [ebp + eax*8 + 0x170]
            test eax, eax
            je L00471890
            lea edx, [eax + eax*4]
            lea eax, [eax + edx*2]
            mov edx, dword ptr [ebp + eax*4 + 0x9bc4]
            cmp ecx, edx
            lea eax, [ebp + eax*4]
            jne L004717af
            mov ecx, dword ptr [eax + 0x9bc8]
            mov dword ptr [gFrontend_selected_item_index], ecx
            jmp L00471890
    L004717af:
            dec ecx
            mov dword ptr [gFrontend_selected_item_index], ecx
            jmp L00471890
    L004717bb:
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbc
            call DRS3StartSound
            mov eax, dword ptr [ebp + 0x104]
            mov edx, dword ptr [gFrontend_selected_item_index]
            dec eax
            cmp edx, eax
            jl L004717e5
            or edx, 0xffffffff
            mov dword ptr [gFrontend_selected_item_index], edx
    L004717e5:
            mov ecx, dword ptr [gCurrent_frontend_spec]
            call Generic_FindNextActiveItem
            mov ecx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            test ecx, ecx
            jne L00471842
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp eax, dword ptr [ecx + 0x87a4]
            jl L00471842
            cmp eax, dword ptr [ecx + 0x87a8]
            jg L00471842
            mov ecx, ebp
            call ToggleSelection
            mov eax, dword ptr [gFrontend_selected_item_index]
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea edx, [eax + ecx*2]
            mov edx, dword ptr [ebp + edx*8 + 0x134]
            test edx, edx
            je L00471842
            mov ecx, ebp
            call edx
            mov eax, dword ptr [gFrontend_selected_item_index]
    L00471842:
            mov ecx, dword ptr [gCurrent_frontend_scrollbars]
            test ecx, ecx
            je L00471874
    L0047184c:
            test byte ptr [ecx], 1
            jne L0047186d
            mov edx, dword ptr [ecx + 4]
            cmp eax, edx
            jl L0047185f
            add edx, 3
            cmp eax, edx
            jl L00471876
    L0047185f:
            mov edx, dword ptr [ecx + 8]
            cmp eax, edx
            jl L0047186d
            add edx, 3
            cmp eax, edx
            jl L00471876
    L0047186d:
            mov ecx, dword ptr [ecx + 0x20]
            test ecx, ecx
            jne L0047184c
    L00471874:
            xor ecx, ecx
    L00471876:
            test ecx, ecx
            je L00471890
            mov ecx, dword ptr [ecx + 4]
            cmp eax, ecx
            jl L00471888
            lea edx, [ecx + 3]
            cmp eax, edx
            jl L0047188b
    L00471888:
            lea eax, [ecx + 2]
    L0047188b:
            mov dword ptr [gFrontend_selected_item_index], eax
    L00471890:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            jne L00471ac2
            mov ecx, 0x3f
            call PDKeyDown
            test eax, eax
            jne L00471ac2
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L004718f8
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            jne L004718f8
            mov eax, dword ptr [esp + 0x24]
            mov esi, 1
            cmp eax, esi
            jne L004718de
            cmp dword ptr [esp + 0x34], -1
            jne L004718fd
    L004718de:
            call ServiceGame
            mov ecx, dword ptr [gFrontend_leave_current_menu]
            xor eax, eax
            test ecx, ecx
            setne al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L004718f8:
            mov esi, 1
    L004718fd:
            mov ecx, ebp
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            lea eax, [ebp + edx*8]
            mov edx, dword ptr [ebp + edx*8 + 0x13c]
            cmp edx, esi
            jne L0047192c
            mov dword ptr [gFrontend_leave_current_menu], esi
    L0047192c:
            mov edx, dword ptr [eax + 0x138]
            cmp edx, esi
            jne L0047193e
            mov edi, dword ptr [ebp + 0x114]
            jmp L00471942
    L0047193e:
            mov edi, edx
            xor esi, esi
    L00471942:
            mov eax, dword ptr [eax + 0x134]
            test eax, eax
            je L00471987
            test edi, edi
            jne L0047196d
            cmp eax, offset temp
            je L0047196d
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbc
            call DRS3StartSound
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L0047196d:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea edx, [ecx + eax*2]
            mov ecx, ebp
            call dword ptr [ebp + edx*8 + 0x134]
            mov ebx, eax
            jmp L0047199f
    L00471987:
            mov ecx, dword ptr [esp + 0x3c]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov ebx, dword ptr [ebp + ecx*8 + 0x13c]
    L0047199f:
            cmp ebx, 4
            jne L004719b0
            xor ebx, ebx
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L004719b0:
            test edi, edi
            je L00471ab0
            test esi, esi
            mov edx, 0xbbe
            je L004719c6
            mov edx, 0xbbf
    L004719c6:
            mov ecx, dword ptr [gEffects_outlet]
            call DRS3StartSound
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [edx + 0x118], eax
            mov ecx, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov eax, dword ptr [ecx + 0x8790]
            test eax, eax
            jle L00471a16
            xor eax, eax
    L004719f6:
            mov esi, dword ptr [ecx + eax + 0x87a0]
            inc edx
            mov dword ptr [ecx + eax + 0x87c0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L004719f6
    L00471a16:
            mov ecx, ebp
            call FRONTEND_DestroyMenu
            mov ecx, edi
            mov dword ptr [gCurrent_frontend_spec], edi
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [ebp + 0x114]
            cmp edx, eax
            je L00471a46
            mov dword ptr [edx + 0x114], ebp
            mov edx, dword ptr [gCurrent_frontend_spec]
    L00471a46:
            mov ecx, ebp
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp ecx, offset gFrontend_QUIT
            jne L00471a67
            mov dword ptr [gFrontend_selected_item_index], 0
            jmp L00471a73
    L00471a67:
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
    L00471a73:
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            test eax, eax
            jle L00471aa1
            xor eax, eax
    L00471a81:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L00471a81
    L00471aa1:
            call UpdateScrollPositions
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00471ab0:
            test esi, esi
            jne L00471b83
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00471ac2:
            cmp ebp, offset gFrontend_CONTROLS
            jne L00471ae0
            mov ecx, ebp
            call Controls_Ok
            cmp eax, 4
            jne L00471ae0
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00471ae0:
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbf
            call DRS3StartSound
            mov eax, dword ptr [ebp + 0x114]
            test eax, eax
            je L00471b83
            mov eax, dword ptr [gCurrent_frontend_spec]
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [eax + 0x118], ecx
            mov ecx, ebp
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [ebp + 0x114]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            test eax, eax
            jle L00471b67
            xor eax, eax
    L00471b47:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L00471b47
    L00471b67:
            call UpdateScrollPositions
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov ecx, ebp
            call Morph_Initialise
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00471b83:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x30
            ret
    L00471b90:
            mov dword ptr [esp + 0x1c], eax
            jmp L004712c0
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
