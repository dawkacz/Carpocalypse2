/* Original assembly of NetGuaranteedSendMessageToEverybody. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a5bc0
int C2_NAKED C2_HOOK_FASTCALL NetGuaranteedSendMessageToEverybody(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pArg3) {
    __asm {
            push ecx
            mov eax, dword ptr [gLocal_net_ID]
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov ebx, 0xff
            mov dword ptr [esi + 0x10], eax
            cmp word ptr [esi + 0x14], bx
            je L004a5bf0
            mov ecx, offset gMatchData_0065a2e8
            call PDFatalError
    L004a5bf0:
            mov word ptr [esi + 0x14], 1
            call GetRaceTime
            push eax
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            mov ecx, esi
            call ReceivedMessage
            mov word ptr [esi + 0x14], bx
            mov eax, dword ptr [gNumber_of_net_players]
            xor ebp, ebp
            cmp eax, 1
            jne L004a5c36
            mov byte ptr [esi + 0x19], bl
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
    L004a5c36:
            xor ebx, ebx
            test eax, eax
            jle L004a5c6e
            mov edi, offset gNet_players+0x24
    L004a5c41:
            cmp ebx, dword ptr [gThis_net_player_index]
            je L004a5c63
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esp + 0x10]
            push edx
            push eax
            mov edx, esi
            call NetGuaranteedSendMessageToPlayer
            or ebp, eax
            mov eax, dword ptr [gNumber_of_net_players]
    L004a5c63:
            inc ebx
            add edi, 0xd4
            cmp ebx, eax
            jl L004a5c41
    L004a5c6e:
            pop edi
            mov eax, ebp
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret 4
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
