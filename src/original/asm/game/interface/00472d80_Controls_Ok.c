/* Original assembly of Controls_Ok. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00472d80

int C2_NAKED C2_HOOK_FASTCALL Controls_Ok(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push esi
            push edi
            mov ebx, ecx
            mov dword ptr [gINT_00688748], 0xffffffff
            call WaitForNoKeys
            mov ecx, 0x1c
            mov eax, offset gKey_mapping+0x70
    L00472d9e:
            cmp dword ptr [eax], -2
            je L00472db6
            add eax, 4
            inc ecx
            cmp eax, offset gKey_mapping+0x130
            jle L00472d9e
            mov edi, dword ptr [gINT_00688748]
            jmp L00472dbe
    L00472db6:
            mov edi, ecx
            mov dword ptr [gINT_00688748], edi
    L00472dbe:
            cmp dword ptr [gJoystick_index], -1
            jne L00472e03
            mov edx, 0x1c
            mov ecx, offset gKey_mapping+0x70
    L00472dd1:
            mov eax, dword ptr [ecx]
            cmp eax, 0x6b
            jl L00472de1
            cmp eax, 0x8b
            jge L00472de8
            jmp L00472def
    L00472de1:
            cmp eax, 0x8b
            jl L00472df1
    L00472de8:
            cmp eax, 0x8f
            jge L00472df1
    L00472def:
            mov edi, edx
    L00472df1:
            add ecx, 4
            inc edx
            cmp ecx, offset gKey_mapping+0x130
            jle L00472dd1
            mov dword ptr [gINT_00688748], edi
    L00472e03:
            cmp edi, -1
            je L00472eb6
            mov ecx, dword ptr [gFrontend_controls_count_keys]
            xor esi, esi
            test ecx, ecx
            jle L00472e29
            mov eax, offset gControls_frontend_to_key_mapping_lut
    L00472e1d:
            cmp dword ptr [eax], edi
            je L00472e29
            inc esi
            add eax, 4
            cmp esi, ecx
            jl L00472e1d
    L00472e29:
            mov eax, dword ptr [gControls_scroller+0x8]
            mov ecx, dword ptr [gControls_scroller+0x4]
            cmp esi, eax
            jl L00472e3e
            add eax, ecx
            cmp esi, eax
            jl L00472e54
    L00472e3e:
            mov eax, dword ptr [gControls_scroller]
            mov dword ptr [gControls_scroller+0x8], esi
            sub eax, ecx
            cmp esi, eax
            jl L00472e54
            mov dword ptr [gControls_scroller+0x8], eax
    L00472e54:
            mov ecx, ebx
            call RefreshScrollSet
            mov eax, dword ptr [gControls_scroller+0x8]
            mov edi, dword ptr [gFrontend_selected_item_index]
            cmp esi, eax
            jl L00472e82
            mov ecx, dword ptr [gControls_scroller+0x4]
            lea edx, [eax + ecx]
            cmp esi, edx
            jg L00472e82
            sub esi, eax
            mov eax, dword ptr [gControls_scroller+0x10]
            add esi, eax
            jmp L00472e85
    L00472e82:
            or esi, 0xffffffff
    L00472e85:
            cmp esi, -1
            mov dword ptr [gFrontend_selected_item_index], esi
            jne L00472ea0
            mov ecx, offset gMatchFloat_00655ad8
            call PDFatalError
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
    L00472ea0:
            mov ecx, ebx
            call Controls_SlotActivated
            mov dword ptr [gFrontend_selected_item_index], edi
            mov eax, 4
            pop edi
            pop esi
            pop ebx
            ret
    L00472eb6:
            call SaveAllJoystickData
            xor eax, eax
            pop edi
            pop esi
            pop ebx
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
