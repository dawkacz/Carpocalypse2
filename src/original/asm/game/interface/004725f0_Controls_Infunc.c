/* Original assembly of Controls_Infunc. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004725f0

int C2_NAKED C2_HOOK_FASTCALL Controls_Infunc(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 0x208
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor edi, edi
            mov eax, dword ptr [esi + 0xad1c]
            mov dword ptr [esp + 0x14], esi
            cmp eax, edi
            jne L0047262c
            call LoadMenuSettings
            mov ecx, esi
            call FuckWithWidths
            mov esi, dword ptr [esi + 0x114]
            cmp esi, edi
            je L0047262c
            mov dword ptr [esi + 0xb8c0], 1
    L0047262c:
            mov dword ptr [gFrontend_scrollbars_updated], edi
            call EdgeTriggerModeOff
            call WaitForNoKeys
            call EdgeTriggerModeOn
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x118]
            push 0x655ac8
            mov dword ptr [gCurrent_frontend_scrollbars], edi
            mov dword ptr [gConnected_items], edi
            mov dword ptr [gPTR_00686508], edi
            call PathCat
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x118]
            call DRfopen
            mov ebx, eax
            cmp ebx, edi
            mov dword ptr [esp + 0x10], ebx
            jne L0047268e
            push 0x6a
            call FatalError
            add esp, 4
    L0047268e:
            mov ebp, offset gKey_names
    L00472693:
            push ebx
            mov edx, 0x100
            lea ecx, [esp + 0x1c]
            call PFfgets
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            mov eax, ecx
            test eax, eax
            jle L004726e4
    L004726b8:
            mov cl, byte ptr [esp + edx + 0x18]
            lea edi, [esp + edx + 0x18]
            cmp cl, 0x20
            jae L004726db
            mov ecx, eax
            lea esi, [edi + 1]
            sub ecx, edx
            mov ebx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            dec eax
            rep movsb
    L004726db:
            inc edx
            cmp edx, eax
            jl L004726b8
            mov ebx, dword ptr [esp + 0x10]
    L004726e4:
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            push 0xfd
            repne scasb
            not ecx
            push ecx
            call BrMemAllocate
            mov edx, eax
            lea edi, [esp + 0x20]
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            mov dword ptr [ebp], edx
            repne scasb
            not ecx
            sub edi, ecx
            add ebp, 4
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            cmp ebp, offset gFrontend_C_model_to
            rep movsb
            jl L00472693
            mov ecx, ebx
            call PFfclose
            mov ecx, dword ptr [gKey_map_index]
            lea eax, [esp + 0x18]
            xor ebx, ebx
            sub eax, 5
            mov dword ptr [gFrontend_controls_count_keys], 0x1d
            mov dword ptr [gOrig_key_map_index], ecx
            mov dword ptr [esp + 0x10], eax
            mov ebp, offset gBackup_key_mappings
    L00472763:
            push 0x655ab8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x1c]
            mov dword ptr [gKey_map_index], ebx
            call PathCat
            mov dl, byte ptr [gKey_map_index]
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            add dl, 0x30
            repne scasb
            mov eax, dword ptr [esp + 0x10]
            not ecx
            dec ecx
            mov byte ptr [ecx + eax], dl
            mov edx, 0x58f9e0
            lea ecx, [esp + 0x18]
            call DRfopen
            mov esi, eax
            test esi, esi
            jne L004727b8
            push 9
            call FatalError
            add esp, 4
    L004727b8:
            mov edi, offset gKey_mapping
    L004727bd:
            push edi
            push 0x58f418
            push esi
            call fscanf
            add edi, 4
            add esp, 0xc
            cmp edi, 0x74b714
            jl L004727bd
            mov ecx, esi
            call PFfclose
            mov edi, ebp
            add ebp, 0x134
            mov ecx, 0x4d
            mov esi, offset gKey_mapping
            inc ebx
            cmp ebp, offset gMatchData_00686eb0
            rep movsd
            jl L00472763
            mov eax, dword ptr [gOrig_key_map_index]
            mov edi, offset gKey_mapping
            mov dword ptr [gKey_map_index], eax
            lea ecx, [eax + eax*8]
            lea edx, [eax + ecx*2]
            mov ecx, 0x4d
            lea eax, [eax + edx*4]
            lea esi, [eax*4 + gBackup_key_mappings]
            rep movsd
            mov ecx, dword ptr [gJoystick_index]
            xor edi, edi
            mov dword ptr [gOrig_joystick_index], ecx
            mov dword ptr [gJoystick_index], edi
            call GetJoystickX
            fstp dword ptr [gMatchData_00688704]
            call GetJoystickY
            fstp dword ptr [gMatchData_00688708]
            call GetJoystickFBBGain
            mov dword ptr [gMatchData_0068870c], eax
            call PDIsJoystickDPadEnabled
            mov edx, dword ptr [gOrig_joystick_index]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [gMatchData_00688710], eax
            mov eax, dword ptr [gKey_map_index]
            add eax, 0x27
            mov dword ptr [gJoystick_index], edx
            push eax
            mov edx, 1
            mov ecx, esi
            call SelectThisItemIn
            mov ecx, dword ptr [gFrontend_controls_count_keys]
            mov eax, 0xec
            mov dword ptr [gControls_scroller], ecx
            mov ecx, esi
            mov dword ptr [gControls_scroller+0x4], 0xa
            mov dword ptr [gControls_scroller+0x8], edi
            mov dword ptr [gControls_scroller+0xc], 2
            mov dword ptr [gControls_scroller+0x10], 0x2b
            mov dword ptr [gControls_scroller+0x14], 0x35
            mov dword ptr [gControls_scroller+0x2c], edi
            mov dword ptr [gConnected_items], 0x688408
            mov byte ptr [gControls_slider_1], 0
            mov dword ptr [gControls_slider_1+0x4], 0xe
            mov dword ptr [gControls_slider_1+0x8], 1
            mov dword ptr [gControls_slider_1+0xc], eax
            mov dword ptr [gControls_slider_1+0x1c], 0x4729d0
            mov dword ptr [gControls_slider_1+0x14], edi
            mov dword ptr [gControls_slider_1+0x18], 0x40000000
            mov byte ptr [gControls_slider_2], 0
            mov dword ptr [gControls_slider_2+0x4], 0x13
            mov dword ptr [gControls_slider_2+0x8], 4
            mov dword ptr [gControls_slider_2+0xc], eax
            mov dword ptr [gControls_slider_2+0x1c], 0x4729f0
            mov dword ptr [gControls_slider_2+0x14], edi
            mov dword ptr [gControls_slider_2+0x18], 0x40000000
            mov byte ptr [gControls_slider_3], 0
            mov dword ptr [gControls_slider_3+0x4], 0x17
            mov dword ptr [gControls_slider_3+0x8], 7
            mov dword ptr [gControls_slider_3+0xc], eax
            mov dword ptr [gControls_slider_3+0x1c], 0x472a10
            mov dword ptr [gControls_slider_3+0x14], edi
            mov dword ptr [gControls_slider_3+0x18], 0x3f800000
            mov dword ptr [gControls_slider_1+0x20], 0x6883c8
            mov dword ptr [gControls_slider_2+0x20], 0x688ac0
            mov dword ptr [gControls_slider_3+0x20], edi
            mov dword ptr [gCurrent_frontend_scrollbars], 0x686f68
            call DisplayJoystickSettings
            mov ecx, esi
            call RefreshScrollSet
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x208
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
    }
}
