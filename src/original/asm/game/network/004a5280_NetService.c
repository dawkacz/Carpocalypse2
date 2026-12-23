/* Original assembly of NetService. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a5280
void C2_NAKED C2_HOOK_FASTCALL NetService(int pIn_race) {
    __asm {
            mov eax, dword ptr [gIn_net_service]
            sub esp, 8
            push ebp
            xor ebp, ebp
            push edi
            cmp eax, ebp
            mov edi, ecx
            jne L004a570a
            cmp dword ptr [gNet_service_disable], ebp
            jne L004a570a
            push esi
            push ebx
            call PDGetTotalTime
            mov dword ptr [esp + 0x10], eax
            mov eax, dword ptr [gJoin_list_mode]
            cmp eax, ebp
            mov dword ptr [gIn_net_service], 1
            je L004a54c8
            mov eax, dword ptr [gDynamic_messages]
            mov bl, 0xff
            cmp eax, ebp
            je L004a52f1
    L004a52cf:
            mov ecx, dword ptr [gMessage_header_size]
            cmp byte ptr [eax + ecx + 0x1d], bl
            jne L004a52f1
            mov esi, dword ptr [eax]
            push eax
            call BrMemFree
            add esp, 4
            mov eax, esi
            cmp esi, ebp
            mov dword ptr [gDynamic_messages], eax
            jne L004a52cf
    L004a52f1:
            cmp dword ptr [gTime_for_next_one], ebp
            je L004a53de
            push 0xb5
            push 0x78
            call BrMemAllocate
            add esp, 8
            cmp eax, ebp
            mov dword ptr [gCurrent_join_poll_game], eax
            je L004a5459
            mov edx, dword ptr [gJoin_poll_index]
            mov ecx, eax
            call PDNetGetNextJoinGame
            test eax, eax
            je L004a53c0
            mov ecx, dword ptr [gCurrent_join_poll_game]
            mov edx, offset gAsmString_0065a2b4
            call PDNetJoinGame
            test eax, eax
            jne L004a539d
            xor edx, edx
            xor cl, cl
            mov dword ptr [gTime_for_next_one], ebp
            call NetGetContentsSize
            mov esi, eax
            add esi, 0x18
            mov ecx, esi
            call NetAllocateMessage
            cmp eax, ebp
            je L004a536f
            mov word ptr [eax + 0x14], 1
            mov word ptr [eax + 0x16], si
            mov byte ptr [eax + 0x19], 0
    L004a536f:
            mov ecx, dword ptr [gCurrent_join_poll_game]
            mov edx, eax
            push ecx
            call NetSendMessageToAddress
            mov dword ptr [gBastard_has_answered], ebp
            call PDGetTotalTime
            mov dword ptr [gAsk_time], eax
            mov eax, dword ptr [gJoin_poll_index]
            inc eax
            mov dword ptr [gJoin_poll_index], eax
            jmp L004a5459
    L004a539d:
            mov eax, dword ptr [gCurrent_join_poll_game]
            cmp eax, ebp
            je L004a53b5
            push eax
            call BrMemFree
            add esp, 4
            mov dword ptr [gCurrent_join_poll_game], ebp
    L004a53b5:
            inc dword ptr [gJoin_poll_index]
            jmp L004a5459
    L004a53c0:
            mov eax, dword ptr [gCurrent_join_poll_game]
            mov dword ptr [gJoin_poll_index], ebp
            cmp eax, ebp
            je L004a5459
            push eax
            call BrMemFree
            add esp, 4
            jmp L004a5453
    L004a53de:
            cmp dword ptr [gBastard_has_answered], ebp
            je L004a5412
            mov ecx, dword ptr [gCurrent_join_poll_game]
            call dword ptr [gAdd_proc]
            mov ecx, dword ptr [gCurrent_join_poll_game]
            cmp ecx, ebp
            je L004a5449
            cmp dword ptr [gNet_mode], 2
            jne L004a5444
            mov ecx, dword ptr [gCurrent_net_game]
            call PDNetHostFinishGame
            jmp L004a5449
    L004a5412:
            call PDGetTotalTime
            sub eax, dword ptr [gAsk_time]
            cmp eax, 0x2710
            jbe L004a5459
            mov ecx, dword ptr [gCurrent_join_poll_game]
            cmp ecx, ebp
            je L004a5449
            cmp dword ptr [gNet_mode], 2
            jne L004a5444
            mov ecx, dword ptr [gCurrent_net_game]
            call PDNetHostFinishGame
            jmp L004a5449
    L004a5444:
            call PDNetLeaveGame
    L004a5449:
            mov dword ptr [gTime_for_next_one], 1
    L004a5453:
            mov dword ptr [gCurrent_join_poll_game], ebp
    L004a5459:
            cmp dword ptr [gNet_mode], ebp
            jne L004a546d
            cmp dword ptr [gJoin_list_mode], ebp
            je L004a5697
    L004a546d:
            mov edi, dword ptr [gIn_net_service]
            mov dword ptr [gIn_net_service], 1
            mov ebp, 0x763a5059
    L004a5482:
            mov ecx, dword ptr [gCurrent_net_game]
            lea edx, [esp + 0x14]
            call NetGetNextMessage
            mov esi, eax
            test esi, esi
            je L004a54bb
            cmp word ptr [esi + 0x14], 0
            je L004a54b7
            call GetRaceTime
            cmp dword ptr [esi + 4], ebp
            jne L004a54b4
            mov edx, dword ptr [esp + 0x14]
            push eax
            mov ecx, esi
            call ReceivedMessage
    L004a54b4:
            mov byte ptr [esi + 0x19], bl
    L004a54b7:
            test esi, esi
            jne L004a5482
    L004a54bb:
            mov dword ptr [gIn_net_service], edi
            xor ebp, ebp
            jmp L004a568f
    L004a54c8:
            cmp dword ptr [gNet_mode], ebp
            je L004a568f
            mov eax, dword ptr [gDynamic_messages]
            mov bl, 0xff
            cmp eax, ebp
            je L004a5501
    L004a54df:
            mov edx, dword ptr [gMessage_header_size]
            cmp byte ptr [eax + edx + 0x1d], bl
            jne L004a5501
            mov esi, dword ptr [eax]
            push eax
            call BrMemFree
            add esp, 4
            mov eax, esi
            cmp esi, ebp
            mov dword ptr [gDynamic_messages], eax
            jne L004a54df
    L004a5501:
            cmp edi, ebp
            jne L004a556b
            cmp dword ptr [gNet_mode], ebp
            jne L004a5515
            cmp dword ptr [gJoin_list_mode], ebp
            je L004a556b
    L004a5515:
            mov edi, dword ptr [gIn_net_service]
            mov dword ptr [gIn_net_service], 1
            mov ebp, 0x763a5059
    L004a552a:
            mov ecx, dword ptr [gCurrent_net_game]
            lea edx, [esp + 0x14]
            call NetGetNextMessage
            mov esi, eax
            test esi, esi
            je L004a5563
            cmp word ptr [esi + 0x14], 0
            je L004a555f
            call GetRaceTime
            cmp dword ptr [esi + 4], ebp
            jne L004a555c
            mov edx, dword ptr [esp + 0x14]
            push eax
            mov ecx, esi
            call ReceivedMessage
    L004a555c:
            mov byte ptr [esi + 0x19], bl
    L004a555f:
            test esi, esi
            jne L004a552a
    L004a5563:
            mov dword ptr [gIn_net_service], edi
            xor ebp, ebp
    L004a556b:
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [gLast_status_broadcast]
            sub eax, edx
            cmp eax, 0x3e8
            jbe L004a564c
            call PDGetTotalTime
            mov dword ptr [gLast_status_broadcast], eax
            mov eax, dword ptr [gNet_mode]
            sub eax, 2
            je L004a55ee
            dec eax
            jne L004a5647
            xor edx, edx
            mov cl, 0xb
            call NetBuildMessage
            mov esi, eax
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov dx, word ptr [ecx*4 + gNet_players+0x48]
            mov word ptr [esi + 0x1a], dx
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            cmp eax, ebp
            je L004a5647
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov edx, esi
            mov ecx, edi
            push edi
            mov dword ptr [esi + 0x10], eax
            call PDNetSendMessageToAddress
            jmp L004a5647
    L004a55ee:
            mov edx, dword ptr [gNumber_of_net_players]
            mov cl, 0x2e
            call NetBuildMessage
            mov dword ptr [eax + 0x1c], ebp
            mov cl, byte ptr [gNumber_of_net_players]
            mov byte ptr [eax + 0x20], cl
            mov edx, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            cmp edx, ebp
            jle L004a563a
            mov esi, offset gNet_players+0x48
    L004a5618:
            mov edx, dword ptr [esi - 0x24]
            mov edi, dword ptr [eax + 0x1c]
            add edi, edx
            inc ecx
            mov dword ptr [eax + 0x1c], edi
            mov dl, byte ptr [esi]
            mov byte ptr [ecx + eax + 0x20], dl
            mov edx, dword ptr [gNumber_of_net_players]
            add esi, 0xd4
            cmp ecx, edx
            jl L004a5618
    L004a563a:
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            call NetSendMessageToAllPlayers
    L004a5647:
            call NetSendMessageStacks
    L004a564c:
            call CheckForDisappearees
            cmp dword ptr [gNet_mode], 2
            jne L004a568f
            cmp dword ptr [gSynch_race_start], ebp
            je L004a568a
            mov edx, dword ptr [gNumber_of_net_players]
            mov eax, 1
            cmp edx, eax
            jle L004a5685
            mov ecx, offset gNet_players+0x134
    L004a5676:
            cmp dword ptr [ecx], ebp
            jne L004a568a
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a5676
    L004a5685:
            call SignalToStartRace
    L004a568a:
            call CheckForNeedyEnvironmentRecipients
    L004a568f:
            cmp dword ptr [gJoin_list_mode], ebp
            jne L004a569f
    L004a5697:
            cmp dword ptr [gNet_mode], ebp
            je L004a5702
    L004a569f:
            call ResendGuaranteedMessages
            mov eax, dword ptr [gLast_flush_message]
            mov ecx, dword ptr [esp + 0x10]
            add eax, 0xc8
            cmp ecx, eax
            ja L004a56be
            cmp dword ptr [gProgram_state+0x28], ebp
            jne L004a5702
    L004a56be:
            call PDGetTotalTime
            mov dword ptr [gLast_flush_message], eax
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebp
            jle L004a5702
            mov esi, offset gNet_players+0xcc
    L004a56d8:
            mov edx, dword ptr [esi]
            cmp edx, ebp
            je L004a56f2
            mov ecx, dword ptr [esi - 0xa8]
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetReallySendMessageToPlayer
            mov dword ptr [esi], ebp
    L004a56f2:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L004a56d8
    L004a5702:
            pop ebx
            mov dword ptr [gIn_net_service], ebp
            pop esi
    L004a570a:
            pop edi
            pop ebp
            add esp, 8
            ret
    }
}
