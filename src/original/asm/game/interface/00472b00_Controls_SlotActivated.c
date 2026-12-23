/* Original assembly of Controls_SlotActivated. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00472b00

int C2_NAKED C2_HOOK_FASTCALL Controls_SlotActivated(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gFrontend_selected_item_index]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            cmp eax, 0x35
            push edi
            mov dword ptr [esp + 0x18], esi
            jl L00472b1a
            add eax, -0xa
    L00472b1a:
            mov ecx, dword ptr [gControls_scroller+0x8]
            lea edi, [ecx + eax - 0x2b]
            mov dword ptr [esp + 0x10], edi
            call CyclePollKeys
            call PollKeys
            call WaitForNoKeys
            mov dword ptr [esi + 0x15c], 1
            mov eax, edi
            mov edi, dword ptr [gControls_scroller+0x8]
            mov ecx, dword ptr [gFrontend_brender_items+0x4]
            sub eax, edi
            mov edx, ecx
            mov edi, eax
            push 1
            shl edi, 4
            add edi, eax
            lea eax, [ecx + 8]
            mov dword ptr [esp + 0x18], edi
            push edx
            fild dword ptr [esp + 0x1c]
            fild dword ptr [esi + 0x14c]
            mov ecx, dword ptr [eax]
            fadd st(0), st(1)
            fchs
            fstp dword ptr [ecx + 0x7c]
            mov ecx, dword ptr [eax]
            mov edi, dword ptr [ecx + 0x7c]
            mov dword ptr [ecx + 4], edi
            mov ecx, dword ptr [eax]
            fild dword ptr [esi + 0x14c]
            fadd st(0), st(1)
            fsub dword ptr [gMatchFloat_0058a100]
            fchs
            fstp dword ptr [ecx + 0x54]
            mov eax, dword ptr [eax]
            fstp st(0)
            mov ecx, dword ptr [eax + 0x54]
            mov dword ptr [eax + 0x2c], ecx
            call BrModelUpdate
            add esp, 8
            or ebx, 0xffffffff
    L00472ba9:
            mov edx, dword ptr [gBack_screen]
            xor esi, esi
            mov word ptr [edx + 0x38], si
            mov eax, dword ptr [gBack_screen]
            mov word ptr [eax + 0x3a], si
            mov eax, dword ptr [gFrontend_backdrop]
            cmp eax, esi
            je L00472be2
            mov cx, word ptr [eax + 0x36]
            mov dx, word ptr [eax + 0x34]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            push esi
            push esi
            push eax
            push esi
            xor edx, edx
            call FRONTEND_Redraw
    L00472be2:
            mov eax, dword ptr [gDepth_buffer]
            push -1
            push eax
            call BrPixelmapFill
            mov eax, dword ptr [gFrontend_count_brender_items]
            add esp, 8
            xor ecx, ecx
            cmp eax, esi
            jle L00472c35
            xor edx, edx
            mov eax, offset gFrontend_brender_items
    L00472c04:
            mov edi, dword ptr [gCurrent_frontend_spec]
            mov ebp, dword ptr [edi + edx + 0x15c]
            mov edi, dword ptr [eax]
            cmp ebp, esi
            je L00472c1d
            mov byte ptr [edi + 0x20], 4
            jmp L00472c21
    L00472c1d:
            mov byte ptr [edi + 0x20], 1
    L00472c21:
            mov edi, dword ptr [gFrontend_count_brender_items]
            inc ecx
            add edx, 0x158
            add eax, 0x2c
            cmp ecx, edi
            jl L00472c04
    L00472c35:
            mov ecx, dword ptr [gDepth_buffer]
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [gFrontend_camera]
            push ecx
            mov ecx, dword ptr [gFrontend_actor]
            push edx
            push eax
            push ecx
            call BrZbsSceneRender
            mov ecx, dword ptr [gCurrent_frontend_spec]
            add esp, 0x10
            call FRONTEND_DrawMenu
            cmp dword ptr [gFrontend_suppress_mouse], esi
            jne L00472c84
            mov ecx, 1
            call PossibleLock
            call DoMouseCursor
            mov ecx, 1
            call PossibleUnlock
    L00472c84:
            xor ecx, ecx
            call PDScreenBufferSwap
            call PDAnyKeyDown
            mov ebp, eax
            cmp ebp, -1
            je L00472d03
            cmp ebp, 0x3f
            je L00472d03
            mov edi, dword ptr [gFrontend_controls_count_keys]
            mov esi, 0x1c
            mov edx, offset gKey_mapping+0x70
    L00472cac:
            cmp dword ptr [edx], ebp
            jne L00472ce2
            mov eax, dword ptr [esp + 0x10]
            cmp esi, dword ptr [eax*4 + gControls_frontend_to_key_mapping_lut]
            je L00472ce2
            xor eax, eax
            test edi, edi
            jle L00472cde
            mov ecx, offset gControls_frontend_to_key_mapping_lut
    L00472cc8:
            cmp dword ptr [ecx], esi
            je L00472cd6
            inc eax
            add ecx, 4
            cmp eax, edi
            jl L00472cc8
            jmp L00472cde
    L00472cd6:
            mov dword ptr [edx], 0xfffffffe
            mov ebx, eax
    L00472cde:
            test ebx, ebx
            jl L00472cf0
    L00472ce2:
            add edx, 4
            inc esi
            cmp edx, offset gKey_mapping+0x130
            jle L00472cac
            jmp L00472d03
    L00472cf0:
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xc1c
            call DRS3StartSound
            or ebp, 0xffffffff
    L00472d03:
            call CyclePollKeys
            call PollKeys
            call ServiceGame
            cmp ebp, -1
            jne L00472d24
            call EitherMouseButtonDown
            test eax, eax
            je L00472ba9
    L00472d24:
            mov esi, dword ptr [esp + 0x18]
            mov edx, 0xbbc
            mov dword ptr [esi + 0x15c], 0
            mov ecx, dword ptr [gEffects_outlet]
            call DRS3StartSound
            call WaitForNoKeys
            cmp ebp, 0x3f
            je L00472d63
            cmp ebp, -1
            je L00472d63
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx*4 + gControls_frontend_to_key_mapping_lut]
            mov dword ptr [edx*4 + gKey_mapping], ebp
    L00472d63:
            mov ecx, esi
            call RefreshScrollSet
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
    }
}
