/* Original assembly of Generic_FindNextActiveItem. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00471dd0
int C2_NAKED C2_HOOK_FASTCALL Generic_FindNextActiveItem(tFrontend_spec* pFrontend, int pItem) {
    __asm {
            sub esp, 0x20
            mov eax, dword ptr [gFrontend_selected_item_index]
            push ebx
            push ebp
            mov ebp, edx
            mov dword ptr [esp + 0x20], eax
            mov eax, dword ptr [gCurrent_frontend_scrollbars]
            mov edx, ecx
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [gFrontend_selected_item_index], ebp
            je L00471e26
    L00471dfb:
            mov ecx, dword ptr [eax + 4]
            cmp ebp, ecx
            jl L00471e0d
            add ecx, 3
            cmp ebp, ecx
            jl L004720cb
    L00471e0d:
            mov ecx, dword ptr [eax + 8]
            cmp ebp, ecx
            jl L00471e1f
            add ecx, 3
            cmp ebp, ecx
            jl L004720cb
    L00471e1f:
            mov eax, dword ptr [eax + 0x20]
            test eax, eax
            jne L00471dfb
    L00471e26:
            mov dword ptr [esp + 0x18], 0
    L00471e2e:
            mov eax, ebp
            shl eax, 3
            sub eax, ebp
            lea ecx, [eax + eax*2]
            lea eax, [ebp + ecx*2]
            mov ecx, dword ptr [edx + eax*8 + 0x170]
            mov eax, dword ptr [gPTR_00686508]
            test eax, eax
            mov dword ptr [esp + 0x2c], ecx
            je L00471e6d
    L00471e50:
            cmp ebp, dword ptr [eax]
            je L00471e67
            cmp ebp, dword ptr [eax + 4]
            je L00471e67
            cmp ebp, dword ptr [eax + 8]
            je L00471e67
            mov eax, dword ptr [eax + 0xc]
            test eax, eax
            jne L00471e50
            jmp L00471e6d
    L00471e67:
            mov dword ptr [esp + 0x20], eax
            jmp L00471e75
    L00471e6d:
            mov dword ptr [esp + 0x20], 0
    L00471e75:
            mov ebx, dword ptr [gConnected_items]
            test ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            je L00471f29
    L00471e87:
            mov edx, dword ptr [ebx + 0xc]
            xor eax, eax
            test edx, edx
            jle L00471ea8
            mov esi, dword ptr [ebx + 4]
            lea ecx, [ebx + 0x10]
    L00471e96:
            mov edi, dword ptr [ecx]
            lea edi, [edi + esi - 1]
            cmp ebp, edi
            je L00471ea8
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L00471e96
    L00471ea8:
            cmp eax, edx
            jl L00471eb3
            mov ebx, dword ptr [ebx + 0x2c]
            test ebx, ebx
            jne L00471e87
    L00471eb3:
            test ebx, ebx
            mov dword ptr [esp + 0x10], ebx
            je L00471f29
            mov esi, dword ptr [ebx + 0xc]
            or edi, 0xffffffff
            xor ecx, ecx
            test esi, esi
            jle L00471ef1
            lea edx, [ebx + 0x10]
    L00471eca:
            mov eax, dword ptr [edx]
            cmp ebp, eax
            jl L00471edd
            mov ebx, dword ptr [ebx + 4]
            add ebx, eax
            cmp ebp, ebx
            jl L00471ee7
            mov ebx, dword ptr [esp + 0x10]
    L00471edd:
            inc ecx
            add edx, 4
            cmp ecx, esi
            jl L00471eca
            jmp L00471ef1
    L00471ee7:
            mov ebx, dword ptr [esp + 0x10]
            mov edi, ebp
            sub edi, dword ptr [ebx + ecx*4 + 0x10]
    L00471ef1:
            cmp edi, -1
            jne L00471efa
            or eax, edi
            jmp L00471eff
    L00471efa:
            mov eax, dword ptr [ebx + 8]
            add eax, edi
    L00471eff:
            mov ecx, dword ptr [ebx + 8]
            mov edx, dword ptr [ebx + 4]
            add edx, ecx
            lea esi, [edx - 1]
            cmp eax, esi
            jne L00471f29
            cmp edx, dword ptr [ebx]
            jge L00471f29
            inc ecx
            mov dword ptr [ebx + 8], ecx
            mov ecx, dword ptr [esp + 0x14]
            call RefreshScrollSet
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret
    L00471f29:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, 1
            mov dword ptr [esp + 0x24], eax
            mov ecx, dword ptr [ecx + 0x104]
            cmp ecx, eax
            jle L004720b8
    L00471f44:
            add eax, ebp
            cdq
            idiv ecx
            mov eax, edx
            lea esi, [eax + 1]
            mov edx, esi
            shl edx, 3
            sub edx, esi
            lea edx, [edx + edx*2]
            lea ecx, [esi + edx*2]
            mov edx, dword ptr [esp + 0x14]
            cmp dword ptr [edx + ecx*8], 1
            jl L00472078
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea ecx, [edx + edx*2]
            lea edx, [eax + ecx*2]
            mov ecx, dword ptr [esp + 0x14]
            lea esi, [ecx + edx*8]
            mov ecx, dword ptr [ecx + edx*8 + 0x15c]
            test ecx, ecx
            je L00472078
            mov edx, dword ptr [gCurrent_frontend_scrollbars]
            mov dword ptr [gFrontend_selected_item_index], eax
            test edx, edx
            je L00471fbe
    L00471f9b:
            mov ecx, dword ptr [edx + 4]
            cmp eax, ecx
            jl L00471fa9
            add ecx, 3
            cmp eax, ecx
            jl L00471fc0
    L00471fa9:
            mov ecx, dword ptr [edx + 8]
            cmp eax, ecx
            jl L00471fb7
            add ecx, 3
            cmp eax, ecx
            jl L00471fc0
    L00471fb7:
            mov edx, dword ptr [edx + 0x20]
            test edx, edx
            jne L00471f9b
    L00471fbe:
            xor edx, edx
    L00471fc0:
            mov ecx, dword ptr [esp + 0x18]
            test ecx, ecx
            je L00471fd0
            cmp edx, ecx
            je L00472078
    L00471fd0:
            test edx, edx
            je L00471fdd
            test byte ptr [edx], 1
            jne L00472078
    L00471fdd:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edx + 0xad18]
            test ecx, ecx
            je L00471ffb
            mov ecx, dword ptr [esp + 0x2c]
            test ecx, ecx
            je L00471ffb
            cmp ecx, dword ptr [esi + 0x170]
            je L00472078
    L00471ffb:
            test ebx, ebx
            je L00472043
            mov esi, dword ptr [gConnected_items]
            test esi, esi
            je L00472037
    L00472009:
            mov ecx, dword ptr [esi + 0xc]
            xor edi, edi
            test ecx, ecx
            jle L00472030
            lea ebx, [esi + 0x10]
    L00472015:
            mov edx, dword ptr [ebx]
            cmp eax, edx
            jl L00472028
            mov ebp, dword ptr [esi + 4]
            add ebp, edx
            cmp eax, ebp
            mov ebp, dword ptr [esp + 0x1c]
            jl L00472039
    L00472028:
            inc edi
            add ebx, 4
            cmp edi, ecx
            jl L00472015
    L00472030:
            mov esi, dword ptr [esi + 0x2c]
            test esi, esi
            jne L00472009
    L00472037:
            xor esi, esi
    L00472039:
            mov ecx, dword ptr [esp + 0x10]
            cmp esi, ecx
            mov ebx, ecx
            je L00472078
    L00472043:
            mov ecx, dword ptr [esp + 0x20]
            test ecx, ecx
            je L004720a6
            mov edx, dword ptr [gPTR_00686508]
            test edx, edx
            je L0047206a
    L00472055:
            cmp eax, dword ptr [edx]
            je L0047206c
            cmp eax, dword ptr [edx + 4]
            je L0047206c
            cmp eax, dword ptr [edx + 8]
            je L0047206c
            mov edx, dword ptr [edx + 0xc]
            test edx, edx
            jne L00472055
    L0047206a:
            xor edx, edx
    L0047206c:
            cmp ecx, edx
            je L00472078
            test edx, edx
            je L004720a6
            cmp dword ptr [edx], eax
            je L004720a6
    L00472078:
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x24]
            inc eax
            mov ecx, dword ptr [ecx + 0x104]
            mov dword ptr [esp + 0x24], eax
            cmp eax, ecx
            jl L00471f44
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [gFrontend_selected_item_index], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret
    L004720a6:
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [gFrontend_selected_item_index], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret
    L004720b8:
            mov eax, dword ptr [esp + 0x28]
            pop edi
            pop esi
            mov dword ptr [gFrontend_selected_item_index], eax
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x20
            ret
    L004720cb:
            mov dword ptr [esp + 0x18], eax
            jmp L00471e2e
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
