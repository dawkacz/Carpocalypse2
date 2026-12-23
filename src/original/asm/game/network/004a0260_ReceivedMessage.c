/* Original assembly of ReceivedMessage. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a0260
void C2_NAKED C2_HOOK_FASTCALL ReceivedMessage(tNet_message* pMessage, void* pSender_address, tU32 pReceive_time) {
    __asm {
            sub esp, 0x11c
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            mov dword ptr [esp + 0x20], edx
            cmp word ptr [ebp + 0x14], 0xff
            lea ebx, [ebp + 0x18]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x10], ebx
            jne L004a0289
            mov word ptr [ebp + 0x14], 2
    L004a0289:
            mov eax, dword ptr [gTimers_stack_size]
            test eax, eax
            mov dword ptr [eax*4 + gTimers_stack], 0xf
            je L004a02c1
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor ecx, ecx
            mov cl, byte ptr [esi + gTimers+0x8]
            jmp L004a02dd
    L004a02c1:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
    L004a02dd:
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov dword ptr [gTimers+0x1b0], eax
            mov eax, dword ptr [gTimers_stack_size]
            inc eax
            mov esi, ebx
            xor edx, edx
            mov dword ptr [gTimers_stack_size], eax
            mov dl, byte ptr [esi]
            mov ax, word ptr [ebp + 0x14]
            add edx, esi
            cmp ax, 1
            jbe L004a03f2
            cmp ax, 1
            mov dword ptr [esp + 0x1c], 1
            jbe L004a03f2
            mov ecx, dword ptr [gINT_00690c50]
    L004a033e:
            cmp byte ptr [edx + 1], 5
            jne L004a03cf
            mov di, word ptr [edx + 2]
            xor ebp, ebp
            mov eax, offset gReceived_message_cache+0x8
    L004a0353:
            cmp di, word ptr [eax + 4]
            jne L004a0373
            mov ebx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [ebx + 8]
            cmp ebx, dword ptr [eax]
            jne L004a036f
            movzx bx, byte ptr [esi + 1]
            cmp bx, word ptr [eax + 6]
            je L004a037f
    L004a036f:
            mov ebx, dword ptr [esp + 0x10]
    L004a0373:
            add eax, 8
            cmp eax, offset gUINT_0074a718
            jl L004a0353
            jmp L004a0388
    L004a037f:
            mov ebx, dword ptr [esp + 0x10]
            mov ebp, 1
    L004a0388:
            test ebp, ebp
            je L004a0398
            mov byte ptr [esi + 1], 0xfe
            mov ecx, dword ptr [gINT_00690c50]
            jmp L004a03cf
    L004a0398:
            mov eax, dword ptr [esp + 0x14]
            mov word ptr [ecx*8 + gReceived_message_cache+0xc], di
            inc ecx
            mov eax, dword ptr [eax + 8]
            cmp ecx, 0xf
            mov dword ptr [ecx*8 + gReceived_message_cache], eax
            movzx ax, byte ptr [esi + 1]
            mov word ptr [ecx*8 + gReceived_message_cache+0x6], ax
            mov dword ptr [gINT_00690c50], ecx
            jl L004a03cf
            xor ecx, ecx
            mov dword ptr [gINT_00690c50], ecx
    L004a03cf:
            mov ebp, dword ptr [esp + 0x14]
            xor eax, eax
            mov al, byte ptr [edx]
            mov esi, edx
            add edx, eax
            mov eax, dword ptr [esp + 0x1c]
            xor edi, edi
            inc eax
            mov di, word ptr [ebp + 0x14]
            mov dword ptr [esp + 0x1c], eax
            cmp eax, edi
            jl L004a033e
    L004a03f2:
            mov ecx, dword ptr [gTimers+0x1ac]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x1a8]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x1b0]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a044a
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a0469
    L004a044a:
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_max_index]
            mov ecx, edx
            shl ecx, 3
            sub ecx, edx
            mov dword ptr [ecx*4 + gTimers+0xc], eax
            mov ecx, dword ptr [gTimers_stack_size]
    L004a0469:
            dec ecx
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [gTimers_stack_size], ecx
            cmp word ptr [ebp + 0x14], 0
            jbe L004a44e7
    L004a0483:
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            jne L004a04a4
            xor eax, eax
            mov al, byte ptr [ebx + 1]
            mov esi, dword ptr [eax*4 + gRace_only_flags]
            test esi, esi
            jne L004a44c2
            mov ebp, dword ptr [esp + 0x14]
    L004a04a4:
            mov eax, dword ptr [gOnly_receive_guarantee_replies]
            test eax, eax
            je L004a04b7
            cmp byte ptr [ebx + 1], 4
            jne L004a44c2
    L004a04b7:
            cmp byte ptr [ebx + 1], 8
            jb L004a050f
            mov eax, dword ptr [gNumber_of_net_players]
            mov edi, dword ptr [ebp + 8]
            xor esi, esi
            test eax, eax
            jle L004a44c2
            mov eax, offset gNet_players+0x24
    L004a04d4:
            cmp dword ptr [eax], edi
            je L004a04ed
            mov ebp, dword ptr [gNumber_of_net_players]
            inc esi
            add eax, 0xd4
            cmp esi, ebp
            jl L004a04d4
            jmp L004a44c2
    L004a04ed:
            call PDGetTotalTime
            lea ecx, [esi + esi*2]
            mov edx, dword ptr [gTimers_max_index]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, esi
            mov dword ptr [ecx*4 + gNet_players+0x14], eax
            mov ecx, dword ptr [gTimers_stack_size]
    L004a050f:
            xor eax, eax
            mov al, byte ptr [ebx + 1]
            cmp eax, 0x33
            ja L004a44c2
            jmp dword ptr [eax*4 + 0x4a4584]
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a0562
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a0584
    L004a0562:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a0584:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gDont_allow_joiners]
            inc ecx
            test eax, eax
            mov dword ptr [gTimers_stack_size], ecx
            jne L004a062c
            xor edx, edx
            mov cl, 1
            call NetGetContentsSize
            mov esi, eax
            add esi, 0x18
            mov ecx, esi
            call NetAllocateMessage
            mov ebp, eax
            test ebp, ebp
            je L004a05e0
            mov word ptr [ebp + 0x14], 1
            mov word ptr [ebp + 0x16], si
            mov byte ptr [ebp + 0x19], 1
    L004a05e0:
            mov ecx, dword ptr [gCurrent_net_game]
            lea edi, [ebp + 0x2a]
            lea esi, [ecx + 0xe]
            mov ecx, 0x1a
            rep movsd
            movsw
            mov eax, dword ptr [gNet_mode]
            mov esi, dword ptr [gCurrent_net_game]
            test eax, eax
            jne L004a060d
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L004a062c
    L004a060d:
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [ebp + 8], edx
            call PDGetTotalTime
            mov dword ptr [ebp + 0x10], eax
            mov eax, dword ptr [esp + 0x20]
            push eax
            mov edx, ebp
            mov ecx, esi
            call PDNetSendMessageToAddress
    L004a062c:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            jmp L004a4474
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a06a3
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a06c5
    L004a06a3:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a06c5:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gCurrent_join_poll_game]
            inc edx
            test eax, eax
            mov dword ptr [gTimers_stack_size], edx
            je L004a0711
            lea esi, [ebx + 0x12]
            lea edi, [eax + 0xe]
            mov ecx, 0x1a
            mov dword ptr [gBastard_has_answered], 1
            rep movsd
            movsw
    L004a0711:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a07ae
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a07d0
    L004a07ae:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a07d0:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gNet_mode]
            inc ecx
            mov dword ptr [gTimers_stack_size], ecx
            mov ecx, dword ptr [esp + 0x14]
            cmp eax, 2
            mov edx, dword ptr [ecx + 8]
            jne L004a0b6c
            mov eax, dword ptr [gCurrent_net_game]
            test eax, eax
            je L004a0b6c
            mov ebp, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test ebp, ebp
            jle L004a0840
            mov ecx, offset gNet_players+0x24
    L004a082d:
            cmp dword ptr [ecx], edx
            je L004a0b6c
            inc eax
            add ecx, 0xd4
            cmp eax, ebp
            jl L004a082d
    L004a0840:
            lea eax, [ebp + 1]
            push 0xb8
            mov dword ptr [esp + 0x1c], eax
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            shl edx, 2
            push edx
            call BrMemAllocate
            lea ecx, [ebp + ebp*2]
            mov esi, offset gNet_players
            mov edi, eax
            add esp, 8
            lea ecx, [ecx + ecx*8]
            mov dword ptr [esp + 0x1c], eax
            shl ecx, 1
            sub ecx, ebp
            shl ecx, 2
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [ecx + 0x54]
            test edx, edx
            jne L004a08a4
            mov edx, dword ptr [gProgram_state+0x28]
            test edx, edx
            jne L004a0b05
    L004a08a4:
            cmp dword ptr [ecx + 0x34], 0xc
            jge L004a0b05
            mov ecx, dword ptr [gDont_allow_joiners]
            test ecx, ecx
            jne L004a0b05
            xor ecx, ecx
            test ebp, ebp
            jle L004a08da
            mov edx, dword ptr [ebx + 0x28]
            add eax, 0x24
    L004a08c8:
            cmp dword ptr [eax], edx
            je L004a0b6c
            inc ecx
            add eax, 0xd4
            cmp ecx, ebp
            jl L004a08c8
    L004a08da:
            mov esi, dword ptr [ebx + 0x50]
            test esi, esi
            jge L004a44f4
            call PickARandomCar
            mov dword ptr [ebx + 0x50], eax
    L004a08ed:
            mov eax, dword ptr [ebx + 0x50]
            test eax, eax
            jl L004a0902
            lea edx, [eax + eax*4]
            mov dword ptr [edx*4 + gCar_details], 1
    L004a0902:
            mov ecx, dword ptr [esp + 0x1c]
            lea eax, [ebp + ebp*2]
            mov edx, dword ptr [esp + 0x10]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ebp
            lea esi, [edx + 4]
            lea ebx, [ecx + eax*4]
            mov ecx, 0x35
            mov edi, ebx
            rep movsd
            mov dword ptr [ebx + 0x48], 2
            call PDGetTotalTime
            mov dword ptr [ebx + 0x14], eax
            xor eax, eax
            mov dword ptr [ebx + 0x54], eax
            mov dword ptr [ebx + 0x58], eax
            mov cl, byte ptr [ebx + 0x28]
            lea eax, [ebx + 0x28]
            test cl, cl
            jne L004a0959
            push ebp
            push offset gMatchString_0065a2e0
            push offset gMatchString_0058fd6c
            push eax
            call sprintf
            add esp, 0x10
    L004a0959:
            mov edx, dword ptr [esp + 0x20]
            mov ecx, ebx
            call PDNetSetPlayerSystemInfo
            mov esi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x18]
            mov edx, esi
            call NetPlayersChanged
            push esi
            call BrMemFree
            mov ecx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [gNumber_of_net_players]
            add esp, 4
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [ecx + 0x34], eax
            mov eax, dword ptr [gNumber_of_net_players]
            test eax, eax
            jle L004a0aae
            mov dword ptr [esp + 0x1c], 0x74bcc0
    L004a09a7:
            mov edx, 1
            mov cl, 3
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            mov edx, 1
            mov cl, 3
            mov dword ptr [esp + 0x18], eax
            call NetGetContentsSize
            mov edx, dword ptr [esp + 0x18]
            lea esi, [eax + edx + 0x18]
            mov ecx, esi
            call NetAllocateMessage
            mov ebp, eax
            test ebp, ebp
            je L004a0a0c
            mov cl, byte ptr [esp + 0x18]
            mov byte ptr [ebp + 0x18], bl
            and ebx, 0xff
            mov word ptr [ebp + 0x14], 0xff
            mov word ptr [ebp + 0x16], si
            mov byte ptr [ebp + 0x19], 3
            xor eax, eax
            mov byte ptr [ebp + ebx + 0x19], 5
            mov al, byte ptr [ebp + 0x18]
            mov byte ptr [ebp + eax + 0x18], cl
    L004a0a0c:
            mov edx, dword ptr [gNumber_of_net_players]
            mov eax, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x1c]
            mov dword ptr [ebp + 0x1c], edx
            mov dword ptr [ebp + 0x20], eax
            mov ecx, dword ptr [gUINT_00690c40]
            mov dword ptr [ebp + 0x24], ecx
            lea edi, [ebp + 0x28]
            mov ecx, 0x35
            xor ebx, ebx
            rep movsd
            xor edi, edi
            mov dword ptr [ebp + 0xf4], edi
            mov eax, dword ptr [gNumber_of_net_players]
            mov edx, dword ptr [gCurrent_net_game]
            cmp eax, 1
            mov dword ptr [esp + 0x18], edx
            jne L004a0a5c
            mov byte ptr [ebp + 0x19], 0xff
            mov eax, dword ptr [gNumber_of_net_players]
            jmp L004a0a8f
    L004a0a5c:
            cmp eax, edi
            jle L004a0a8f
            mov esi, offset gNet_players+0x24
    L004a0a65:
            cmp edi, dword ptr [gThis_net_player_index]
            je L004a0a84
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x18]
            push 0
            push eax
            mov edx, ebp
            call NetGuaranteedSendMessageToPlayer
            or ebx, eax
            mov eax, dword ptr [gNumber_of_net_players]
    L004a0a84:
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L004a0a65
    L004a0a8f:
            mov ecx, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x1c]
            inc ecx
            add esi, 0xd4
            cmp ecx, eax
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x1c], esi
            jl L004a09a7
    L004a0aae:
            mov ecx, dword ptr [gUINT_00690c40]
            mov eax, dword ptr [gInitialised_grid]
            inc ecx
            test eax, eax
            mov dword ptr [gUINT_00690c40], ecx
            je L004a0b6c
            call SetUpNetCarPositions
            mov eax, dword ptr [gINT_0074b780]
            test eax, eax
            je L004a0b6c
            mov ecx, dword ptr [gNumber_of_net_players]
            mov dword ptr [gSynch_race_start], 1
            cmp ecx, 1
            jle L004a0b6c
            mov eax, offset gNet_players+0x134
            dec ecx
    L004a0af5:
            mov dword ptr [eax], 1
            add eax, 0xd4
            dec ecx
            jne L004a0af5
            jmp L004a0b6c
    L004a0b05:
            xor edx, edx
            mov cl, 3
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L004a0b2e
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 3
    L004a0b2e:
            mov dword ptr [esi + 0x1c], 0
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            jne L004a0b4d
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L004a0b6c
    L004a0b4d:
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [esi + 0x10], eax
            push edx
    L004a0b63:
            mov edx, esi
            mov ecx, edi
            call PDNetSendMessageToAddress
    L004a0b6c:
            mov eax, dword ptr [gTimers+0x190]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a2e18
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            dec ecx
            mov dword ptr [esi*4 + gTimers+0xc], eax
            mov dword ptr [gTimers_stack_size], ecx
            jmp L004a44c2
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a0c12
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a0c34
    L004a0c12:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a0c34:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [esp + 0x14]
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            mov ecx, dword ptr [ecx + 8]
            call RemoveNetPlayer
            mov edx, dword ptr [gTimers+0x190]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a0d07
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a0d29
    L004a0d07:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a0d29:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gINT_0068d968]
            inc ecx
            test eax, eax
            mov dword ptr [gTimers_stack_size], ecx
            jne L004a0d7c
            xor edx, edx
            mov ecx, 0x49
            mov dword ptr [gINT_0068d968], 1
            call NetFullScreenMessage
            mov dword ptr [gProgram_state+0xa4], 2
    L004a0d7c:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a0e19
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a0e3b
    L004a0e19:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a0e3b:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [esp + 0x14]
            inc edi
            mov ecx, ebx
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_004a48d0
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a0f0d
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a0f2f
    L004a0f0d:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a0f2f:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gProgram_state+0x28]
            inc ecx
            test eax, eax
            mov dword ptr [gTimers_stack_size], ecx
            mov dword ptr [gRace_finished], 0
            je L004a0f83
            cmp dword ptr [gNet_mode], 3
            je L004a0f7b
            cmp dword ptr [ebx + 4], 8
            jl L004a0f83
    L004a0f7b:
            mov ecx, dword ptr [ebx + 4]
            call RaceCompleted
    L004a0f83:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a1020
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1042
    L004a1020:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1042:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            inc edx
            xor eax, eax
            mov dword ptr [gTimers_stack_size], edx
            mov edx, dword ptr [gNumber_of_net_players]
            test edx, edx
            jle L004a10fc
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [ecx + 8]
            mov ecx, offset gNet_players+0x24
    L004a1088:
            cmp dword ptr [ecx], esi
            je L004a1099
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a1088
            jmp L004a10fc
    L004a1099:
            lea esi, [eax + eax*2]
            xor edx, edx
            mov dx, word ptr [ebx + 2]
            lea esi, [esi + esi*8]
            shl esi, 1
            sub esi, eax
            shl esi, 2
            mov dword ptr [esi + gNet_players+0x48], edx
            call PDGetTotalTime
            mov dword ptr [esi + gNet_players+0x14], eax
            mov eax, dword ptr [esi + gNet_players+0x48]
            cmp eax, 6
            jl L004a10f1
            cmp eax, 8
            je L004a10ec
            mov eax, dword ptr [esi + gNet_players+0xc8]
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            je L004a10df
            call SendCurrentPowerups
    L004a10df:
            mov ecx, dword ptr [esi + gNet_players+0xc8]
            call EnableCar
            jmp L004a10fc
    L004a10ec:
            cmp eax, 6
            jge L004a10fc
    L004a10f1:
            mov ecx, dword ptr [esi + gNet_players+0xc8]
            call DisableCar
    L004a10fc:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a1199
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a11bb
    L004a1199:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a11bb:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gStart_race_sent]
            inc ecx
            test eax, eax
            mov dword ptr [gTimers_stack_size], ecx
            jne L004a134e
            mov cl, byte ptr [ebx + 2]
            xor eax, eax
            test cl, cl
            jle L004a130d
            mov esi, offset gCurrent_race+0xcf0
            lea edi, [ebx + 6]
    L004a1207:
            cmp eax, dword ptr [gNumber_of_net_players]
            jge L004a130d
            lea ebp, [eax + 1]
            or eax, 0xffffffff
            mov dword ptr [gCurrent_race+0x90], ebp
            mov dword ptr [esi - 0xc], eax
            mov dword ptr [esi - 4], eax
            mov al, byte ptr [edi]
            and eax, 0x7f
            xor edx, edx
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, dword ptr [ecx*4 + gNet_players+0xc8]
            cmp eax, edx
            mov dword ptr [esi], eax
            je L004a12df
            mov al, byte ptr [edi]
            and eax, 0x7f
            mov dword ptr [esi - 8], eax
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov dword ptr [ecx*4 + gNet_players+0x1c], edx
            mov ecx, eax
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ecx
            shl eax, 2
            mov dword ptr [eax + gNet_players+0x70], edx
            mov dword ptr [eax + gNet_players+0x80], edx
            cmp dword ptr [gProgram_state+0x28], edx
            je L004a128f
            mov eax, dword ptr [esi]
            cmp eax, edx
            je L004a128f
            cmp dword ptr [eax + 0xc], 8
            je L004a12af
    L004a128f:
            mov dl, byte ptr [edi]
            mov eax, dword ptr [esi]
            and edx, 0x80
            mov ecx, dword ptr [eax + 0x10]
            push edx
            lea edx, [edi + 2]
            add ecx, 0x2c
            call ExpandMatrix34
            mov ecx, dword ptr [esi]
            call InitialiseCar
    L004a12af:
            mov al, byte ptr [edi]
            add esi, 0x10
            and eax, 0x7f
            movsx edx, byte ptr [edi + 1]
            lea ecx, [eax + eax*2]
            add edi, 0x14
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, ebp
            mov dword ptr [ecx*4 + gNet_players+0x8c], edx
            movsx edx, byte ptr [ebx + 2]
            cmp eax, edx
            jl L004a1207
            jmp L004a130d
    L004a12df:
            cmp dword ptr [gINT_0068d968], edx
            jne L004a138a
            xor edx, edx
            mov ecx, 0x59
            mov dword ptr [gINT_0068d968], 1
            call NetFullScreenMessage
            mov dword ptr [gProgram_state+0xa4], 2
            jmp L004a138a
    L004a130d:
            movsx ecx, byte ptr [ebx + 4]
            mov dword ptr [gPending_race], ecx
            mov dword ptr [gCurrent_race+0x90], eax
            mov dword ptr [gStart_race_sent], 1
            mov al, byte ptr [ebx + 3]
            test al, al
            je L004a1342
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            jne L004a1342
            mov dword ptr [gWait_for_it], 0x3e8
            jmp L004a138a
    L004a1342:
            mov dword ptr [gWait_for_it], 0
            jmp L004a138a
    L004a134e:
            mov al, byte ptr [ebx + 2]
            xor esi, esi
            test al, al
            jle L004a138a
            mov edi, dword ptr [gNumber_of_net_players]
            lea edx, [ebx + 6]
    L004a1360:
            cmp esi, edi
            jge L004a138a
            mov al, byte ptr [edx]
            and eax, 0x7f
            movsx ebp, byte ptr [edx + 1]
            lea ecx, [eax + eax*2]
            add edx, 0x14
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            inc esi
            mov dword ptr [ecx*4 + gNet_players+0x8c], ebp
            movsx eax, byte ptr [ebx + 2]
            cmp esi, eax
            jl L004a1360
    L004a138a:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xf
            je L004a1427
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1449
    L004a1427:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1449:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [esp + 0x14]
            inc edx
            mov dword ptr [gTimers+0x1b0], eax
            mov dword ptr [gTimers_stack_size], edx
            mov esi, dword ptr [ecx + 8]
            xor edx, edx
            mov cl, 4
            call NetGetContentsSize
            mov edx, dword ptr [gNumber_of_net_players]
            mov ebx, eax
            xor eax, eax
            mov dword ptr [esp + 0x18], ebx
            test edx, edx
            jle L004a15b0
            mov ecx, offset gNet_players+0x24
    L004a149e:
            cmp dword ptr [ecx], esi
            je L004a14b2
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a149e
            jmp L004a15b0
    L004a14b2:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea edi, [edx*4 + gNet_players]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            cmp edi, edx
            jne L004a14e7
            mov ecx, 0x65a148
            call PDFatalError
    L004a14e7:
            mov esi, dword ptr [edi + 0xcc]
            test esi, esi
            je L004a1570
            xor eax, eax
            mov ax, word ptr [esi + 0x16]
            add eax, ebx
            cmp eax, 0x200
            jle L004a156c
            mov eax, dword ptr [gNet_mode]
            mov ebp, dword ptr [edi + 0x24]
            mov ebx, dword ptr [gCurrent_net_game]
            test eax, eax
            je L004a1560
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a1560
            mov ecx, offset gNet_players+0x24
    L004a1534:
            cmp dword ptr [ecx], ebp
            je L004a1545
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a1534
            jmp L004a1560
    L004a1545:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, ebx
            shl edx, 1
            sub edx, eax
            lea eax, [edx*4 + gNet_players]
            mov edx, esi
            push eax
            call PDNetSendMessageToAddress
    L004a1560:
            mov ebx, dword ptr [esp + 0x18]
            xor esi, esi
            mov dword ptr [edi + 0xcc], esi
    L004a156c:
            test esi, esi
            jne L004a158e
    L004a1570:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [edi + 0xcc], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L004a158e:
            mov cx, word ptr [esi + 0x16]
            mov eax, esi
            mov edx, ecx
            add ecx, ebx
            and edx, 0xffff
            mov word ptr [esi + 0x16], cx
            add eax, edx
            inc word ptr [esi + 0x14]
            mov byte ptr [eax + 1], 4
            mov byte ptr [eax], bl
            jmp L004a15b2
    L004a15b0:
            xor eax, eax
    L004a15b2:
            test eax, eax
            je L004a15c4
            mov edx, dword ptr [esp + 0x10]
            mov cx, word ptr [edx + 2]
            mov word ptr [eax + 2], cx
            jmp L004a1630
    L004a15c4:
            xor edx, edx
            mov cl, 4
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L004a15ed
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 4
    L004a15ed:
            mov edx, dword ptr [esp + 0x10]
            mov ax, word ptr [edx + 2]
            mov word ptr [esi + 0x1a], ax
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            jne L004a1611
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L004a1630
    L004a1611:
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov edx, dword ptr [esp + 0x20]
            mov ecx, edi
            push edx
            mov edx, esi
            mov dword ptr [esi + 0x10], eax
            call PDNetSendMessageToAddress
    L004a1630:
            mov eax, dword ptr [gTimers+0x1ac]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x1a8]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x1b0]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a2e18
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            dec ecx
            mov dword ptr [esi*4 + gTimers+0xc], eax
            mov dword ptr [gTimers_stack_size], ecx
            jmp L004a44c2
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xf
            je L004a16d6
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a16f8
    L004a16d6:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a16f8:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x1b0], eax
            inc ecx
            mov dword ptr [gTimers_stack_size], ecx
            mov ecx, dword ptr [gNext_guarantee]
            test ecx, ecx
            jle L004a1747
            mov eax, offset gGuarantee_list+0x10
    L004a1731:
            mov dx, word ptr [eax + 0x1c]
            cmp dx, word ptr [ebx + 2]
            jne L004a1741
            mov dword ptr [eax], 1
    L004a1741:
            add eax, 0x34
            dec ecx
            jne L004a1731
    L004a1747:
            mov eax, dword ptr [gTimers+0x1ac]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x1a8]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x1b0]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a17e2
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1804
    L004a17e2:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1804:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gProgram_state+0x28]
            inc ecx
            test eax, eax
            mov dword ptr [gTimers_stack_size], ecx
            je L004a184e
            lea ecx, [ebx + 2]
            xor edx, edx
            push ecx
            push -4
            push 0xbb8
            mov ecx, 4
            call NewTextHeadupSlot
    L004a184e:
            mov edx, dword ptr [gTimers+0x190]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a18eb
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a190d
    L004a18eb:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a190d:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov cl, 0xf
            inc edx
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edx
            xor edx, edx
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            xor edx, edx
            mov cl, 0xf
            mov dword ptr [esp + 0x18], eax
            call NetGetContentsSize
            mov ecx, dword ptr [esp + 0x18]
            lea esi, [eax + ecx + 0x18]
            mov ecx, esi
            call NetAllocateMessage
            test eax, eax
            je L004a1994
            mov cl, byte ptr [esp + 0x18]
            mov byte ptr [eax + 0x18], bl
            and ebx, 0xff
            mov word ptr [eax + 0x14], 0xff
            mov word ptr [eax + 0x16], si
            mov byte ptr [eax + 0x19], 0xf
            xor edx, edx
            mov byte ptr [ebx + eax + 0x19], 5
            mov dl, byte ptr [eax + 0x18]
            mov byte ptr [eax + edx + 0x18], cl
    L004a1994:
            mov edx, dword ptr [gProgram_state+0x28]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [eax + 0x1c], edx
            mov ecx, dword ptr [gProgram_state+0x78]
            mov dword ptr [eax + 0x20], ecx
            mov edx, dword ptr [gPending_race]
            mov dword ptr [eax + 0x24], edx
            mov ecx, dword ptr [esi + 8]
            push 0
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            call NetGuaranteedSendMessageToPlayer
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004a1a15
            call SignalToStartRace
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a1a0c
            mov esi, dword ptr [esi + 8]
            mov ecx, offset gNet_players+0x24
    L004a19e8:
            cmp dword ptr [ecx], esi
            je L004a19f9
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a19e8
            jmp L004a1a0c
    L004a19f9:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            lea eax, [edx*4 + gNet_players]
            jmp L004a1a0e
    L004a1a0c:
            xor eax, eax
    L004a1a0e:
            mov dword ptr [eax + 0x58], 1
    L004a1a15:
            mov eax, dword ptr [gTimers+0x190]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a2e18
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            dec ecx
            mov dword ptr [esi*4 + gTimers+0xc], eax
            mov dword ptr [gTimers_stack_size], ecx
            jmp L004a44c2
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a1abb
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1add
    L004a1abb:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1add:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gProgram_state+0x78]
            inc ecx
            mov dword ptr [gTimers_stack_size], ecx
            mov ecx, dword ptr [ebx + 8]
            cmp ecx, eax
            je L004a1b36
            mov ecx, dword ptr [gCurrent_net_game]
            call NetLeaveGame
            xor edx, edx
            mov ecx, 0x80
            call NetFullScreenMessage
            mov dword ptr [gProgram_state+0xa4], 2
            jmp L004a1b6a
    L004a1b36:
            mov eax, dword ptr [ebx + 4]
            test eax, eax
            je L004a1b6a
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x54]
            test eax, eax
            jne L004a1b62
            xor edx, edx
            mov ecx, 0x59
            call NetFullScreenMessage
            mov dword ptr [gProgram_state+0xa4], 2
            jmp L004a1b6a
    L004a1b62:
            mov eax, dword ptr [ebx + 0xc]
            mov dword ptr [gPending_race], eax
    L004a1b6a:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xc
            je L004a1c07
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1c29
    L004a1c07:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1c29:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x15c], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedCarData
            mov ecx, dword ptr [gTimers+0x158]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x154]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x15c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xc
            je L004a1cf7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1d19
    L004a1cf7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1d19:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x15c], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedNonCar
            mov ecx, dword ptr [gTimers+0x158]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x154]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x15c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a1de7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1e09
    L004a1de7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1e09:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov esi, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x130]
            inc esi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], esi
            mov eax, dword ptr [ecx + 0x10]
            mov ecx, dword ptr [ebx + 4]
            mov esi, eax
            lea edi, [edx + 0xa]
            sub esi, ecx
            cmp edi, esi
            jae L004a1e5f
            add edx, ecx
            sub edx, eax
            mov eax, dword ptr [gRace_start]
            add eax, edx
            mov dword ptr [gRace_start], eax
    L004a1e5f:
            mov edx, dword ptr [gTimers+0x190]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a1efc
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a1f1e
    L004a1efc:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a1f1e:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            inc edx
            xor eax, eax
            mov dword ptr [gTimers_stack_size], edx
            mov edx, dword ptr [gNumber_of_net_players]
            test edx, edx
            jle L004a1f82
            mov esi, dword ptr [ebx + 4]
            mov ecx, offset gNet_players+0x24
    L004a1f5c:
            cmp dword ptr [ecx], esi
            je L004a1f6d
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a1f5c
            jmp L004a1f82
    L004a1f6d:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov dword ptr [ecx*4 + gNet_players+0x60], 0
    L004a1f82:
            mov edx, dword ptr [gTimers+0x190]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a201f
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2041
    L004a201f:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2041:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers+0x190]
            mov edi, dword ptr [gTimers_stack_size]
            and ecx, 0xff
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2108
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a212a
    L004a2108:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a212a:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers+0x190]
            mov edi, dword ptr [gTimers_stack_size]
            and ecx, 0xff
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a21f1
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2213
    L004a21f1:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2213:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedPowerup
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a22e1
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2303
    L004a22e1:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2303:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedRecover
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a23d1
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a23f3
    L004a23d1:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a23f3:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            inc ecx
            mov dword ptr [gTimers_stack_size], ecx
            mov ecx, dword ptr [ebx + 4]
            call FUN_0049b7e0
            mov edx, dword ptr [gNumber_of_net_players]
            test edx, edx
            jle L004a2447
            mov ecx, offset gNet_players+0x64
            lea eax, [ebx + 8]
    L004a2437:
            mov esi, dword ptr [eax]
            add eax, 4
            mov dword ptr [ecx], esi
            add ecx, 0xd4
            dec edx
            jne L004a2437
    L004a2447:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a24e4
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2506
    L004a24e4:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2506:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            inc edx
            xor eax, eax
            mov dword ptr [gTimers_stack_size], edx
            mov edx, dword ptr [gNumber_of_net_players]
            test edx, edx
            jle L004a2568
            mov esi, dword ptr [ebx + 4]
            mov ecx, offset gNet_players+0x24
    L004a2544:
            cmp dword ptr [ecx], esi
            je L004a2555
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a2544
            jmp L004a2568
    L004a2555:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edi, [ecx*4 + gNet_players]
            jmp L004a256a
    L004a2568:
            xor edi, edi
    L004a256a:
            test edi, edi
            je L004a27a8
            mov ecx, dword ptr [edi + 0xc8]
            mov ebp, 1
            mov dword ptr [ecx + 0x1d4], ebp
            mov eax, dword ptr [gNet_mode]
            cmp eax, 2
            je L004a2592
            call ExplodeMeCarUpMeOldMatey
    L004a2592:
            mov edx, dword ptr [ebx + 4]
            mov eax, dword ptr [gLocal_net_ID]
            cmp edx, eax
            jne L004a25eb
            mov eax, dword ptr [gCurrent_net_game]
            mov ecx, dword ptr [eax + 0x74]
            test ecx, ecx
            je L004a25db
            call PDGetTotalTime
            mov edx, dword ptr [gUINT_00690c70]
            mov dword ptr [gUINT_00690c6c], eax
            sub eax, edx
            cmp eax, 0x3e8
            jg L004a25cf
            mov ecx, 0x19
            call DoFancyHeadup
            jmp L004a25eb
    L004a25cf:
            mov ecx, 0x18
            call DoFancyHeadup
            jmp L004a25eb
    L004a25db:
            mov ecx, 0x1c
            call DoFancyHeadup
            mov dword ptr [gRace_finished], ebp
    L004a25eb:
            mov esi, dword ptr [ebx + 8]
            cmp esi, -1
            jne L004a260b
            mov eax, dword ptr [edi + 0x1c]
            test eax, eax
            jne L004a27ad
            call GetTotalTime
            mov dword ptr [edi + 0x1c], eax
            jmp L004a27ad
    L004a260b:
            mov eax, dword ptr [edi + 0x70]
            test eax, eax
            jne L004a27ad
            cmp esi, -2
            je L004a2650
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a2650
            mov ecx, offset gNet_players+0x24
    L004a262c:
            cmp dword ptr [ecx], esi
            je L004a263d
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a262c
            jmp L004a2650
    L004a263d:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea esi, [ecx*4 + gNet_players]
            jmp L004a2652
    L004a2650:
            xor esi, esi
    L004a2652:
            test esi, esi
            je L004a2698
            cmp dword ptr [gNet_mode], 2
            jne L004a2698
            mov ecx, dword ptr [gCurrent_net_game]
            cmp dword ptr [ecx + 0x74], ebp
            jne L004a2698
            mov eax, dword ptr [esi + 0x64]
            inc eax
            mov dword ptr [esi + 0x64], eax
            mov edx, dword ptr [ecx + 0x60]
            cmp eax, edx
            jl L004a2698
            mov ecx, esi
            mov eax, 0x4d4873ed
            sub ecx, offset gNet_players
            imul ecx
            sar edx, 6
            mov eax, edx
            mov ecx, edx
            shr eax, 0x1f
            add ecx, eax
            call DeclareWinner
    L004a2698:
            call GetTotalTime
            mov dword ptr [edi + 0x1c], eax
            mov eax, dword ptr [gPTR_00690c78]
            cmp edi, eax
            mov dword ptr [edi + 0x70], ebp
            jne L004a26fc
            cmp esi, dword ptr [gPTR_00690c7c]
            jne L004a26fc
            test esi, esi
            je L004a2705
            call PDGetTotalTime
            sub eax, dword ptr [gUINT_00690c74]
            cmp eax, 0x3e8
            jge L004a26fc
            mov ecx, 0x7f
            call GetMiscString
            lea ecx, [esi + 0x28]
            push eax
            push ecx
            mov ecx, 0x7e
            call GetMiscString
            lea edx, [edi + 0x28]
            push eax
            push edx
            lea eax, [esp + 0x3c]
            push offset gMatchString_0065a2d4
            push eax
            call sprintf
            add esp, 0x18
            jmp L004a2731
    L004a26fc:
            test esi, esi
            je L004a2705
            lea eax, [esi + 0x28]
            jmp L004a270f
    L004a2705:
            mov ecx, 0xd8
            call GetMiscString
    L004a270f:
            push eax
            mov ecx, 0xab
            call GetMiscString
            lea ecx, [edi + 0x28]
            lea edx, [esp + 0x30]
            push eax
            push ecx
            push offset gMatchString_0065a2c8
            push edx
            call sprintf
            add esp, 0x14
    L004a2731:
            lea eax, [esp + 0x2c]
            push 0
            push eax
            push -4
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot2
            call PDGetTotalTime
            mov dword ptr [gUINT_00690c74], eax
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [gPTR_00690c78], esi
            mov dword ptr [gPTR_00690c7c], edi
            mov ecx, dword ptr [ebx + 8]
            cmp ecx, eax
            jne L004a27ad
            mov ecx, 0x20
            call PratcamEvent
            call PDGetTotalTime
            mov edx, dword ptr [gUINT_00690c6c]
            mov dword ptr [gUINT_00690c70], eax
            sub eax, edx
            cmp eax, 0x3e8
            jg L004a279c
            mov ecx, 0x19
            call DoFancyHeadup
            jmp L004a27ad
    L004a279c:
            mov ecx, 0x14
            call DoFancyHeadup
            jmp L004a27ad
    L004a27a8:
            mov ebp, 1
    L004a27ad:
            mov edx, dword ptr [gTimers+0x190]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, ebp
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2849
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a286b
    L004a2849:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a286b:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ebp, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [esp + 0x130]
            mov edx, dword ptr [esp + 0x14]
            inc ebp
            push ecx
            mov ecx, ebx
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], ebp
            call FUN_0049bad0
            mov edx, dword ptr [gTimers+0x190]
            and edx, 0xff
            lea esi, [edx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xc
            je L004a2945
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2967
    L004a2945:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2967:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x15c], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedNonCarPosition
            mov ecx, dword ptr [gTimers+0x158]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x154]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x15c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2a35
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2a57
    L004a2a35:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2a57:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedCopInfo
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2b25
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2b47
    L004a2b25:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2b47:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            xor edx, edx
            inc ecx
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], ecx
            mov cl, 7
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            xor edx, edx
            mov cl, 7
            mov dword ptr [esp + 0x18], eax
            call NetGetContentsSize
            mov ecx, dword ptr [esp + 0x18]
            lea edi, [eax + ecx + 0x18]
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L004a2bd0
            mov al, byte ptr [esp + 0x18]
            mov byte ptr [esi + 0x18], bl
            and ebx, 0xff
            mov word ptr [esi + 0x14], 0xff
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 7
            xor edx, edx
            mov byte ptr [ebx + esi + 0x19], 5
            mov dl, byte ptr [esi + 0x18]
            mov byte ptr [esi + edx + 0x18], al
    L004a2bd0:
            mov ecx, dword ptr [gNumber_of_net_players]
            xor edx, edx
            mov dword ptr [esi + 0x1c], ecx
            mov eax, dword ptr [gNumber_of_net_players]
            test eax, eax
            jle L004a2c22
            mov ecx, offset gNet_players+0x28
            lea eax, [esi + 0x24]
    L004a2bec:
            mov edi, dword ptr [ecx + 0x24]
            mov ebx, eax
            mov dword ptr [eax - 4], edi
            mov edi, ecx
            inc edx
            add ecx, 0xd4
            mov ebp, dword ptr [edi]
            add eax, 0x14
            mov dword ptr [ebx], ebp
            mov ebp, dword ptr [edi + 4]
            mov dword ptr [ebx + 4], ebp
            mov ebp, dword ptr [edi + 8]
            mov dword ptr [ebx + 8], ebp
            mov edi, dword ptr [edi + 0xc]
            mov dword ptr [ebx + 0xc], edi
            mov byte ptr [eax - 5], 0
            cmp edx, dword ptr [gNumber_of_net_players]
            jl L004a2bec
    L004a2c22:
            mov eax, dword ptr [gNet_mode]
            mov ebx, dword ptr [gCurrent_net_game]
            test eax, eax
            jne L004a2c3a
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L004a2c66
    L004a2c3a:
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], edx
            call PDGetTotalTime
            mov edi, dword ptr [esp + 0x20]
            mov ecx, esi
            push 0
            push 0
            mov edx, edi
            mov dword ptr [esi + 0x10], eax
            call AddToGuaranteeList
            mov edx, esi
            mov ecx, ebx
            push edi
            call PDNetSendMessageToAddress
    L004a2c66:
            mov eax, dword ptr [gTimers+0x190]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            mov dword ptr [esi], ecx
            cmp eax, 1
            jmp L004a2de0
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2cd5
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2cf7
    L004a2cd5:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2cf7:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            inc ecx
            mov dword ptr [gTimers_stack_size], ecx
            mov ecx, dword ptr [gChosen_net_game_options]
            call SetNetAvailability
            mov eax, dword ptr [gNumber_of_racers]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            jle L004a2da8
            mov ebp, offset gCar_details+0x4
    L004a2d42:
            mov eax, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov ecx, dword ptr [eax + 4]
            test ecx, ecx
            jle L004a2d92
            lea edx, [eax + 0xc]
    L004a2d52:
            mov ecx, dword ptr [esp + 0x1c]
            mov esi, dword ptr [edx - 4]
            cmp esi, ecx
            jne L004a2d87
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            mov dword ptr [ebp - 4], 1
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            and ecx, 3
            rep movsb
    L004a2d87:
            mov ecx, dword ptr [eax + 4]
            inc ebx
            add edx, 0x14
            cmp ebx, ecx
            jl L004a2d52
    L004a2d92:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [gNumber_of_racers]
            inc eax
            add ebp, 0x14
            cmp eax, ecx
            mov dword ptr [esp + 0x1c], eax
            jl L004a2d42
    L004a2da8:
            mov ecx, dword ptr [gTimers+0x190]
            mov edi, 1
            and ecx, 0xff
            mov dword ptr [gReceived_car_details], edi
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            mov dword ptr [esi], ecx
            cmp eax, edi
    L004a2de0:
            jle L004a2e18
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            dec ecx
            mov dword ptr [esi*4 + gTimers+0xc], eax
            mov dword ptr [gTimers_stack_size], ecx
            jmp L004a44c2
    L004a2e18:
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_max_index]
            mov ebx, dword ptr [esp + 0x10]
            mov ecx, edx
            shl ecx, 3
            sub ecx, edx
            mov dword ptr [ecx*4 + gTimers+0xc], eax
            mov ecx, dword ptr [gTimers_stack_size]
            dec ecx
            mov dword ptr [gTimers_stack_size], ecx
            jmp L004a44c2
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2e85
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2ea7
    L004a2e85:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2ea7:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [gNumber_of_net_players]
            inc ecx
            mov edi, 1
            test edx, edx
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], ecx
            mov dword ptr [gReceived_game_scores], edi
            jle L004a2f0b
            mov ecx, offset gNet_players+0x88
            lea eax, [ebx + 8]
    L004a2eee:
            mov esi, dword ptr [eax - 4]
            add eax, 0xc
            mov dword ptr [ecx - 0xc], esi
            mov esi, dword ptr [eax - 0xc]
            mov dword ptr [ecx], esi
            mov esi, dword ptr [eax - 8]
            mov dword ptr [ecx + 8], esi
            add ecx, 0xd4
            dec edx
            jne L004a2eee
    L004a2f0b:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, edi
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a2fa7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a2fc9
    L004a2fa7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a2fc9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedOilSpill
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3097
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a30b9
    L004a3097:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a30b9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedCrush
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xb
            je L004a3187
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a31a9
    L004a3187:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a31a9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x140], eax
            mov dword ptr [gTimers_stack_size], edi
            call QueueNetSmash
            mov ecx, dword ptr [gTimers+0x13c]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x138]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x140]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xb
            je L004a3277
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3299
    L004a3277:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3299:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x140], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_004f6320
            mov ecx, dword ptr [gTimers+0x13c]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x138]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x140]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a3367
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3389
    L004a3367:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3389:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedRepulseOpponents
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3457
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3479
    L004a3457:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3479:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedCrushDetach
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3547
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3569
    L004a3547:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3569:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_0043c940
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3637
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3659
    L004a3637:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3659:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedFullDetachBit
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3727
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3749
    L004a3727:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3749:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_0043cd60
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3817
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3839
    L004a3817:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3839:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedDetachedNonCarData
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3907
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3929
    L004a3907:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3929:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_0043d5f0
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a39f7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3a19
    L004a39f7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3a19:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_0043d810
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3ae7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3b09
    L004a3ae7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3b09:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedCrushSync
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3bd7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3bf9
    L004a3bd7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3bf9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceivedCrushReattachBit
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xa
            je L004a3cc7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3ce9
    L004a3cc7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3ce9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x124], eax
            mov dword ptr [gTimers_stack_size], edi
            call ToggleFlapsFromNetwork
            mov ecx, dword ptr [gTimers+0x120]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x11c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x124]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xc
            je L004a3db7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3dd9
    L004a3db7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3dd9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x15c], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_004984c0
            mov ecx, dword ptr [gTimers+0x158]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x154]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x15c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a3ea7
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a3ec9
    L004a3ea7:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a3ec9:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            inc ecx
            xor esi, esi
            mov dword ptr [gTimers_stack_size], ecx
            call PDGetTotalTime
            mov edx, dword ptr [gNumber_of_net_players]
            mov ebp, eax
            test edx, edx
            jle L004a3f19
            mov eax, offset gNet_players+0x24
            mov ecx, edx
    L004a3f0d:
            mov edi, dword ptr [eax]
            add eax, 0xd4
            add esi, edi
            dec ecx
            jne L004a3f0d
    L004a3f19:
            cmp esi, dword ptr [ebx + 4]
            jne L004a3f98
            xor ecx, ecx
            mov cl, byte ptr [ebx + 8]
            cmp edx, ecx
            jne L004a3f98
            xor edi, edi
            test edx, edx
            jle L004a3fa8
            mov esi, offset gNet_players+0x48
    L004a3f32:
            cmp edi, dword ptr [gThis_net_player_index]
            je L004a3f8b
            xor eax, eax
            mov al, byte ptr [edi + ebx + 9]
            cmp eax, 5
            mov dword ptr [esi], eax
            je L004a3f8b
            mov dword ptr [esi - 0x34], ebp
            mov eax, dword ptr [esi]
            cmp eax, 6
            jl L004a3f7a
            cmp eax, 8
            je L004a3f75
            mov edx, dword ptr [esi + 0x80]
            mov eax, dword ptr [edx + 4]
            test eax, eax
            je L004a3f68
            call SendCurrentPowerups
    L004a3f68:
            mov ecx, dword ptr [esi + 0x80]
            call EnableCar
            jmp L004a3f85
    L004a3f75:
            cmp eax, 6
            jge L004a3f8b
    L004a3f7a:
            mov ecx, dword ptr [esi + 0x80]
            call DisableCar
    L004a3f85:
            mov edx, dword ptr [gNumber_of_net_players]
    L004a3f8b:
            inc edi
            add esi, 0xd4
            cmp edi, edx
            jl L004a3f32
            jmp L004a3fa8
    L004a3f98:
            xor eax, eax
            mov al, byte ptr [ebx + 9]
            mov dword ptr [gNet_players+0x14], ebp
            mov dword ptr [gNet_players+0x48], eax
    L004a3fa8:
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            je L004a4045
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a4067
    L004a4045:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a4067:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [esp + 0x14]
            inc edi
            mov ecx, ebx
            mov dword ptr [gTimers+0x194], eax
            mov dword ptr [gTimers_stack_size], edi
            call FUN_00497860
            mov ecx, dword ptr [gTimers+0x190]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xc
            je L004a4139
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a415b
    L004a4139:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a415b:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x15c], eax
            mov eax, dword ptr [gProgram_state+0x1bbc]
            inc ecx
            mov dword ptr [gTimers_stack_size], ecx
            mov ecx, dword ptr [ebx + 4]
            cmp ecx, eax
            jae L004a41f3
            mov eax, dword ptr [gProgram_state+0x1bc0]
            xor edx, edx
            mov dx, word ptr [ebx + 2]
            mov esi, dword ptr [eax + edx*4]
            test esi, esi
            je L004a41f3
            mov eax, dword ptr [esi + 0x5c]
            test eax, eax
            je L004a41c3
            cmp dword ptr [eax + 0xc], 4
            jne L004a41bd
            xor edx, edx
            mov dx, word ptr [eax + 0x80]
            cmp edx, ecx
            je L004a41bf
    L004a41bd:
            xor eax, eax
    L004a41bf:
            test eax, eax
            jne L004a41e1
    L004a41c3:
            mov ecx, dword ptr [esi + 0x14]
            mov cl, byte ptr [ecx + 1]
            cmp cl, 0x30
            jl L004a41dd
            cmp cl, 0x39
            jg L004a41dd
            mov ecx, esi
            call DoPullActorFromWorld
            mov eax, dword ptr [esi + 0x5c]
    L004a41dd:
            test eax, eax
            je L004a41f3
    L004a41e1:
            mov edx, dword ptr [eax + 0x100]
            and dl, 1
            or edx, 1
            mov dword ptr [eax + 0x100], edx
    L004a41f3:
            mov eax, dword ptr [gTimers+0x158]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x154]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x15c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            test ecx, ecx
            mov dword ptr [ecx*4 + gTimers_stack], 0xc
            je L004a428e
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a42b0
    L004a428e:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a42b0:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0x15c], eax
            mov dword ptr [gTimers_stack_size], edi
            call ReceiveMineUpdate
            mov ecx, dword ptr [gTimers+0x158]
            and ecx, 0xff
            lea esi, [ecx*4 + gTimers+0x154]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x15c]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
            xor ebp, ebp
            mov dword ptr [ecx*4 + gTimers_stack], 0xe
            cmp ecx, ebp
            je L004a4380
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            xor edx, edx
            lea esi, [ecx*8]
            lea eax, [ecx*8]
            sub esi, ecx
            sub eax, ecx
            shl esi, 2
            mov dl, byte ptr [esi + gTimers+0x8]
            add edx, eax
            lea edi, [edx*4 + gTimers+0x4]
            jmp L004a43a2
    L004a4380:
            mov esi, edx
            mov eax, edx
            shl esi, 3
            sub esi, edx
            xor ecx, ecx
            shl esi, 2
            shl eax, 3
            mov cl, byte ptr [esi + gTimers+0x8]
            sub eax, edx
            add ecx, eax
            lea edi, [ecx*4 + gTimers+0x4]
    L004a43a2:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x194], eax
            mov eax, dword ptr [gProgram_state+0x28]
            inc ecx
            cmp eax, ebp
            mov dword ptr [gTimers_stack_size], ecx
            je L004a4446
            xor ecx, ecx
            mov edx, dword ptr [ebx + 8]
            mov cl, byte ptr [ebx + 0xc]
            push edx
            mov edi, ecx
            lea edx, [ebx + 0xe]
            lea esi, [edi + edi*2]
            lea esi, [esi + esi*8]
            shl esi, 1
            sub esi, edi
            shl esi, 2
            mov eax, dword ptr [esi + gNet_players+0xc8]
            mov ecx, dword ptr [eax + 0x10]
            add ecx, 0x2c
            call ExpandMatrix34
            mov ecx, dword ptr [esi + gNet_players+0xc8]
            call ReinitialiseCar
            cmp edi, dword ptr [gThis_net_player_index]
            jne L004a443a
            cmp dword ptr [gInterface_within_race_mode], ebp
            jne L004a4421
            call FadePaletteDown
    L004a4421:
            call CancelPendingCunningStunt
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [ecx + 0x58]
            mov dword ptr [gProgram_state], edx
            call InitialiseExternalCamera
    L004a443a:
            mov dword ptr [esi + gNet_players+0x1c], ebp
            mov dword ptr [esi + gNet_players+0x70], ebp
    L004a4446:
            mov eax, dword ptr [gTimers+0x190]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x18c]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x194]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a449c
    L004a4474:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov edx, dword ptr [ecx*4 + gMatchData_006b75dc]
            mov esi, edx
            shl esi, 3
            sub esi, edx
            mov edx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004a44bb
    L004a449c:
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_max_index]
            mov ecx, edx
            shl ecx, 3
            sub ecx, edx
            mov dword ptr [ecx*4 + gTimers+0xc], eax
            mov ecx, dword ptr [gTimers_stack_size]
    L004a44bb:
            dec ecx
            mov dword ptr [gTimers_stack_size], ecx
    L004a44c2:
            mov ebp, dword ptr [esp + 0x14]
            xor eax, eax
            mov al, byte ptr [ebx]
            xor esi, esi
            mov si, word ptr [ebp + 0x14]
            add ebx, eax
            mov eax, dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x10], ebx
            inc eax
            cmp eax, esi
            mov dword ptr [esp + 0x28], eax
            jl L004a0483
    L004a44e7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x11c
            ret 4
    L004a44f4:
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a08ed
            mov ecx, offset gNet_players+0x4c
    L004a4509:
            cmp dword ptr [ecx], esi
            je L004a451d
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a4509
            jmp L004a08ed
    L004a451d:
            xor edx, edx
            mov cl, 3
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L004a4546
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 3
    L004a4546:
            mov dword ptr [esi + 0x1c], 0xffffffff
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            jne L004a4569
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L004a0b6c
    L004a4569:
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esi + 0x10], eax
            push ecx
            jmp L004a0b63
            nop
            _emit 0x24
            _emit 0x05
            _emit 0x4a
            _emit 0x00
            _emit 0x65
            _emit 0x06
            _emit 0x4a
            _emit 0x00
            _emit 0x70
            _emit 0x07
            _emit 0x4a
            _emit 0x00
            _emit 0xdb
            _emit 0x0d
            _emit 0x4a
            _emit 0x00
            _emit 0x98
            _emit 0x16
            _emit 0x4a
            _emit 0x00
            _emit 0xe9
            _emit 0x13
            _emit 0x4a
            _emit 0x00
            _emit 0xe7
            _emit 0x2a
            _emit 0x4a
            _emit 0x00
            _emit 0x97
            _emit 0x2c
            _emit 0x4a
            _emit 0x00
            _emit 0xd4
            _emit 0x0b
            _emit 0x4a
            _emit 0x00
            _emit 0xc9
            _emit 0x0c
            _emit 0x4a
            _emit 0x00
            _emit 0xcf
            _emit 0x0e
            _emit 0x4a
            _emit 0x00
            _emit 0xe2
            _emit 0x0f
            _emit 0x4a
            _emit 0x00
            _emit 0x5b
            _emit 0x11
            _emit 0x4a
            _emit 0x00
            _emit 0xa4
            _emit 0x17
            _emit 0x4a
            _emit 0x00
            _emit 0xad
            _emit 0x18
            _emit 0x4a
            _emit 0x00
            _emit 0x7d
            _emit 0x1a
            _emit 0x4a
            _emit 0x00
            _emit 0xc9
            _emit 0x1b
            _emit 0x4a
            _emit 0x00
            _emit 0xb9
            _emit 0x1c
            _emit 0x4a
            _emit 0x00
            _emit 0xa9
            _emit 0x1d
            _emit 0x4a
            _emit 0x00
            _emit 0xbe
            _emit 0x1e
            _emit 0x4a
            _emit 0x00
            _emit 0xe1
            _emit 0x1f
            _emit 0x4a
            _emit 0x00
            _emit 0xca
            _emit 0x20
            _emit 0x4a
            _emit 0x00
            _emit 0xb3
            _emit 0x21
            _emit 0x4a
            _emit 0x00
            _emit 0xa3
            _emit 0x22
            _emit 0x4a
            _emit 0x00
            _emit 0x93
            _emit 0x23
            _emit 0x4a
            _emit 0x00
            _emit 0xa6
            _emit 0x24
            _emit 0x4a
            _emit 0x00
            _emit 0xc2
            _emit 0x44
            _emit 0x4a
            _emit 0x00
            _emit 0x0b
            _emit 0x28
            _emit 0x4a
            _emit 0x00
            _emit 0x07
            _emit 0x29
            _emit 0x4a
            _emit 0x00
            _emit 0xf7
            _emit 0x29
            _emit 0x4a
            _emit 0x00
            _emit 0x47
            _emit 0x2e
            _emit 0x4a
            _emit 0x00
            _emit 0x69
            _emit 0x2f
            _emit 0x4a
            _emit 0x00
            _emit 0x59
            _emit 0x30
            _emit 0x4a
            _emit 0x00
            _emit 0x49
            _emit 0x31
            _emit 0x4a
            _emit 0x00
            _emit 0x39
            _emit 0x32
            _emit 0x4a
            _emit 0x00
            _emit 0x29
            _emit 0x33
            _emit 0x4a
            _emit 0x00
            _emit 0x09
            _emit 0x35
            _emit 0x4a
            _emit 0x00
            _emit 0xf9
            _emit 0x35
            _emit 0x4a
            _emit 0x00
            _emit 0xe9
            _emit 0x36
            _emit 0x4a
            _emit 0x00
            _emit 0xd9
            _emit 0x37
            _emit 0x4a
            _emit 0x00
            _emit 0xc9
            _emit 0x38
            _emit 0x4a
            _emit 0x00
            _emit 0xb9
            _emit 0x39
            _emit 0x4a
            _emit 0x00
            _emit 0xa9
            _emit 0x3a
            _emit 0x4a
            _emit 0x00
            _emit 0x99
            _emit 0x3b
            _emit 0x4a
            _emit 0x00
            _emit 0x89
            _emit 0x3c
            _emit 0x4a
            _emit 0x00
            _emit 0x79
            _emit 0x3d
            _emit 0x4a
            _emit 0x00
            _emit 0x69
            _emit 0x3e
            _emit 0x4a
            _emit 0x00
            _emit 0x07
            _emit 0x40
            _emit 0x4a
            _emit 0x00
            _emit 0xfb
            _emit 0x40
            _emit 0x4a
            _emit 0x00
            _emit 0x50
            _emit 0x42
            _emit 0x4a
            _emit 0x00
            _emit 0x40
            _emit 0x43
            _emit 0x4a
            _emit 0x00
            _emit 0x19
            _emit 0x34
            _emit 0x4a
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
