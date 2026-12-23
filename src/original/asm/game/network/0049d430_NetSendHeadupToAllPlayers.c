/* Original assembly of NetSendHeadupToAllPlayers. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049d430
void C2_NAKED C2_HOOK_FASTCALL NetSendHeadupToAllPlayers(char* pMessage) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x14], ecx
            je L0049d616
            mov eax, dword ptr [gINT_00659d34]
            test eax, eax
            jl L0049d45b
            mov ecx, 0x65a170
            call PDFatalError
    L0049d45b:
            mov ecx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test ecx, ecx
            jle L0049d47a
            mov edx, dword ptr [gThis_net_player_index]
    L0049d46d:
            cmp eax, edx
            jne L0049d61e
            inc eax
            cmp eax, ecx
            jl L0049d46d
    L0049d47a:
            xor ebp, ebp
    L0049d47c:
            test ebp, ebp
            je L0049d616
            mov edi, dword ptr [esp + 0x14]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 2]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            mov dword ptr [esp + 0x10], eax
            rep movsb
            mov ecx, dword ptr [gNumber_of_net_players]
            test ecx, ecx
            jle L0049d60c
            mov ecx, dword ptr [gThis_net_player_index]
            mov ebx, offset gNet_players
    L0049d4c7:
            cmp eax, ecx
            je L0049d5f3
            cmp eax, dword ptr [gINT_00659d34]
            je L0049d5f3
            lea eax, [ecx + ecx*2]
            xor edx, edx
            mov dl, byte ptr [ebp]
            lea eax, [eax + eax*8]
            mov edi, edx
            shl eax, 1
            sub eax, ecx
            mov dword ptr [esp + 0x18], edi
            lea ecx, [eax*4 + gNet_players]
            cmp ebx, ecx
            jne L0049d505
            mov ecx, 0x65a148
            call PDFatalError
    L0049d505:
            mov esi, dword ptr [ebx + 0xcc]
            test esi, esi
            je L0049d598
            xor edx, edx
            mov dx, word ptr [esi + 0x16]
            add edx, edi
            cmp edx, 0x200
            jle L0049d594
            mov eax, dword ptr [gCurrent_net_game]
            mov edi, dword ptr [ebx + 0x24]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0049d588
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L0049d588
            mov ecx, offset gNet_players+0x24
    L0049d55a:
            cmp dword ptr [ecx], edi
            je L0049d56b
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049d55a
            jmp L0049d588
    L0049d56b:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, dword ptr [esp + 0x14]
            shl edx, 1
            sub edx, eax
            lea eax, [edx*4 + gNet_players]
            mov edx, esi
            push eax
            call PDNetSendMessageToAddress
    L0049d588:
            mov dword ptr [ebx + 0xcc], 0
            xor esi, esi
    L0049d594:
            test esi, esi
            jne L0049d5b6
    L0049d598:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [ebx + 0xcc], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L0049d5b6:
            mov ax, word ptr [esi + 0x16]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, eax
            mov edi, esi
            and ecx, 0xffff
            add edx, eax
            add edi, ecx
            inc word ptr [esi + 0x14]
            xor ecx, ecx
            mov word ptr [esi + 0x16], dx
            mov cl, byte ptr [ebp]
            mov esi, ebp
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gThis_net_player_index]
    L0049d5f3:
            mov edx, dword ptr [gNumber_of_net_players]
            inc eax
            add ebx, 0xd4
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L0049d4c7
    L0049d60c:
            mov dword ptr [gINT_00659d34], 0xffffffff
    L0049d616:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L0049d61e:
            lea ecx, [eax + eax*2]
            xor edx, edx
            mov dword ptr [gINT_00659d34], eax
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov esi, dword ptr [ecx*4 + gNet_players+0x24]
            mov cl, 0xd
            call NetGetContentsSize
            mov edx, dword ptr [gNumber_of_net_players]
            mov ebx, eax
            xor eax, eax
            mov dword ptr [esp + 0x10], ebx
            test edx, edx
            jle L0049d773
            mov ecx, offset gNet_players+0x24
    L0049d658:
            cmp dword ptr [ecx], esi
            je L0049d670
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049d658
            xor eax, eax
            mov ebp, eax
            jmp L0049d47c
    L0049d670:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea ebp, [edx*4 + gNet_players]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            cmp ebp, edx
            jne L0049d6a5
            mov ecx, 0x65a148
            call PDFatalError
    L0049d6a5:
            mov esi, dword ptr [ebp + 0xcc]
            test esi, esi
            je L0049d72e
            xor eax, eax
            mov ax, word ptr [esi + 0x16]
            add eax, ebx
            cmp eax, 0x200
            jle L0049d72a
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [ebp + 0x24]
            mov ebx, dword ptr [gCurrent_net_game]
            test eax, eax
            je L0049d71e
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L0049d71e
            mov ecx, offset gNet_players+0x24
    L0049d6f2:
            cmp dword ptr [ecx], edi
            je L0049d703
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049d6f2
            jmp L0049d71e
    L0049d703:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, ebx
            shl edx, 1
            sub edx, eax
            lea eax, [edx*4 + gNet_players]
            mov edx, esi
            push eax
            call PDNetSendMessageToAddress
    L0049d71e:
            mov ebx, dword ptr [esp + 0x10]
            xor esi, esi
            mov dword ptr [ebp + 0xcc], esi
    L0049d72a:
            test esi, esi
            jne L0049d74c
    L0049d72e:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [ebp + 0xcc], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L0049d74c:
            mov cx, word ptr [esi + 0x16]
            mov eax, esi
            mov edx, ecx
            add ecx, ebx
            and edx, 0xffff
            mov word ptr [esi + 0x16], cx
            add eax, edx
            inc word ptr [esi + 0x14]
            mov ebp, eax
            mov byte ptr [eax + 1], 0xd
            mov byte ptr [eax], bl
            jmp L0049d47c
    L0049d773:
            xor eax, eax
            mov ebp, eax
            jmp L0049d47c
            nop
            nop
            nop
            nop
    }
}
