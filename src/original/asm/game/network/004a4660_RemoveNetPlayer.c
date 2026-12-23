/* Original assembly of RemoveNetPlayer. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a4660
void C2_NAKED C2_HOOK_FASTCALL RemoveNetPlayer(register tPlayer_ID pPlayer_id) {
    __asm {
            sub esp, 0xc
            push ebx
            mov ebx, dword ptr [gNumber_of_net_players]
            push ebp
            push esi
            lea eax, [ebx + ebx*2]
            push edi
            push 0xb9
            mov ebp, ecx
            lea esi, [eax + eax*8]
            shl esi, 1
            sub esi, ebx
            shl esi, 2
            push esi
            call BrMemAllocate
            mov ecx, esi
            mov edx, eax
            mov eax, ecx
            mov esi, offset gNet_players
            mov edi, edx
            add esp, 8
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            mov dword ptr [esp + 0x14], edx
            test ebx, ebx
            rep movsb
            jle L004a4734
            lea ecx, [edx + 0x24]
    L004a46b4:
            cmp ebp, dword ptr [ecx]
            je L004a46c5
            inc eax
            add ecx, 0xd4
            cmp eax, ebx
            jl L004a46b4
            jmp L004a4734
    L004a46c5:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edi, [edx + ecx*4]
            mov ecx, dword ptr [edx + ecx*4 + 0x4c]
            test ecx, ecx
            jl L004a46e8
            lea ecx, [ecx + ecx*4]
            mov dword ptr [ecx*4 + gCar_details], 0
    L004a46e8:
            mov ecx, dword ptr [edi + 0x8c]
            test ecx, ecx
            jl L004a4713
            mov esi, dword ptr [gCurrent_net_game]
            mov esi, dword ptr [esi + 0x70]
            cmp esi, 2
            je L004a4705
            cmp esi, 1
            jne L004a4713
    L004a4705:
            lea ecx, [ecx + ecx*4]
            mov dword ptr [ecx*4 + gCar_details], 0
    L004a4713:
            dec ebx
            cmp eax, ebx
            jge L004a4734
            mov edx, ebx
            sub edx, eax
    L004a471c:
            lea eax, [edi + 0xd4]
            mov ecx, 0x35
            mov esi, eax
            dec edx
            rep movsd
            mov edi, eax
            jne L004a471c
            mov edx, dword ptr [esp + 0x14]
    L004a4734:
            mov ecx, ebx
            call NetPlayersChanged
            mov edx, dword ptr [esp + 0x14]
            push edx
            call BrMemFree
            mov ecx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [gNumber_of_net_players]
            add esp, 4
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [ecx + 0x34], eax
            mov eax, dword ptr [gNumber_of_net_players]
            test eax, eax
            jle L004a487a
            mov dword ptr [esp + 0x14], offset gNet_players
    L004a4773:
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
            je L004a47d8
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
    L004a47d8:
            mov edx, dword ptr [gNumber_of_net_players]
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x14]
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
            jne L004a4828
            mov byte ptr [ebp + 0x19], 0xff
            mov eax, dword ptr [gNumber_of_net_players]
            jmp L004a485b
    L004a4828:
            cmp eax, edi
            jle L004a485b
            mov esi, offset gNet_players+0x24
    L004a4831:
            cmp edi, dword ptr [gThis_net_player_index]
            je L004a4850
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esp + 0x18]
            push 0
            push eax
            mov edx, ebp
            call NetGuaranteedSendMessageToPlayer
            or ebx, eax
            mov eax, dword ptr [gNumber_of_net_players]
    L004a4850:
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L004a4831
    L004a485b:
            mov ecx, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x14]
            inc ecx
            add esi, 0xd4
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x14], esi
            jl L004a4773
    L004a487a:
            mov ecx, dword ptr [gUINT_00690c40]
            mov eax, dword ptr [gInitialised_grid]
            inc ecx
            test eax, eax
            mov dword ptr [gUINT_00690c40], ecx
            je L004a48c7
            call SetUpNetCarPositions
            mov eax, dword ptr [gINT_0074b780]
            test eax, eax
            je L004a48c7
            mov ecx, dword ptr [gNumber_of_net_players]
            mov dword ptr [gSynch_race_start], 1
            cmp ecx, 1
            jle L004a48c7
            mov eax, offset gNet_players+0x134
            dec ecx
    L004a48b9:
            mov dword ptr [eax], 1
            add eax, 0xd4
            dec ecx
            jne L004a48b9
    L004a48c7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
            nop
    }
}
