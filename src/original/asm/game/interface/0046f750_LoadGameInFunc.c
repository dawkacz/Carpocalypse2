/* Original assembly of LoadGameInFunc. interface.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0046f750
int C2_NAKED C2_HOOK_FASTCALL LoadGameInFunc(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push esi
            mov esi, ecx
            xor ebx, ebx
            cmp dword ptr [esi + 0xad1c], ebx
            jne L0046f77e
            call LoadMenuSettings
            mov ecx, esi
            call FuckWithWidths
            mov esi, dword ptr [esi + 0x114]
            cmp esi, ebx
            je L0046f77e
            mov dword ptr [esi + 0xb8c0], 1
    L0046f77e:
            mov dword ptr [gFrontend_scrollbars_updated], ebx
            call EdgeTriggerModeOff
            call WaitForNoKeys
            call EdgeTriggerModeOn
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
            call StartSavedGamesList
            mov dword ptr [gFrontend_count_saved_games], eax
            mov dword ptr [gFrontend_load_game_index_top], ebx
            mov dword ptr [gFrontend_scroll_time_left], ebx
            mov dword ptr [gFrontend_scroll_time_increment], 0x19
            call PDGetTotalTime
            mov dword ptr [gFrontend_scroll_last_update], eax
            push ebx
            push 3
            call BrActorAllocate
            mov dword ptr [gFrontend_menu_camera], eax
            mov eax, dword ptr [eax + 0x5c]
            add esp, 8
            mov esi, offset gFrontend_billboard_actors
            mov byte ptr [eax + 4], bl
            mov word ptr [eax + 6], 0x3ffc
            mov dword ptr [eax + 8], 0x3f800000
            mov dword ptr [eax + 0xc], 0x40400000
            mov dword ptr [eax + 0x14], 0x44200000
            mov dword ptr [eax + 0x18], 0x43f00000
    L0046f804:
            call CreateAPOactor
            mov dword ptr [esi], eax
            add esi, 4
            cmp esi, offset gNet_settings
            jl L0046f804
            mov eax, dword ptr [gFrontend_billboard_actors]
            push 0xff
            push ebx
            push 0x80
            mov ecx, dword ptr [eax + 0x1c]
            mov edx, 0xff
            mov ecx, dword ptr [ecx + 0x40]
            call FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport
            mov dword ptr [gFrontend_APO_Colour_1], eax
            mov eax, dword ptr [gFrontend_billboard_actors]
            push 0xff
            push 0x80
            mov ecx, dword ptr [eax + 0x1c]
            push ebx
            xor edx, edx
            mov ecx, dword ptr [ecx + 0x40]
            call FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport
            mov dword ptr [gFrontend_APO_Colour_2], eax
            mov eax, dword ptr [gFrontend_billboard_actors]
            push 0xff
            push 0xff
            mov ecx, dword ptr [eax + 0x1c]
            push ebx
            xor edx, edx
            mov ecx, dword ptr [ecx + 0x40]
            call FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0xbbe
            mov dword ptr [gFrontend_APO_Colour_3], eax
            call DRS3StartSound
            xor eax, eax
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
    }
}
