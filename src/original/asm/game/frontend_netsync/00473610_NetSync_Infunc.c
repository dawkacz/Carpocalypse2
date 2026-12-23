/* Original assembly of NetSync_Infunc. frontend_netsync.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00473610
int C2_NAKED C2_HOOK_FASTCALL NetSync_Infunc(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ebx, ebx
            push edi
            mov eax, dword ptr [esi + 0xad1c]
            mov ebp, 1
            cmp eax, ebx
            jne L00473643
            call LoadMenuSettings
            mov ecx, esi
            call FuckWithWidths
            mov eax, dword ptr [esi + 0x114]
            cmp eax, ebx
            je L00473643
            mov dword ptr [eax + 0xb8c0], ebp
    L00473643:
            mov dword ptr [gFrontend_scrollbars_updated], ebx
            call EdgeTriggerModeOff
            call WaitForNoKeys
            call EdgeTriggerModeOn
            mov dword ptr [gCurrent_frontend_scrollbars], ebx
            mov dword ptr [gConnected_items], ebx
            mov dword ptr [gPTR_00686508], ebx
            call PDGetTotalTime
            mov edx, dword ptr [gNumber_of_net_players]
            mov edi, eax
            xor eax, eax
            cmp edx, ebx
            jle L004736b1
            mov ebx, dword ptr [gThis_net_player_index]
            mov ecx, offset gNet_players+0x48
    L00473688:
            cmp eax, ebx
            je L004736a4
            mov ebp, edi
            sub ebp, dword ptr [ecx - 0x34]
            cmp ebp, 0xea60
            jbe L0047369f
            mov dword ptr [ecx], 5
    L0047369f:
            mov ebp, 1
    L004736a4:
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L00473688
            xor ebx, ebx
    L004736b1:
            cmp dword ptr [gNet_mode], 3
            jne L004736df
            cmp dword ptr [gLast_host_query], ebx
            jne L004736df
            xor edx, edx
            mov cl, 0xe
            call NetBuildGuaranteedMessage
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            push ebx
            call NetGuaranteedSendMessageToHost
            mov dword ptr [gLast_host_query], edi
    L004736df:
            mov eax, dword ptr [gFrontend_net_mode]
            mov edi, 2
            cmp eax, edi
            jne L0047371a
            mov eax, dword ptr [gNo_races_yet]
            cmp eax, ebx
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x40]
            je L00473704
            cmp ecx, ebx
            jne L0047370b
            jmp L00473708
    L00473704:
            cmp ecx, ebx
            jne L0047370b
    L00473708:
            mov dword ptr [eax + 0x40], ebp
    L0047370b:
            call SetUpNetCarPositions
            call PDGetTotalTime
            mov dword ptr [gNet_synch_start], eax
    L0047371a:
            lea eax, [esi + 0x3f8]
            mov ecx, 0xc
    L00473725:
            mov dword ptr [eax], 0xa0
            add eax, 0x158
            dec ecx
            jne L00473725
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x54], ebx
            je L00473773
            mov ecx, 0x48
            call GetMiscString
            mov ecx, dword ptr [gCurrent_net_game]
            push eax
            mov ecx, dword ptr [ecx + 0x74]
            add ecx, 0x3b
            call GetMiscString
            mov ecx, 0xcf
            push eax
            call GetMiscString
            lea edx, [esi + 0x2e1]
            push eax
            push offset gMatchString_00655b1c
            push edx
            jmp L004737a6
    L00473773:
            mov ecx, 0x47
            call GetMiscString
            push eax
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x74]
            add ecx, 0x3b
            call GetMiscString
            mov ecx, 0xcf
            push eax
            call GetMiscString
            lea ecx, [esi + 0x2e1]
            push eax
            push offset gMatchString_00655b1c
            push ecx
    L004737a6:
            call sprintf
            mov eax, dword ptr [gNet_mode]
            add esp, 0x14
            cmp eax, edi
            jne L0047382d
            cmp dword ptr [gNo_races_yet], ebx
            je L004737f9
            mov ecx, esi
            mov dword ptr [esi + 0x2448], ebp
            mov dword ptr [esi + 0x244c], ebp
            mov dword ptr [esi + 0x25a0], ebp
            mov dword ptr [esi + 0x25a4], ebp
            mov dword ptr [esi + 0x2420], 0xe
            mov dword ptr [esi + 0x2578], 0x15
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004737f9:
            mov ecx, esi
            mov dword ptr [esi + 0x2448], 0xffffffff
            mov dword ptr [esi + 0x244c], ebx
            mov dword ptr [esi + 0x25a0], ebp
            mov dword ptr [esi + 0x25a4], ebp
            mov dword ptr [esi + 0x2578], 0x15
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0047382d:
            mov ecx, esi
            mov dword ptr [esi + 0x2448], 0xffffffff
            mov dword ptr [esi + 0x244c], ebx
            mov dword ptr [esi + 0x25a0], ebp
            mov dword ptr [esi + 0x25a4], ebp
            mov dword ptr [esi + 0x2578], 0xb3
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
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
