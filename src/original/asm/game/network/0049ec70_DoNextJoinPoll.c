/* Original assembly of DoNextJoinPoll. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049ec70
void C2_NAKED C2_HOOK_FASTCALL DoNextJoinPoll(void) {
    __asm {
            mov eax, dword ptr [gTime_for_next_one]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            je L0049ed97
            push 0xb5
            push 0x78
            call BrMemAllocate
            add esp, 8
            cmp eax, ebx
            mov dword ptr [gCurrent_join_poll_game], eax
            je L0049ee12
            mov edx, dword ptr [gJoin_poll_index]
            mov ecx, eax
            call PDNetGetNextJoinGame
            test eax, eax
            je L0049ed70
            mov ecx, dword ptr [gCurrent_join_poll_game]
            mov edx, offset gAsmString_0065a2b4
            call PDNetJoinGame
            test eax, eax
            jne L0049ed4d
            xor edx, edx
            xor cl, cl
            mov dword ptr [gTime_for_next_one], ebx
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            cmp esi, ebx
            je L0049ecfa
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], bl
    L0049ecfa:
            mov eax, dword ptr [gCurrent_join_poll_game]
            mov edi, eax
            mov ebp, eax
            cmp dword ptr [gNet_mode], ebx
            jne L0049ed13
            cmp dword ptr [gJoin_list_mode], ebx
            je L0049ed2d
    L0049ed13:
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov edx, esi
            mov ecx, ebp
            push edi
            mov dword ptr [esi + 0x10], eax
            call PDNetSendMessageToAddress
    L0049ed2d:
            mov dword ptr [gBastard_has_answered], ebx
            call PDGetTotalTime
            mov dword ptr [gAsk_time], eax
            mov eax, dword ptr [gJoin_poll_index]
            inc eax
            mov dword ptr [gJoin_poll_index], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0049ed4d:
            mov eax, dword ptr [gCurrent_join_poll_game]
            cmp eax, ebx
            je L0049ed65
            push eax
            call BrMemFree
            add esp, 4
            mov dword ptr [gCurrent_join_poll_game], ebx
    L0049ed65:
            inc dword ptr [gJoin_poll_index]
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0049ed70:
            mov eax, dword ptr [gCurrent_join_poll_game]
            mov dword ptr [gJoin_poll_index], ebx
            cmp eax, ebx
            je L0049ee12
            push eax
            call BrMemFree
            add esp, 4
            mov dword ptr [gCurrent_join_poll_game], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0049ed97:
            cmp dword ptr [gBastard_has_answered], ebx
            je L0049edcb
            mov ecx, dword ptr [gCurrent_join_poll_game]
            call dword ptr [gAdd_proc]
            mov ecx, dword ptr [gCurrent_join_poll_game]
            cmp ecx, ebx
            je L0049ee02
            cmp dword ptr [gNet_mode], 2
            jne L0049edfd
            mov ecx, dword ptr [gCurrent_net_game]
            call PDNetHostFinishGame
            jmp L0049ee02
    L0049edcb:
            call PDGetTotalTime
            sub eax, dword ptr [gAsk_time]
            cmp eax, 0x2710
            jbe L0049ee12
            mov ecx, dword ptr [gCurrent_join_poll_game]
            cmp ecx, ebx
            je L0049ee02
            cmp dword ptr [gNet_mode], 2
            jne L0049edfd
            mov ecx, dword ptr [gCurrent_net_game]
            call PDNetHostFinishGame
            jmp L0049ee02
    L0049edfd:
            call PDNetLeaveGame
    L0049ee02:
            mov dword ptr [gTime_for_next_one], 1
            mov dword ptr [gCurrent_join_poll_game], ebx
    L0049ee12:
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
    }
}
