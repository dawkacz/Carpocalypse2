/* Original assembly of NetLeaveGame. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049dc90
void C2_NAKED C2_HOOK_FASTCALL NetLeaveGame(tNet_game_details* pNet_game) {
    __asm {
            sub esp, 0x108
            push ebp
            push edi
            mov edi, ecx
            push offset gMatchFloat_0065a294
            mov dword ptr [esp + 0x10], edi
            call dr_dprintf
            mov eax, dword ptr [gNet_mode]
            xor ebp, ebp
            add esp, 4
            cmp eax, ebp
            je L0049e0d0
            push esi
            mov esi, 1
            cmp eax, 2
            push ebx
            mov dword ptr [gOnly_receive_guarantee_replies], esi
            jne L0049de42
            push offset gMatchFloat_0065a27c
            call dr_dprintf
            add esp, 4
            mov dword ptr [gDont_allow_joiners], esi
            call PDGetTotalTime
            mov dword ptr [gLast_flush_message], eax
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebp
            jle L0049dd27
            mov esi, offset gNet_players+0xcc
    L0049dcfd:
            mov edx, dword ptr [esi]
            cmp edx, ebp
            je L0049dd17
            mov eax, dword ptr [esi - 0xa8]
            mov ecx, dword ptr [gCurrent_net_game]
            push eax
            call NetReallySendMessageToPlayer
            mov dword ptr [esi], ebp
    L0049dd17:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L0049dcfd
    L0049dd27:
            push offset gMatchFloat_0065a264
            call dr_dprintf
            add esp, 4
            xor edx, edx
            mov cl, 9
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            xor edx, edx
            mov cl, 9
            mov dword ptr [esp + 0x10], eax
            call NetGetContentsSize
            mov ecx, dword ptr [esp + 0x10]
            lea edi, [eax + ecx + 0x18]
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            cmp esi, ebp
            je L0049dd93
            mov al, byte ptr [esp + 0x10]
            mov byte ptr [esi + 0x18], bl
            and ebx, 0xff
            mov word ptr [esi + 0x14], 0xff
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 9
            xor edx, edx
            mov byte ptr [esi + ebx + 0x19], 5
            mov dl, byte ptr [esi + 0x18]
            mov byte ptr [esi + edx + 0x18], al
    L0049dd93:
            push offset gMatchFloat_0065a24c
            call dr_dprintf
            mov eax, dword ptr [gIn_net_service]
            add esp, 4
            cmp eax, ebp
            je L0049ddb9
            mov dword ptr [gIn_net_service], ebp
            mov dword ptr [esp + 0x10], 1
            jmp L0049ddbd
    L0049ddb9:
            mov dword ptr [esp + 0x10], ebp
    L0049ddbd:
            push offset gMatchFloat_0065a234
            call dr_dprintf
            mov eax, dword ptr [gNumber_of_net_players]
            add esp, 4
            cmp eax, 1
            jne L0049ddda
            mov byte ptr [esi + 0x19], 0xff
            jmp L0049de0f
    L0049ddda:
            xor ebx, ebx
            test eax, eax
            jle L0049de0f
            mov edi, offset gNet_players+0x24
    L0049dde5:
            cmp ebx, dword ptr [gThis_net_player_index]
            je L0049de04
            mov ecx, dword ptr [edi]
            push 0
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, esi
            call NetGuaranteedSendMessageToPlayer
            or ebp, eax
            mov eax, dword ptr [gNumber_of_net_players]
    L0049de04:
            inc ebx
            add edi, 0xd4
            cmp ebx, eax
            jl L0049dde5
    L0049de0f:
            push offset gMatchFloat_0065a21c
            call dr_dprintf
            mov eax, dword ptr [esp + 0x14]
            add esp, 4
            test eax, eax
            je L0049de2e
            mov dword ptr [gIn_net_service], 1
    L0049de2e:
            push offset gMatchFloat_0065a204
            call dr_dprintf
            add esp, 4
            xor ebp, ebp
            jmp L0049df88
    L0049de42:
            cmp dword ptr [gINT_0068d968], ebp
            jne L0049df88
            xor edx, edx
            mov cl, 8
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            xor edx, edx
            mov cl, 8
            mov dword ptr [esp + 0x10], eax
            call NetGetContentsSize
            mov edx, dword ptr [esp + 0x10]
            lea esi, [eax + edx + 0x18]
            mov ecx, esi
            call NetAllocateMessage
            cmp eax, ebp
            je L0049deab
            mov dl, byte ptr [esp + 0x10]
            mov byte ptr [eax + 0x18], bl
            and ebx, 0xff
            mov word ptr [eax + 0x14], 0xff
            mov word ptr [eax + 0x16], si
            mov byte ptr [eax + 0x19], 8
            xor ecx, ecx
            mov byte ptr [eax + ebx + 0x19], 5
            mov cl, byte ptr [eax + 0x18]
            mov byte ptr [eax + ecx + 0x18], dl
    L0049deab:
            mov ecx, dword ptr [gNet_players+0x24]
            push ebp
            push ecx
            mov edx, eax
            mov ecx, edi
            call NetGuaranteedSendMessageToPlayer
            mov edi, offset gProgram_state+0x1a10
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x18]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, 0x4a
            call GetMiscString
            mov edx, eax
            mov edi, 0x58f640
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea ebx, [esp + 0x18]
            mov esi, edi
            mov edi, ebx
            mov ebx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            lea ebx, [esp + 0x18]
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, ebx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [gNet_mode]
            mov ecx, edx
            and ecx, 3
            cmp eax, ebp
            rep movsb
            je L0049df88
            xor edx, edx
            mov cl, 0xd
            call NetStartBroadcastContents
            mov edx, eax
            cmp edx, ebp
            je L0049df88
            lea edi, [esp + 0x18]
            or ecx, 0xffffffff
            xor eax, eax
            lea ebx, [edx + 2]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, edx
            call NetBroadcastContents
    L0049df88:
            push offset gMatchFloat_0065a1ec
            call dr_dprintf
            mov eax, dword ptr [gNumber_of_net_players]
            add esp, 4
            xor esi, esi
            cmp eax, ebp
            jle L0049dfb1
    L0049dfa0:
            mov ecx, esi
            call DisposeCarN
            mov eax, dword ptr [gNumber_of_net_players]
            inc esi
            cmp esi, eax
            jl L0049dfa0
    L0049dfb1:
            push offset gMatchFloat_0065a1d4
            call dr_dprintf
            add esp, 4
            mov ecx, offset gOur_car_storage_space
            call ClearOutStorageSpace
            push offset gMatchFloat_0065a1bc
            call dr_dprintf
            add esp, 4
            mov ecx, offset gNet_cars_storage_space
            call ClearOutStorageSpace
            push offset gMatchFloat_0065a1a4
            call dr_dprintf
            mov eax, dword ptr [gIn_net_service]
            add esp, 4
            cmp eax, ebp
            je L0049e002
            mov dword ptr [gIn_net_service], ebp
            mov ebx, 1
            jmp L0049e004
    L0049e002:
            xor ebx, ebx
    L0049e004:
            call PDGetTotalTime
            mov dword ptr [gLast_flush_message], eax
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebp
            jle L0049e048
            mov esi, offset gNet_players+0xcc
    L0049e01e:
            mov edx, dword ptr [esi]
            cmp edx, ebp
            je L0049e038
            mov ecx, dword ptr [esi - 0xa8]
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetReallySendMessageToPlayer
            mov dword ptr [esi], ebp
    L0049e038:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L0049e01e
    L0049e048:
            call PDGetTotalTime
            mov esi, eax
            mov eax, dword ptr [gNext_guarantee]
            cmp eax, ebp
            je L0049e075
    L0049e058:
            call PDGetTotalTime
            sub eax, esi
            cmp eax, 0x1388
            jae L0049e075
            xor ecx, ecx
            call NetService
            cmp dword ptr [gNext_guarantee], ebp
            jne L0049e058
    L0049e075:
            mov eax, dword ptr [gNet_mode]
            mov ecx, dword ptr [gCurrent_net_game]
            mov esi, 2
            cmp eax, esi
            jne L0049e090
            call PDNetHostFinishGame
            jmp L0049e095
    L0049e090:
            call PDNetLeaveGame
    L0049e095:
            cmp ebx, ebp
            je L0049e0a3
            mov dword ptr [gIn_net_service], 1
    L0049e0a3:
            push offset gMatchFloat_0065a18c
            mov dword ptr [gCurrent_net_game], ebp
            mov dword ptr [gNet_mode], ebp
            mov dword ptr [gNumber_of_net_players], ebp
            mov dword ptr [gProgram_state+0xa4], esi
            mov dword ptr [gOnly_receive_guarantee_replies], ebp
            call dr_dprintf
            add esp, 4
            pop ebx
            pop esi
    L0049e0d0:
            pop edi
            pop ebp
            add esp, 0x108
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            jmp PDNetSetPlayerSystemInfo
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
            jmp PDNetDisposePlayer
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
