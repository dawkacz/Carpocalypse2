/* Original assembly of FRONTEND_MainMenuHandler. interface-main.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046a0e0
int C2_NAKED C2_HOOK_FASTCALL FRONTEND_MainMenuHandler(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            mov ecx, dword ptr [gProgram_state+0x84]
            xor esi, esi
            cmp ecx, esi
            push edi
            mov dword ptr [esp + 0x14], ebp
            mov eax, 1
            jne L0046a118
            mov dword ptr [ebp + 0x560], esi
            mov dword ptr [ebp + 0x564], esi
            mov dword ptr [ebp + 0xc18], esi
            mov dword ptr [ebp + 0xc1c], esi
            jmp L0046a130
    L0046a118:
            mov dword ptr [ebp + 0x560], eax
            mov dword ptr [ebp + 0x564], eax
            mov dword ptr [ebp + 0xc18], eax
            mov dword ptr [ebp + 0xc1c], eax
    L0046a130:
            cmp dword ptr [gIs_boundary_race], esi
            jne L0046a14c
            cmp dword ptr [gProgram_state+0x84], esi
            jne L0046a14c
            mov dword ptr [ebp + 0xac0], 0xffffffff
            jmp L0046a152
    L0046a14c:
            mov dword ptr [ebp + 0xac0], eax
    L0046a152:
            push 0x4062c000
            push esi
            push eax
            mov eax, dword ptr [gBack_screen]
            xor ecx, ecx
            xor edx, edx
            mov cx, word ptr [eax + 0x36]
            mov dx, word ptr [eax + 0x34]
            push esi
            push ecx
            push edx
            mov ecx, 0xb
            call PolyFontHeight
            mov edx, dword ptr [gBack_screen]
            xor ecx, ecx
            mov cx, word ptr [edx + 0x36]
            mov edx, offset gMatchString_0065574c
            sub ecx, eax
            sub ecx, 4
            push ecx
            mov ecx, 0xb
            call PolyFontTextWidth
            mov edx, dword ptr [gBack_screen]
            xor ecx, ecx
            mov cx, word ptr [edx + 0x34]
            mov edx, offset gMatchString_0065574c
            sub ecx, eax
            sub ecx, 4
            push ecx
            mov ecx, 0xb
            call TransparentPolyFontTextInABox
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, 0x15
            cmp ecx, esi
            jne L0046a1d3
            mov dword ptr [ebp + 0x118], eax
            mov dword ptr [gFrontend_selected_item_index], eax
    L0046a1d3:
            cmp dword ptr [gFrontend_car_image_outdated], esi
            je L0046a1f1
            mov ecx, dword ptr [gProgram_state+0x8c]
            mov edx, 0xa
            call MenuSetCarImage
            mov dword ptr [gFrontend_car_image_outdated], esi
    L0046a1f1:
            mov eax, dword ptr [gCurrent_frontend_spec]
            mov ecx, dword ptr [eax + 0x87a4]
            mov edx, dword ptr [eax + 0x87a8]
            cmp ecx, edx
            mov dword ptr [esp + 0x1c], ecx
            jg L0046a2c6
            mov eax, ecx
            mov edi, dword ptr [esp + 0x18]
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            lea ebx, [ebp + ecx*8 + 0x14c]
    L0046a226:
            mov eax, dword ptr [gNumber_of_races]
            xor esi, esi
            test eax, eax
            jle L0046a264
            lea ebp, [ebx + 0x3d]
            mov edi, offset gRace_list
    L0046a239:
            mov edx, edi
            mov ecx, ebp
            call DRStricmp
            test eax, eax
            je L0046a258
            mov eax, dword ptr [gNumber_of_races]
            inc esi
            add edi, 0x244
            cmp esi, eax
            jl L0046a239
            jmp L0046a25c
    L0046a258:
            mov dword ptr [esp + 0x18], esi
    L0046a25c:
            mov ebp, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x18]
    L0046a264:
            lea edx, [edi + edi*8]
            shl edx, 4
            add edx, edi
            mov eax, dword ptr [edx*4 + gRace_list+0x184]
            test eax, eax
            je L0046a2a3
            push 0x1f
            lea eax, [esp + 0x16]
            push 0x59ad08
            push eax
            call sprintf
            mov ecx, dword ptr [ebx]
            mov edx, dword ptr [ebx - 4]
            add esp, 0xc
            sub edx, 0xa
            push 1
            push 2
            push 3
            push ecx
            lea ecx, [esp + 0x22]
            call SolidPolyFontText
    L0046a2a3:
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [esp + 0x1c]
            inc eax
            add ebx, 0x158
            mov ecx, dword ptr [edx + 0x87a8]
            mov dword ptr [esp + 0x1c], eax
            cmp eax, ecx
            jle L0046a226
    L0046a2c6:
            mov dword ptr [gTyping_slot], 0xffffffff
            call EdgeTriggerModeOn
            call KillSplashScreen
            mov eax, dword ptr [gTyping]
            xor esi, esi
            cmp eax, esi
            je L0046a360
            call ProcessInputString
            mov ecx, ebp
            mov esi, eax
            call FuckWithWidths
            test esi, esi
            jge L0046a354
            mov ecx, ebp
            call ToggleTyping
            mov eax, dword ptr [gTyping]
            test eax, eax
            jne L0046a354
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
            je L0046a354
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
    L0046a354:
            mov ecx, ebp
            call FuckWithWidths
            jmp L0046a7e8
    L0046a360:
            call PollKeys
            call EdgeTriggerModeOff
            call PDAnyKeyDown
            cmp eax, -1
            je L0046a389
            cmp eax, 4
            je L0046a389
            mov dword ptr [gMouse_in_use], esi
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L0046a389:
            call EdgeTriggerModeOn
            mov eax, dword ptr [gMouse_in_use]
            mov dword ptr [esp + 0x18], esi
            cmp eax, esi
            je L0046a4d1
            mov dword ptr [gFrontend_selected_item_index], esi
            call PDGetTotalTime
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x24]
            mov dword ptr [gFrontend_time_last_input], eax
            call GetMousePosition
            call EitherMouseButtonDown
            mov edx, dword ptr [esp + 0x24]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x20]
            push eax
            call GetItemAtMousePos
            mov ebx, eax
            cmp ebx, -1
            mov dword ptr [esp + 0x1c], ebx
            mov ecx, ebx
            jne L0046a3eb
            mov ecx, 0x63
    L0046a3eb:
            cmp ecx, 3
            mov dword ptr [gFrontend_selected_item_index], ecx
            jle L0046a4d5
            cmp ecx, 8
            jge L0046a4d5
            lea edx, [ecx + 1]
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea eax, [eax + eax*2]
            lea edx, [edx + eax*2]
            cmp dword ptr [ebp + edx*8], esi
            jle L0046a4d5
            mov eax, ecx
            xor esi, esi
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [gNumber_of_races]
            test eax, eax
            lea ebx, [ebp + ecx*8 + 0x189]
            jle L0046a45e
            mov edi, offset gRace_list
    L0046a441:
            mov edx, edi
            mov ecx, ebx
            call DRStricmp
            test eax, eax
            je L0046a462
            mov eax, dword ptr [gNumber_of_races]
            inc esi
            add edi, 0x244
            cmp esi, eax
            jl L0046a441
    L0046a45e:
            mov esi, dword ptr [esp + 0x24]
    L0046a462:
            lea ebx, [esi + esi*8]
            or ecx, 0xffffffff
            shl ebx, 4
            add ebx, esi
            xor eax, eax
            shl ebx, 2
            mov edx, dword ptr [esp + 0x14]
            push 0xd
            lea edi, [ebx + gRace_list+0x80]
            repne scasb
            not ecx
            sub edi, ecx
            lea ebp, [edx + 0x1f19]
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            mov dl, 0x52
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, ebp
            call MungeMetaCharactersChar
            mov ecx, dword ptr [ebx + gRace_list+0x194]
            mov dl, 0x4f
            push ecx
            mov ecx, ebp
            call MungeMetaCharactersNum
            mov edx, dword ptr [ebx + gRace_list+0x1dc]
            mov ecx, ebp
            push edx
            mov dl, 0x4c
            call MungeMetaCharactersNum
            xor esi, esi
            mov ebx, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [esp + 0x14]
            jmp L0046a4d5
    L0046a4d1:
            mov ebx, dword ptr [esp + 0x1c]
    L0046a4d5:
            mov ecx, 0x48
            call PDKeyDown
            test eax, eax
            jne L0046a4f5
            mov ecx, 0x59
            call PDKeyDown
            test eax, eax
            je L0046a595
    L0046a4f5:
            mov eax, dword ptr [gFrontend_selected_item_index]
            cmp eax, 0xf
            jne L0046a509
            mov eax, 0xa
            mov dword ptr [gFrontend_selected_item_index], eax
    L0046a509:
            mov ecx, dword ptr [gCurrent_frontend_spec]
            dec eax
            cmp eax, esi
            jl L0046a53c
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea edx, [edx + edx*2]
            lea edx, [eax + edx*2]
            lea edx, [ecx + edx*8 + 0x15c]
    L0046a528:
            cmp dword ptr [edx - 4], esi
            jle L0046a531
            cmp dword ptr [edx], esi
            jne L0046a54d
    L0046a531:
            dec eax
            sub edx, 0x158
            cmp eax, esi
            jge L0046a528
    L0046a53c:
            mov edx, dword ptr [ecx + 0x104]
            call FindPrevActiveItem
            mov ecx, dword ptr [gCurrent_frontend_spec]
    L0046a54d:
            mov edx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            cmp edx, esi
            jne L0046a595
            cmp eax, dword ptr [ecx + 0x87a4]
            jl L0046a595
            cmp eax, dword ptr [ecx + 0x87a8]
            jg L0046a595
            mov ecx, ebp
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [ebp + ecx*8 + 0x134]
            cmp eax, esi
            je L0046a595
            mov ecx, ebp
            call eax
    L0046a595:
            mov ecx, 0x49
            call PDKeyDown
            test eax, eax
            jne L0046a5b5
            mov ecx, 0x53
            call PDKeyDown
            test eax, eax
            je L0046a694
    L0046a5b5:
            mov eax, dword ptr [gFrontend_selected_item_index]
            cmp eax, 0x15
            jge L0046a60f
            cmp eax, 0xa
            jne L0046a5ce
            mov eax, 0xf
            mov dword ptr [gFrontend_selected_item_index], eax
    L0046a5ce:
            mov esi, dword ptr [gCurrent_frontend_spec]
            inc eax
            mov edx, dword ptr [esi + 0x104]
            dec edx
            cmp eax, edx
            jg L0046a60b
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            lea ecx, [esi + ecx*8 + 0x15c]
    L0046a5f4:
            mov edi, dword ptr [ecx - 4]
            test edi, edi
            jle L0046a600
            cmp dword ptr [ecx], 0
            jne L0046a64c
    L0046a600:
            inc eax
            add ecx, 0x158
            cmp eax, edx
            jle L0046a5f4
    L0046a60b:
            xor eax, eax
            jmp L0046a64c
    L0046a60f:
            mov esi, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [gFrontend_selected_item_index], 0xffffffff
            xor ecx, ecx
            mov edx, dword ptr [esi + 0x104]
            dec edx
            test edx, edx
            jl L0046a648
            lea eax, [esi + 0x15c]
    L0046a632:
            mov edi, dword ptr [eax - 4]
            test edi, edi
            jle L0046a63e
            cmp dword ptr [eax], 0
            jne L0046a64a
    L0046a63e:
            inc ecx
            add eax, 0x158
            cmp ecx, edx
            jle L0046a632
    L0046a648:
            xor ecx, ecx
    L0046a64a:
            mov eax, ecx
    L0046a64c:
            mov ecx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            test ecx, ecx
            jne L0046a694
            cmp eax, dword ptr [esi + 0x87a4]
            jl L0046a694
            cmp eax, dword ptr [esi + 0x87a8]
            jg L0046a694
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
            je L0046a694
            mov ecx, ebp
            call eax
    L0046a694:
            mov ecx, 0x3f
            call PDKeyDown
            test eax, eax
            je L0046a7ba
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov edx, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [ecx + 0x118], edx
            mov ecx, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov eax, dword ptr [ecx + 0x8790]
            test eax, eax
            jle L0046a6ec
            xor eax, eax
    L0046a6cc:
            mov esi, dword ptr [ecx + eax + 0x87a0]
            inc edx
            mov dword ptr [ecx + eax + 0x87c0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L0046a6cc
    L0046a6ec:
            mov ecx, ebp
            call FRONTEND_DestroyMenu
            mov ecx, offset gFrontend_OPTIONS
            mov dword ptr [gCurrent_frontend_spec], 0x632c60
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [ebp + 0x114]
            cmp edx, eax
            je L0046a723
            mov dword ptr [edx + 0x114], ebp
            mov edx, dword ptr [gCurrent_frontend_spec]
    L0046a723:
            mov ecx, ebp
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov eax, dword ptr [ecx + 0x8790]
            test eax, eax
            jle L0046a75e
            xor eax, eax
    L0046a73e:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L0046a73e
    L0046a75e:
            call UpdateScrollPositions
            mov eax, dword ptr [gCurrent_frontend_spec]
            mov ecx, dword ptr [eax + 0x118]
            mov dword ptr [gFrontend_selected_item_index], ecx
            mov ecx, dword ptr [gProgram_state+0x28]
            test ecx, ecx
            je L0046a79e
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            je L0046a7ba
            cmp dword ptr [eax + 0x118], 5
            jne L0046a7ba
            mov edi, 3
            mov dword ptr [gFrontend_selected_item_index], edi
            jmp L0046a7bf
    L0046a79e:
            mov eax, dword ptr [eax + 0x118]
            mov edi, 3
            cmp eax, edi
            jl L0046a7b2
            cmp eax, 0x1e
            jle L0046a7bf
    L0046a7b2:
            mov dword ptr [gFrontend_selected_item_index], edi
            jmp L0046a7bf
    L0046a7ba:
            mov edi, 3
    L0046a7bf:
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L0046a807
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            jne L0046a807
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L0046a7e8
            cmp ebx, -1
            jne L0046a807
    L0046a7e8:
            call ServiceGame
            call CheckForCheatingGits
            mov ecx, dword ptr [gFrontend_leave_current_menu]
            xor eax, eax
            test ecx, ecx
            setne al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L0046a807:
            mov ecx, ebp
            call ToggleSelection
            mov eax, dword ptr [gMouse_in_use]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            test eax, eax
            mov eax, dword ptr [gFrontend_selected_item_index]
            jne L0046a83c
            cmp eax, dword ptr [ecx + 0x87a4]
            jl L0046a83c
            cmp eax, dword ptr [ecx + 0x87a8]
            jg L0046a83c
            mov eax, 0x15
            mov dword ptr [gFrontend_selected_item_index], eax
    L0046a83c:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea edx, [ecx + ecx*2]
            lea ecx, [eax + edx*2]
            mov edx, dword ptr [ebp + ecx*8 + 0x13c]
            cmp edx, 2
            lea ecx, [ebp + ecx*8]
            jne L0046a863
            mov eax, edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L0046a863:
            cmp edx, 1
            jne L0046a86e
            mov dword ptr [gFrontend_leave_current_menu], edx
    L0046a86e:
            mov edx, dword ptr [ecx + 0x134]
            test edx, edx
            je L0046a8c0
            mov ecx, ebp
            call edx
            mov esi, eax
            mov eax, dword ptr [esp + 0x18]
            cmp eax, 2
            mov eax, dword ptr [gFrontend_selected_item_index]
            jne L0046a8c6
            cmp eax, 4
            jl L0046a8c6
            cmp eax, 8
            jge L0046a8c6
            mov eax, dword ptr [gProgram_state+0x2c]
            test eax, eax
            je L0046a8ac
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L0046a8ac:
            mov dword ptr [gFrontend_next_menu], 6
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L0046a8c0:
            mov esi, dword ptr [ecx + 0x13c]
    L0046a8c6:
            cmp esi, 5
            jne L0046a8da
            mov esi, 1
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L0046a8da:
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea edx, [ecx + ecx*2]
            lea ecx, [eax + edx*2]
            mov edx, dword ptr [ebp + ecx*8 + 0x138]
            test edx, edx
            je L0046aa0f
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [edx + 0x118], eax
            mov eax, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov ecx, dword ptr [eax + 0x8790]
            test ecx, ecx
            jle L0046a934
            xor ecx, ecx
    L0046a915:
            mov ebx, dword ptr [eax + ecx + 0x87a0]
            inc edx
            mov dword ptr [eax + ecx + 0x87c0], ebx
            mov eax, dword ptr [gCurrent_frontend_spec]
            add ecx, 0x34
            cmp edx, dword ptr [eax + 0x8790]
            jl L0046a915
    L0046a934:
            mov ecx, ebp
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov ecx, dword ptr [ebp + ecx*8 + 0x138]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [ebp + 0x114]
            cmp edx, eax
            je L0046a97c
            mov dword ptr [edx + 0x114], ebp
            mov edx, dword ptr [gCurrent_frontend_spec]
    L0046a97c:
            mov ecx, ebp
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp ecx, offset gFrontend_QUIT
            jne L0046a99d
            mov dword ptr [gFrontend_selected_item_index], 0
            jmp L0046a9a9
    L0046a99d:
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
    L0046a9a9:
            cmp ecx, offset gFrontend_OPTIONS
            jne L0046a9dc
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L0046a9ce
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0046a9dc
            cmp dword ptr [ecx + 0x118], 5
            jne L0046a9dc
            jmp L0046a9d6
    L0046a9ce:
            cmp dword ptr [ecx + 0x118], edi
            jge L0046a9dc
    L0046a9d6:
            mov dword ptr [gFrontend_selected_item_index], edi
    L0046a9dc:
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            test eax, eax
            jle L0046aa0a
            xor eax, eax
    L0046a9ea:
            mov edi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], edi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L0046a9ea
    L0046aa0a:
            call UpdateScrollPositions
    L0046aa0f:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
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
