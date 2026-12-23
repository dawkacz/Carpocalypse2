/* Original assembly of FRONTEND_CreateMenu. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046c970
int C2_NAKED C2_HOOK_FASTCALL FRONTEND_CreateMenu(tFrontend_spec* pFrontend_spec) {
    __asm {
            sub esp, 0x204
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            push esi
            lea eax, [esp + 0x118]
            push offset gMatchFloat_00655854
            push eax
            mov dword ptr [esp + 0x1c], esi
            call sprintf
            add esp, 0xc
            lea edx, [esp + 0x114]
            xor ecx, ecx
            call PrintMemoryDump
            mov eax, dword ptr [esi + 0x108]
            test eax, eax
            je L0046c9b2
            mov ecx, esi
            call eax
    L0046c9b2:
            mov dword ptr [gFrontend_count_brender_items], 0
            mov eax, dword ptr [esi + 0x104]
            inc eax
            lea ebx, [esi + 0xae24]
            lea ebp, [eax - 1]
            mov eax, dword ptr [esi + 0x11c]
            and eax, 2
            test ebx, ebx
            je L0046cba9
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            je L0046cba9
            mov eax, dword ptr [gFrontend_remove_current_backdrop]
            test eax, eax
            jne L0046caae
            push 0x6556f0
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x18]
            call PathCat
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x14]
            push offset gMatchString_00655848
            call PathCat
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x114]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x114]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            sub edx, 4
            rep movsb
            lea edi, [esp + 0x114]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov byte ptr [ecx + edx], al
            lea eax, [esp + 0x114]
            push eax
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x18]
            call PathCat
            lea ecx, [esp + 0x14]
            call OpenPackFileAndSetTiffLoading
            mov edx, ebx
            lea ecx, [esp + 0x14]
            mov esi, eax
            call GetThisFuckingPixelmapPleaseMrTwatter
            mov ecx, esi
            mov dword ptr [gFrontend_backdrop], eax
            call ClosePackFileAndSetTiffLoading
            mov eax, dword ptr [gFrontend_backdrop]
            test eax, eax
            jne L0046cb8b
            jmp L0046cb7c
    L0046caae:
            mov eax, dword ptr [gFrontend_backdrop]
            test eax, eax
            je L0046cba9
            push eax
            call BrMapRemove
            mov edx, dword ptr [gFrontend_backdrop]
            add esp, 4
            push edx
            call BrPixelmapFree
            add esp, 4
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x14]
            push 0x6556f0
            call PathCat
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x14]
            push offset gMatchString_00655848
            call PathCat
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x114]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x114]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            sub edx, 4
            rep movsb
            lea edi, [esp + 0x114]
            or ecx, 0xffffffff
            repne scasb
            not ecx
            dec ecx
            mov byte ptr [ecx + edx], al
            lea eax, [esp + 0x114]
            push eax
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x18]
            call PathCat
            lea ecx, [esp + 0x14]
            call OpenPackFileAndSetTiffLoading
            mov edx, ebx
            lea ecx, [esp + 0x14]
            mov esi, eax
            call GetThisFuckingPixelmapPleaseMrTwatter
            mov ecx, esi
            mov dword ptr [gFrontend_backdrop], eax
            call ClosePackFileAndSetTiffLoading
            mov eax, dword ptr [gFrontend_backdrop]
            test eax, eax
            jne L0046cb8b
    L0046cb7c:
            push 0
            push offset gMatchFloat_00655818
            call BrFailure
            add esp, 8
    L0046cb8b:
            mov ecx, dword ptr [gFrontend_backdrop]
            call PixelmapSwapByteOrder
            mov ecx, dword ptr [gFrontend_backdrop]
            push ecx
            call BrMapAdd
            mov esi, dword ptr [esp + 0x14]
            add esp, 4
    L0046cba9:
            call StartMouseCursor
            xor edi, edi
            test ebp, ebp
            jle L0046cc3f
            mov eax, dword ptr [gFrontend_count_brender_items]
            add esi, 0x189
    L0046cbc3:
            mov ecx, dword ptr [esi - 0x29]
            test ecx, ecx
            je L0046cbd3
            mov ecx, dword ptr [ecx*4 + gFrontend_images]
            jmp L0046cbd5
    L0046cbd3:
            xor ecx, ecx
    L0046cbd5:
            mov edx, dword ptr [gFrontend_selected_item_index]
            push esi
            cmp edi, edx
            push ecx
            jne L0046cbf9
            mov edx, dword ptr [gFrontend_some_color]
            mov cx, word ptr [esi - 0x35]
            push edx
            mov dx, word ptr [esi - 0x39]
            push ecx
            mov cx, word ptr [esi - 0x3d]
            push edx
            push ecx
            jmp L0046cc0f
    L0046cbf9:
            mov ecx, dword ptr [gFrontend_some_color]
            mov dx, word ptr [esi - 0x35]
            push ecx
            mov cx, word ptr [esi - 0x39]
            push edx
            mov dx, word ptr [esi - 0x3d]
            push ecx
            push edx
    L0046cc0f:
            mov dx, word ptr [esi - 0x41]
            lea ecx, [eax + eax*4]
            lea eax, [eax + ecx*2]
            lea ecx, [eax*4 + gFrontend_brender_items]
            call FRONTEND_CreateMenuButton
            mov eax, dword ptr [gFrontend_count_brender_items]
            add esi, 0x158
            inc eax
            inc edi
            cmp edi, ebp
            mov dword ptr [gFrontend_count_brender_items], eax
            jl L0046cbc3
            mov esi, dword ptr [esp + 0x10]
    L0046cc3f:
            call PDGetTotalTime
            mov ecx, dword ptr [gFrontend_some_color]
            xor edx, edx
            push 0x676920
            push 0
            push ecx
            push 0
            push 0
            push 0
            mov ecx, offset gFrontend_brender_items+0x1104
            mov dword ptr [gFrontend_time_last_input], eax
            call FRONTEND_CreateMenuButton
            mov edx, dword ptr [gMouse_in_use]
            lea eax, [esp + 0x114]
            neg edx
            sbb edx, edx
            push esi
            and edx, 0x63
            push offset gMatchFloat_006557ec
            push eax
            mov dword ptr [gFrontend_selected_item_index], edx
            call sprintf
            add esp, 0xc
            lea edx, [esp + 0x114]
            xor ecx, ecx
            call PrintMemoryDump
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x204
            ret
    }
}
