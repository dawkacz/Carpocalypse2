/* Original assembly of SetRecovery. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00442300
void C2_NAKED C2_HOOK_FASTCALL SetRecovery(void) {
    __asm {
            mov eax, dword ptr [gINT_0068b8e4]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gINT_0068b8e8]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gRace_finished]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gProgram_state+0x280]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gWait_for_it]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gHad_auto_recover]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gPalette_fade_time]
            test eax, eax
            jne L004424f6
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004424e2
            mov eax, dword ptr [gProgram_state+0x194c]
            test eax, eax
            je L00442428
            mov eax, dword ptr [gCancel_recover]
            test eax, eax
            je L004424f6
            call GetRaceTime
            mov ecx, dword ptr [gProgram_state+0x194c]
            add eax, 0x258
            cmp ecx, eax
            jbe L004423fd
            mov eax, dword ptr [gINT_0067c470]
            mov dword ptr [gProgram_state+0x194c], 0
            test eax, eax
            jne L004423dc
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004423c3
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x74]
            fld dword ptr [ecx*4 + gRecovery_cost+0xc]
            jmp L004423d0
    L004423c3:
            mov edx, dword ptr [gProgram_state+0x20]
            fld dword ptr [edx*4 + gRecovery_cost]
    L004423d0:
            call _ftol
            mov ecx, eax
            call EarnCredits
    L004423dc:
            push 0
            mov ecx, 0x7d
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x7d0
            call NewTextHeadupSlot2
            ret
    L004423fd:
            push 1
            mov ecx, 0xf2
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x7d0
            call NewTextHeadupSlot2
            mov dword ptr [gToo_late], 1
            ret
    L00442428:
            mov dword ptr [gCancel_recover], 1
            call CheckRecoverCost
            test eax, eax
            je L004424f6
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 7
            jne L0044248f
            mov ecx, dword ptr [gThis_net_player_index]
            mov eax, dword ptr [gIt_or_fox]
            cmp ecx, eax
            jne L00442475
            call GetRaceTime
            add eax, 0x1388
            mov dword ptr [gToo_late], 0
            mov dword ptr [gProgram_state+0x194c], eax
            ret
    L00442475:
            call GetRaceTime
            add eax, 0x3e8
            mov dword ptr [gToo_late], 0
            mov dword ptr [gProgram_state+0x194c], eax
            ret
    L0044248f:
            cmp eax, 6
            jne L004424c8
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [edx*4 + gNet_players+0x80]
            test eax, eax
            je L004424c8
            call GetRaceTime
            add eax, 0x1f4
            mov dword ptr [gToo_late], 0
            mov dword ptr [gProgram_state+0x194c], eax
            ret
    L004424c8:
            call GetRaceTime
            add eax, 0xbb8
            mov dword ptr [gToo_late], 0
            mov dword ptr [gProgram_state+0x194c], eax
            ret
    L004424e2:
            mov dword ptr [gRecover_car], 1
            mov dword ptr [gRecover_timer], 0
    L004424f6:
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
