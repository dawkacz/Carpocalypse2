/* Original assembly of DeclareWinner. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049a760
void C2_NAKED C2_HOOK_FASTCALL DeclareWinner(int pWinner_index) {
    __asm {
            sub esp, 0x108
            mov eax, dword ptr [gWinner_declared]
            push ebx
            mov ebx, ecx
            test eax, eax
            mov dword ptr [esp + 8], ebx
            jne L0049a934
            push edi
            push esi
            mov ecx, 1
            push ebp
            mov dword ptr [gWinner_declared], ecx
            call DoNetScores2
            xor edx, edx
            mov cl, 0xa
            call NetBuildGuaranteedMessage
            lea ecx, [ebx + ebx*2]
            mov dword ptr [eax + 0x1c], 8
            push 0
            mov edx, eax
            lea esi, [ecx + ecx*8]
            shl esi, 1
            sub esi, ebx
            shl esi, 2
            mov ecx, dword ptr [esi + gNet_players+0x24]
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetGuaranteedSendMessageToPlayer
            mov edx, dword ptr [esi + gNet_players+0x88]
            inc edx
            mov dword ptr [esi + gNet_players+0x88], edx
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            cmp eax, 4
            je L0049a7df
            test eax, eax
            jne L0049a7f2
    L0049a7df:
            mov eax, dword ptr [gScores_for_places+0x14]
            mov ecx, dword ptr [esi + gNet_players+0x90]
            add ecx, eax
            mov dword ptr [esi + gNet_players+0x90], ecx
    L0049a7f2:
            mov ecx, 0xbd
            call GetMiscString
            lea ecx, [esi + gNet_players+0x28]
            lea edx, [esp + 0x18]
            push eax
            push ecx
            push 0x659b50
            push edx
            call sprintf
            mov ebp, dword ptr [gNumber_of_net_players]
            add esp, 0x10
            xor edi, edi
            test ebp, ebp
            mov dword ptr [esp + 0x10], edi
            jle L0049a8d7
            mov esi, offset gNet_players+0x90
    L0049a82f:
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 4
            je L0049a884
            test eax, eax
            je L0049a884
            mov edx, dword ptr [esi + 4]
            test ebp, ebp
            jle L0049a86e
            mov ebx, dword ptr [esi - 0x2c]
            mov eax, offset gNet_players+0x94
            mov edi, ebp
    L0049a851:
            cmp dword ptr [eax - 0x30], ebx
            jne L0049a85e
            mov ecx, dword ptr [eax]
            cmp ecx, edx
            jge L0049a85e
            mov edx, ecx
    L0049a85e:
            add eax, 0xd4
            dec edi
            jne L0049a851
            mov edi, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x14]
    L0049a86e:
            lea ecx, [edx*4]
            mov edx, offset gScores_for_places+0x14
            sub edx, ecx
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [edx]
            add ecx, eax
            mov dword ptr [esi], ecx
    L0049a884:
            mov ecx, dword ptr [esi - 0x14]
            inc ecx
            cmp edi, ebx
            mov dword ptr [esi - 0x14], ecx
            je L0049a8c4
            xor edx, edx
            mov cl, 0xa
            call NetBuildGuaranteedMessage
            mov dword ptr [eax + 0x1c], 9
            mov ecx, dword ptr [esi - 0x6c]
            push 0
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, eax
            call NetGuaranteedSendMessageToPlayer
            mov edx, dword ptr [esi - 0x6c]
            lea ecx, [esp + 0x18]
            call NetSendHeadupToPlayer
            mov ebp, dword ptr [gNumber_of_net_players]
    L0049a8c4:
            inc edi
            add esi, 0xd4
            cmp edi, ebp
            mov dword ptr [esp + 0x10], edi
            jl L0049a82f
    L0049a8d7:
            xor edx, edx
            mov cl, 0x1e
            mov dword ptr [gReceived_game_scores], 1
            call NetBuildGuaranteedMessage
            mov ecx, dword ptr [gNumber_of_net_players]
            xor edi, edi
            test ecx, ecx
            jle L0049a922
            mov esi, offset gNet_players+0x88
            lea ecx, [eax + 0x20]
    L0049a8fe:
            mov edx, dword ptr [esi - 0xc]
            inc edi
            mov dword ptr [ecx - 4], edx
            mov edx, dword ptr [esi]
            mov dword ptr [ecx], edx
            mov edx, dword ptr [esi + 8]
            mov dword ptr [ecx + 4], edx
            mov edx, dword ptr [gNumber_of_net_players]
            add ecx, 0xc
            add esi, 0xd4
            cmp edi, edx
            jl L0049a8fe
    L0049a922:
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            mov edx, eax
            call NetGuaranteedSendMessageToAllPlayers
            pop ebp
            pop esi
            pop edi
    L0049a934:
            pop ebx
            add esp, 0x108
            ret
            nop
            nop
            nop
            nop
    }
}
