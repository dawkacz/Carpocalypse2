/* Original assembly of FRONTEND_DrawMenu. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046e020

void C2_NAKED C2_HOOK_FASTCALL FRONTEND_DrawMenu(tFrontend_spec* pFrontend) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 8
            mov eax, dword ptr [ecx + 0x104]
            mov edx, dword ptr [gFrontend_leave_current_menu]
            push ebx
            push ebp
            inc eax
            push esi
            test edx, edx
            push edi
            mov dword ptr [esp + 0x10], ecx
            jne L0046e45c
            cmp eax, 1
            jle L0046e45c
            mov ebx, dword ptr [gFrontend_selected_item_index]
            dec eax
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ecx + 0x11c]
            and eax, 2
            xor esi, esi
            cmp ebx, -1
            mov dword ptr [gCount_connected_items_indices], esi
            je L0046e152
            mov edi, dword ptr [gConnected_items]
            test edi, edi
            je L0046e0be
    L0046e07e:
            mov eax, dword ptr [edi + 0xc]
            xor ecx, ecx
            test eax, eax
            jle L0046e0af
            lea edx, [edi + 0x10]
    L0046e08a:
            mov eax, dword ptr [edx]
            cmp ebx, eax
            jl L0046e099
            mov ebp, dword ptr [edi + 4]
            add ebp, eax
            cmp ebx, ebp
            jl L0046e0a6
    L0046e099:
            mov eax, dword ptr [edi + 0xc]
            inc ecx
            add edx, 4
            cmp ecx, eax
            jl L0046e08a
            jmp L0046e0af
    L0046e0a6:
            mov edx, dword ptr [edi + ecx*4 + 0x10]
            mov esi, ebx
            sub esi, edx
            inc esi
    L0046e0af:
            test esi, esi
            jne L0046e0ba
            mov edi, dword ptr [edi + 0x2c]
            test edi, edi
            jne L0046e07e
    L0046e0ba:
            mov ecx, dword ptr [esp + 0x10]
    L0046e0be:
            mov eax, esi
            dec esi
            test eax, eax
            je L0046e125
            mov eax, dword ptr [edi + 0xc]
            xor ebp, ebp
            test eax, eax
            jle L0046e152
            lea edx, [edi + 0x10]
    L0046e0d5:
            mov ebx, dword ptr [edx]
            mov eax, dword ptr [gCount_connected_items_indices]
            mov ecx, esi
            add edx, 4
            add ecx, ebx
            mov dword ptr [eax*4 + gConnected_items_indices], ecx
            mov ecx, dword ptr [edx - 4]
            mov eax, esi
            add eax, ecx
            mov ecx, eax
            shl ecx, 3
            sub ecx, eax
            lea ecx, [ecx + ecx*2]
            lea eax, [eax + ecx*2]
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [ecx + eax*8 + 0x188]
            mov cl, byte ptr [eax]
            or cl, 1
            mov byte ptr [eax], cl
            mov eax, dword ptr [gCount_connected_items_indices]
            inc eax
            inc ebp
            mov dword ptr [gCount_connected_items_indices], eax
            mov eax, dword ptr [edi + 0xc]
            cmp ebp, eax
            jl L0046e0d5
            jmp L0046e14c
    L0046e125:
            mov eax, ebx
            mov dword ptr [gCount_connected_items_indices], 1
            shl eax, 3
            sub eax, ebx
            mov dword ptr [gConnected_items_indices], ebx
            lea edx, [eax + eax*2]
            lea eax, [ebx + edx*2]
            lea eax, [ecx + eax*8 + 0x188]
            or byte ptr [eax], 1
    L0046e14c:
            mov ebx, dword ptr [gFrontend_selected_item_index]
    L0046e152:
            mov eax, dword ptr [gFrontend_count_brender_items]
            xor ebp, ebp
            test eax, eax
            jle L0046e30a
            mov ecx, dword ptr [esp + 0x10]
            mov ebx, offset gFrontend_brender_items+0x20
            lea esi, [ecx + 0x189]
    L0046e170:
            mov eax, dword ptr [esi - 0x2d]
            test eax, eax
            je L0046e2e6
            mov edx, dword ptr [ebx - 0x20]
            mov byte ptr [edx + 0x20], 4
            mov ecx, dword ptr [esi - 0x59]
            cmp ecx, 0x400
            jle L0046e195
            test esi, esi
            mov edi, esi
            jne L0046e19c
            jmp L0046e19c
    L0046e195:
            call IString_Get
            mov edi, eax
    L0046e19c:
            test byte ptr [esi - 1], 1
            je L0046e220
            test edi, edi
            je L0046e1d2
            mov eax, dword ptr [esi - 0x3d]
            mov edx, dword ptr [esi - 0x35]
            mov ecx, dword ptr [esi - 0x41]
            push 0x3fe33333
            push 0x33333333
            push 1
            add edx, eax
            push 0
            push edx
            mov edx, dword ptr [esi - 0x39]
            add edx, ecx
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esi - 0x49]
            mov edx, edi
            call TransparentPolyFontTextInABox
    L0046e1d2:
            mov eax, dword ptr [esi - 0x1d]
            mov ecx, dword ptr [esi - 0x41]
            fld qword ptr [gFrontend_throb_factor]
            test eax, eax
            mov eax, dword ptr [esi - 0x3d]
            je L0046e1f3
            fmul qword ptr [gMatchDouble_0058a078]
            fsubr qword ptr [gMatchDouble_0058a080]
            jmp L0046e1f9
    L0046e1f3:
            fmul qword ptr [gMatchDouble_0058a088]
    L0046e1f9:
            mov edx, dword ptr [esi - 0x35]
            sub esp, 8
            add edx, eax
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push 1
            push 0
            push edx
            mov edx, dword ptr [esi - 0x39]
            add edx, ecx
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esi - 0x45]
            mov edx, edi
            call TransparentPolyFontTextInABox
            jmp L0046e2ed
    L0046e220:
            mov eax, dword ptr [esi - 0x31]
            test eax, eax
            jge L0046e280
            mov eax, dword ptr [esi - 0x29]
            test eax, eax
            je L0046e24a
            cmp dword ptr [ebx], 0x400000
            je L0046e24a
            mov dword ptr [ebx], 0x400000
            mov eax, dword ptr [ebx - 0x18]
            push 0x40
            push eax
            call BrMaterialUpdate
            add esp, 8
    L0046e24a:
            test edi, edi
            je L0046e2ed
            mov eax, dword ptr [esi - 0x3d]
            mov edx, dword ptr [esi - 0x35]
            mov ecx, dword ptr [esi - 0x41]
            push 0x3fd99999
            push 0x9999999a
            push 1
            add edx, eax
            push 0
            push edx
            mov edx, dword ptr [esi - 0x39]
            add edx, ecx
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esi - 0x49]
            mov edx, edi
            call TransparentPolyFontTextInABox
            jmp L0046e2ed
    L0046e280:
            mov eax, dword ptr [esi - 0x1d]
            test eax, eax
            je L0046e2aa
            test edi, edi
            je L0046e2d0
            mov eax, dword ptr [esi - 0x3d]
            mov edx, dword ptr [esi - 0x35]
            mov ecx, dword ptr [esi - 0x41]
            push 1
            add edx, eax
            push 2
            push edx
            mov edx, dword ptr [esi - 0x39]
            add edx, ecx
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esi - 0x45]
            mov edx, edi
            jmp L0046e2cb
    L0046e2aa:
            test edi, edi
            je L0046e2d0
            mov eax, dword ptr [esi - 0x3d]
            mov edx, dword ptr [esi - 0x35]
            mov ecx, dword ptr [esi - 0x41]
            push 1
            add edx, eax
            push 0
            push edx
            mov edx, dword ptr [esi - 0x39]
            add edx, ecx
            push edx
            push eax
            push ecx
            mov ecx, dword ptr [esi - 0x49]
            mov edx, edi
    L0046e2cb:
            call SolidPolyFontTextInABox
    L0046e2d0:
            mov dword ptr [ebx], 0x800000
            mov eax, dword ptr [ebx - 0x18]
            push 0x40
            push eax
            call BrMaterialUpdate
            add esp, 8
            jmp L0046e2ed
    L0046e2e6:
            mov ecx, dword ptr [ebx - 0x20]
            mov byte ptr [ecx + 0x20], 1
    L0046e2ed:
            mov eax, dword ptr [gFrontend_count_brender_items]
            inc ebp
            add esi, 0x158
            add ebx, 0x2c
            cmp ebp, eax
            jl L0046e170
            mov ebx, dword ptr [gFrontend_selected_item_index]
    L0046e30a:
            fld qword ptr [gFrontend_throb_factor]
            fmul qword ptr [gMatchDouble_0058a078]
            fsubr qword ptr [gMatchDouble_0058a080]
            _emit 0xdc
        _emit 0x0d
        _emit 0x90
        _emit 0xa0
        _emit 0x58
        _emit 0x00
            call _ftol
            lea edx, [ebx + ebx*4]
            push 0x7fff
            shl eax, 0x10
            lea ebx, [ebx + edx*2]
            mov dword ptr [esp + 0x18], eax
            shl ebx, 2
            mov dword ptr [ebx + gFrontend_brender_items+0x20], eax
            mov eax, dword ptr [ebx + gFrontend_brender_items+0x8]
            push eax
            call BrMaterialUpdate
            mov ecx, dword ptr [gFrontend_selected_item_index]
            mov ebp, dword ptr [esp + 0x18]
            mov eax, ecx
            add esp, 8
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov edx, dword ptr [ebp + eax*8 + 0x17c]
            test edx, edx
            je L0046e3d4
            mov eax, dword ptr [gFrontend_count_brender_items]
            xor ebx, ebx
            test eax, eax
            jle L0046e3d4
            mov esi, offset gFrontend_brender_items+0x20
            lea edi, [ebp + 0x17c]
    L0046e389:
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov edx, dword ptr [edi]
            cmp edx, dword ptr [ebp + eax*8 + 0x17c]
            jne L0046e3c1
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi]
            cmp edx, eax
            je L0046e3c1
            mov dword ptr [esi], eax
            mov eax, dword ptr [esi - 0x18]
            push 0x40
            push eax
            call BrMaterialUpdate
            mov ecx, dword ptr [gFrontend_selected_item_index]
            add esp, 8
    L0046e3c1:
            mov eax, dword ptr [gFrontend_count_brender_items]
            inc ebx
            add edi, 0x158
            add esi, 0x2c
            cmp ebx, eax
            jl L0046e389
    L0046e3d4:
            call PDGetTotalTime
            cdq
            mov ecx, 0x2ee
            idiv ecx
            cmp edx, 0x177
            mov dword ptr [esp + 0x14], edx
            jge L0046e3f3
            fild dword ptr [esp + 0x14]
            jmp L0046e402
    L0046e3f3:
            mov eax, 0x2ee
            sub eax, edx
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
    L0046e402:
            _emit 0xdc
        _emit 0x0d
        _emit 0x70
        _emit 0xa0
        _emit 0x58
        _emit 0x00
            fstp qword ptr [gFrontend_throb_factor]
            call PossibleService
            mov eax, dword ptr [gCount_connected_items_indices]
            xor edx, edx
            test eax, eax
            jle L0046e452
            mov esi, offset gConnected_items_indices
    L0046e423:
            mov ecx, dword ptr [esi]
            add esi, 4
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            lea eax, [eax + eax*2]
            lea ecx, [ecx + eax*2]
            mov bl, byte ptr [ebp + ecx*8 + 0x188]
            lea eax, [ebp + ecx*8 + 0x188]
            and bl, 0xfe
            inc edx
            mov byte ptr [eax], bl
            mov eax, dword ptr [gCount_connected_items_indices]
            cmp edx, eax
            jl L0046e423
    L0046e452:
            mov dword ptr [gCount_connected_items_indices], 0
    L0046e45c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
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
