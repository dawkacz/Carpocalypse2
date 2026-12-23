/* Original assembly of NetGuaranteedSendMessageToAllPlayers. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a5b50
int C2_NAKED C2_HOOK_FASTCALL NetGuaranteedSendMessageToAllPlayers(tNet_game_details* pDetails, tNet_message* pMessage, void* pNotifyFail) {
    __asm {
            push ecx
            mov eax, dword ptr [gNumber_of_net_players]
            push ebx
            xor ebx, ebx
            push ebp
            cmp eax, 1
            mov ebp, edx
            mov dword ptr [esp + 8], ecx
            jne L004a5b71
            mov byte ptr [ebp + 0x19], 0xff
            xor eax, eax
            pop ebp
            pop ebx
            pop ecx
            ret 4
    L004a5b71:
            push edi
            xor edi, edi
            test eax, eax
            jle L004a5bac
            push esi
            mov esi, offset gNet_players+0x24
    L004a5b7e:
            cmp edi, dword ptr [gThis_net_player_index]
            je L004a5ba0
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esi]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x18]
            mov edx, ebp
            call NetGuaranteedSendMessageToPlayer
            or ebx, eax
            mov eax, dword ptr [gNumber_of_net_players]
    L004a5ba0:
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L004a5b7e
            pop esi
    L004a5bac:
            pop edi
            mov eax, ebx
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
            nop
            nop
            nop
    }
}
