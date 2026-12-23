/* Original assembly of NetJoinGame. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049e970
int C2_NAKED C2_HOOK_FASTCALL NetJoinGame(tNet_game_details *pGame_details,char *pPlayer_name,int pCar_index) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            call PDNetJoinGame
            xor esi, esi
            mov dword ptr [esp + 0x10], eax
            cmp eax, esi
            jne L0049ec56
            mov ecx, edi
            mov dword ptr [gNet_service_disable], 1
            mov dword ptr [gINT_00690c30], esi
            mov dword ptr [gNet_mode], 3
            mov dword ptr [gCurrent_net_game], edi
            _emit 0xe8
        _emit 0x7d
        _emit 0xb7
        _emit 0x07
        _emit 0x00
            xor edx, edx
            mov cl, 2
            mov dword ptr [gLocal_net_ID], eax
            mov dword ptr [gNumber_of_net_players], esi
            mov dword ptr [gINT_0068d974], esi
            mov dword ptr [gINT_0068d988], esi
            mov dword ptr [gINT_00690234], esi
            mov dword ptr [gINT_0068d968], esi
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            xor edx, edx
            mov cl, 2
            mov dword ptr [esp + 0x14], eax
            call NetGetContentsSize
            mov ecx, dword ptr [esp + 0x14]
            lea ebp, [eax + ecx + 0x18]
            mov ecx, ebp
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L0049ea35
            mov al, byte ptr [esp + 0x14]
            mov byte ptr [esi + 0x18], bl
            and ebx, 0xff
            mov word ptr [esi + 0x14], 0xff
            mov word ptr [esi + 0x16], bp
            mov byte ptr [esi + 0x19], 2
            xor edx, edx
            mov byte ptr [ebx + esi + 0x19], 5
            mov dl, byte ptr [esi + 0x18]
            mov byte ptr [esi + edx + 0x18], al
    L0049ea35:
            mov ecx, dword ptr [esp + 0x1c]
            push 0
            push ecx
            lea edx, [esi + 0x1c]
            mov ecx, edi
            call FillInThisPlayer
            mov eax, dword ptr [gNet_mode]
            xor ebx, ebx
            cmp eax, ebx
            mov dword ptr [gNet_service_disable], ebx
            jne L0049ea5f
            cmp dword ptr [gJoin_list_mode], ebx
            je L0049ea85
    L0049ea5f:
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], edx
            call PDGetTotalTime
            mov edx, edi
            mov ecx, esi
            push ebx
            push ebx
            mov dword ptr [esi + 0x10], eax
            call AddToGuaranteeList
            mov edx, esi
            mov ecx, edi
            push edi
            call PDNetSendMessageToAddress
    L0049ea85:
            call PDGetTotalTime
            mov ebp, eax
    L0049ea8c:
            cmp dword ptr [gIn_net_service], ebx
            jne L0049eb9f
            cmp dword ptr [gNet_service_disable], ebx
            jne L0049eb9f
            call PDGetTotalTime
            mov edi, eax
            mov eax, dword ptr [gJoin_list_mode]
            cmp eax, ebx
            mov dword ptr [gIn_net_service], 1
            je L0049eaf6
            mov eax, dword ptr [gDynamic_messages]
            cmp eax, ebx
            je L0049eaea
    L0049eac7:
            mov ecx, dword ptr [gMessage_header_size]
            cmp byte ptr [eax + ecx + 0x1d], 0xff
            jne L0049eaea
            mov esi, dword ptr [eax]
            push eax
            call BrMemFree
            add esp, 4
            mov eax, esi
            cmp esi, ebx
            mov dword ptr [gDynamic_messages], eax
            jne L0049eac7
    L0049eaea:
            call DoNextJoinPoll
            call NetReceiveAndProcessMessages
            jmp L0049eb67
    L0049eaf6:
            cmp dword ptr [gNet_mode], ebx
            je L0049eb67
            mov eax, dword ptr [gDynamic_messages]
            cmp eax, ebx
            je L0049eb2a
    L0049eb07:
            mov edx, dword ptr [gMessage_header_size]
            cmp byte ptr [eax + edx + 0x1d], 0xff
            jne L0049eb2a
            mov esi, dword ptr [eax]
            push eax
            call BrMemFree
            add esp, 4
            mov eax, esi
            cmp esi, ebx
            mov dword ptr [gDynamic_messages], eax
            jne L0049eb07
    L0049eb2a:
            call NetReceiveAndProcessMessages
            mov edx, dword ptr [gLast_status_broadcast]
            mov eax, edi
            sub eax, edx
            cmp eax, 0x3e8
            jbe L0049eb4f
            call PDGetTotalTime
            mov dword ptr [gLast_status_broadcast], eax
            call BroadcastStatus
    L0049eb4f:
            call CheckForDisappearees
            cmp dword ptr [gNet_mode], 2
            jne L0049eb67
            call CheckForPendingStartRace
            call CheckForNeedyEnvironmentRecipients
    L0049eb67:
            cmp dword ptr [gJoin_list_mode], ebx
            jne L0049eb77
            cmp dword ptr [gNet_mode], ebx
            je L0049eb99
    L0049eb77:
            call ResendGuaranteedMessages
            mov ecx, dword ptr [gLast_flush_message]
            add ecx, 0xc8
            cmp edi, ecx
            ja L0049eb94
            cmp dword ptr [gProgram_state+0x28], ebx
            jne L0049eb99
    L0049eb94:
            call NetSendMessageStacks
    L0049eb99:
            mov dword ptr [gIn_net_service], ebx
    L0049eb9f:
            cmp dword ptr [gNumber_of_net_players], ebx
            jne L0049ebc9
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x7530
            jae L0049ebc9
            cmp dword ptr [gINT_0068d988], ebx
            jne L0049ebc9
            cmp dword ptr [gINT_0068d968], ebx
            je L0049ea8c
    L0049ebc9:
            mov dword ptr [gNet_service_disable], 1
            mov esi, offset gNet_players+0x48
    L0049ebd8:
            call PDGetTotalTime
            mov dword ptr [esi - 0x34], eax
            mov dword ptr [esi], 2
            add esi, 0xd4
            cmp esi, offset gViewable_car_list+0x18
            jl L0049ebd8
            cmp dword ptr [gNumber_of_net_players], ebx
            jne L0049ec56
            mov eax, dword ptr [gINT_0068d988]
            mov dword ptr [gNet_service_disable], ebx
            cmp eax, ebx
            je L0049ec29
            cmp dword ptr [gINT_00690234], ebx
            je L0049ec29
            mov dword ptr [esp + 0x10], 0xfffffffc
            mov eax, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 4
    L0049ec29:
            mov ecx, dword ptr [gCurrent_net_game]
            mov dword ptr [gNet_mode], ebx
            cmp ecx, ebx
            je L0049ec47
            push ecx
            call BrMemFree
            mov eax, dword ptr [gINT_0068d988]
            add esp, 4
    L0049ec47:
            neg eax
            sbb eax, eax
            mov dword ptr [gCurrent_net_game], ebx
            dec eax
            mov dword ptr [esp + 0x10], eax
    L0049ec56:
            mov eax, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 4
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
