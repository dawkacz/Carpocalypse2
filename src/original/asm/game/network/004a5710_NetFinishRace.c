/* Original assembly of NetFinishRace. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a5710
void C2_NAKED C2_HOOK_FASTCALL NetFinishRace(tNet_game_details* pDetails, tRace_over_reason pReason) {
    __asm {
            push ecx
            push ebx
            push ebp
            mov ebp, edx
            push esi
            push edi
            xor edx, edx
            mov cl, 0xa
            mov dword ptr [gSynch_race_start], 0
            call NetGetContentsSize
            xor edx, edx
            mov cl, 5
            mov ebx, eax
            call NetGetContentsSize
            xor edx, edx
            mov cl, 0xa
            mov dword ptr [esp + 0x10], eax
            call NetGetContentsSize
            mov ecx, dword ptr [esp + 0x10]
            lea edi, [eax + ecx + 0x18]
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            mov ecx, 0xff
            test esi, esi
            je L004a577f
            mov al, byte ptr [esp + 0x10]
            mov byte ptr [esi + 0x18], bl
            and ebx, ecx
            mov word ptr [esi + 0x14], cx
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 0xa
            xor edx, edx
            mov byte ptr [esi + ebx + 0x19], 5
            mov dl, byte ptr [esi + 0x18]
            mov byte ptr [esi + edx + 0x18], al
    L004a577f:
            mov dword ptr [esi + 0x1c], ebp
            mov eax, dword ptr [gNumber_of_net_players]
            mov edx, dword ptr [gCurrent_net_game]
            xor ebp, ebp
            cmp eax, 1
            mov dword ptr [esp + 0x10], edx
            jne L004a57a1
            mov byte ptr [esi + 0x19], cl
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L004a57a1:
            xor ebx, ebx
            test eax, eax
            jle L004a57d6
            mov edi, offset gNet_players+0x24
    L004a57ac:
            cmp ebx, dword ptr [gThis_net_player_index]
            je L004a57cb
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push eax
            mov edx, esi
            call NetGuaranteedSendMessageToPlayer
            or ebp, eax
            mov eax, dword ptr [gNumber_of_net_players]
    L004a57cb:
            inc ebx
            add edi, 0xd4
            cmp ebx, eax
            jl L004a57ac
    L004a57d6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
    }
}
