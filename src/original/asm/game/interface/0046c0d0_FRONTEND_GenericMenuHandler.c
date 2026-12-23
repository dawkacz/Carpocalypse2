/* Original assembly of FRONTEND_GenericMenuHandler. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046c0d0

int C2_NAKED C2_HOOK_FASTCALL FRONTEND_GenericMenuHandler(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [gFrontend_selected_item_index]
            mov esi, ecx
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [gTyping_slot], 0xffffffff
            call EdgeTriggerModeOn
            call KillSplashScreen
            mov eax, dword ptr [esi + 0x110]
            xor ebx, ebx
            cmp eax, ebx
            je L0046c117
            mov ecx, esi
            call eax
            cmp eax, ebx
            je L0046c3eb
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0046c117:
            call PollKeys
            call EdgeTriggerModeOff
            call PDAnyKeyDown
            cmp eax, -1
            je L0046c140
            cmp eax, 4
            je L0046c140
            mov dword ptr [gMouse_in_use], ebx
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
    L0046c140:
            call EdgeTriggerModeOn
            mov eax, dword ptr [gMouse_in_use]
            mov dword ptr [esp + 0x14], ebx
            cmp eax, ebx
            je L0046c1a1
            call PDGetTotalTime
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x1c]
            mov dword ptr [gFrontend_time_last_input], eax
            call GetMousePosition
            call EitherMouseButtonDown
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x18]
            push eax
            call GetItemAtMousePos
            mov ebp, eax
            cmp ebp, -1
            je L0046c195
            mov dword ptr [gFrontend_selected_item_index], ebp
            jmp L0046c1a5
    L0046c195:
            mov dword ptr [gFrontend_selected_item_index], 0x63
            jmp L0046c1a5
    L0046c1a1:
            mov ebp, dword ptr [esp + 0x1c]
    L0046c1a5:
            mov ecx, 0x48
            call PDKeyDown
            test eax, eax
            jne L0046c1c5
            mov ecx, 0x59
            call PDKeyDown
            test eax, eax
            je L0046c259
    L0046c1c5:
            mov ecx, dword ptr [gFrontend_selected_item_index]
            lea eax, [ecx - 1]
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp eax, ebx
            jl L0046c200
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea edx, [edx + edx*2]
            lea edx, [eax + edx*2]
            lea edx, [ecx + edx*8 + 0x15c]
    L0046c1ec:
            cmp dword ptr [edx - 4], ebx
            jle L0046c1f5
            cmp dword ptr [edx], ebx
            jne L0046c211
    L0046c1f5:
            dec eax
            sub edx, 0x158
            cmp eax, ebx
            jge L0046c1ec
    L0046c200:
            mov edx, dword ptr [ecx + 0x104]
            call FindPrevActiveItem
            mov ecx, dword ptr [gCurrent_frontend_spec]
    L0046c211:
            mov edx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            cmp edx, ebx
            jne L0046c259
            cmp eax, dword ptr [ecx + 0x87a4]
            jl L0046c259
            cmp eax, dword ptr [ecx + 0x87a8]
            jg L0046c259
            mov ecx, esi
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov eax, dword ptr [esi + ecx*8 + 0x134]
            cmp eax, ebx
            je L0046c259
            mov ecx, esi
            call eax
    L0046c259:
            mov ecx, 0x49
            call PDKeyDown
            test eax, eax
            jne L0046c279
            mov ecx, 0x53
            call PDKeyDown
            test eax, eax
            je L0046c317
    L0046c279:
            mov edx, dword ptr [esi + 0x104]
            mov eax, dword ptr [gFrontend_selected_item_index]
            dec edx
            cmp eax, edx
            jge L0046c56a
            mov edi, dword ptr [gCurrent_frontend_spec]
            inc eax
            mov ecx, dword ptr [edi + 0x104]
            lea edx, [ecx - 1]
            cmp eax, edx
            jg L0046c2c9
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea ecx, [eax + ecx*2]
            lea ecx, [edi + ecx*8 + 0x15c]
    L0046c2b5:
            cmp dword ptr [ecx - 4], ebx
            jle L0046c2be
            cmp dword ptr [ecx], ebx
            jne L0046c2cb
    L0046c2be:
            inc eax
            add ecx, 0x158
            cmp eax, edx
            jle L0046c2b5
    L0046c2c9:
            xor eax, eax
    L0046c2cb:
            mov ecx, dword ptr [gMouse_in_use]
            mov dword ptr [gFrontend_selected_item_index], eax
            cmp ecx, ebx
            jne L0046c313
            cmp eax, dword ptr [edi + 0x87a4]
            jl L0046c313
            cmp eax, dword ptr [edi + 0x87a8]
            jg L0046c313
            mov ecx, esi
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov eax, dword ptr [esi + eax*8 + 0x134]
            cmp eax, ebx
            je L0046c313
            mov ecx, esi
            call eax
    L0046c313:
            mov edi, dword ptr [esp + 0x10]
    L0046c317:
            mov ecx, 0x3f
            call PDKeyDown
            test eax, eax
            je L0046c3c3
            cmp dword ptr [esi + 0x114], ebx
            jne L0046c33e
            mov eax, 2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0046c33e:
            mov ecx, dword ptr [gCurrent_frontend_spec]
            mov edx, dword ptr [gFrontend_selected_item_index]
            mov dword ptr [ecx + 0x118], edx
            mov ecx, esi
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [esi + 0x114]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov ecx, esi
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            mov eax, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], eax
            mov eax, dword ptr [ecx + 0x8790]
            cmp eax, ebx
            jle L0046c3b4
            xor eax, eax
    L0046c394:
            mov esi, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], esi
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L0046c394
    L0046c3b4:
            call UpdateScrollPositions
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0046c3c3:
            mov ecx, 0x33
            call PDKeyDown
            test eax, eax
            jne L0046c405
            mov ecx, 0x34
            call PDKeyDown
            test eax, eax
            jne L0046c405
            cmp dword ptr [esp + 0x14], 1
            jne L0046c3eb
            cmp ebp, -1
            jne L0046c405
    L0046c3eb:
            call ServiceGame
            mov ecx, dword ptr [gFrontend_leave_current_menu]
            xor eax, eax
            cmp ecx, ebx
            setne al
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0046c405:
            mov ecx, esi
            call ToggleSelection
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            lea edx, [esi + eax*8]
            mov eax, dword ptr [esi + eax*8 + 0x13c]
            cmp eax, 2
            jne L0046c436
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0046c436:
            cmp eax, 1
            jne L0046c440
            mov dword ptr [gFrontend_leave_current_menu], eax
    L0046c440:
            mov edx, dword ptr [edx + 0x134]
            cmp edx, ebx
            je L0046c454
            mov ecx, esi
            call edx
            mov ecx, dword ptr [gFrontend_selected_item_index]
    L0046c454:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            cmp dword ptr [esi + eax*8 + 0x138], ebx
            je L0046c54e
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [edx + 0x118], ecx
            mov eax, dword ptr [gCurrent_frontend_spec]
            xor edx, edx
            cmp dword ptr [eax + 0x8790], ebx
            jle L0046c4aa
            xor ecx, ecx
    L0046c48b:
            mov ebp, dword ptr [eax + ecx + 0x87a0]
            inc edx
            mov dword ptr [eax + ecx + 0x87c0], ebp
            mov eax, dword ptr [gCurrent_frontend_spec]
            add ecx, 0x34
            cmp edx, dword ptr [eax + 0x8790]
            jl L0046c48b
    L0046c4aa:
            mov ecx, esi
            call FRONTEND_DestroyMenu
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov ecx, dword ptr [esi + ecx*8 + 0x138]
            mov dword ptr [gCurrent_frontend_spec], ecx
            call FRONTEND_CreateMenu
            mov edx, dword ptr [gCurrent_frontend_spec]
            mov eax, dword ptr [esi + 0x114]
            cmp edx, eax
            je L0046c4f2
            mov dword ptr [edx + 0x114], esi
            mov edx, dword ptr [gCurrent_frontend_spec]
    L0046c4f2:
            mov ecx, esi
            call Morph_Initialise
            mov ecx, dword ptr [gCurrent_frontend_spec]
            cmp ecx, offset gFrontend_QUIT
            jne L0046c50f
            mov dword ptr [gFrontend_selected_item_index], ebx
            jmp L0046c51b
    L0046c50f:
            mov edx, dword ptr [ecx + 0x118]
            mov dword ptr [gFrontend_selected_item_index], edx
    L0046c51b:
            mov eax, dword ptr [ecx + 0x8790]
            xor edx, edx
            cmp eax, ebx
            jle L0046c549
            xor eax, eax
    L0046c529:
            mov ebx, dword ptr [ecx + eax + 0x87c0]
            inc edx
            mov dword ptr [ecx + eax + 0x87a0], ebx
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add eax, 0x34
            cmp edx, dword ptr [ecx + 0x8790]
            jl L0046c529
    L0046c549:
            call UpdateScrollPositions
    L0046c54e:
            mov eax, edi
            shl eax, 3
            sub eax, edi
            lea eax, [eax + eax*2]
            lea ecx, [edi + eax*2]
            pop edi
            mov eax, dword ptr [esi + ecx*8 + 0x13c]
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L0046c56a:
            mov edi, dword ptr [gCurrent_frontend_spec]
            mov dword ptr [gFrontend_selected_item_index], 0xffffffff
            xor ecx, ecx
            mov eax, dword ptr [edi + 0x104]
            lea edx, [eax - 1]
            cmp edx, ebx
            jl L0046c2c9
            lea eax, [edi + 0x15c]
    L0046c593:
            cmp dword ptr [eax - 4], ebx
            jle L0046c59c
            cmp dword ptr [eax], ebx
            jne L0046c5ab
    L0046c59c:
            inc ecx
            add eax, 0x158
            cmp ecx, edx
            jle L0046c593
            jmp L0046c2c9
    L0046c5ab:
            mov eax, ecx
            jmp L0046c2cb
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
