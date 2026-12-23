/* Original assembly of NetSendHeadupToEverybody. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049d780

void C2_NAKED C2_HOOK_FASTCALL NetSendHeadupToEverybody(const char* pMessage) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gNet_mode]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            test eax, eax
            mov dword ptr [esp + 0x14], edi
            je L0049d981
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L0049d7b7
            push edi
            push -4
            push 0xbb8
            xor edx, edx
            mov ecx, 4
            call NewTextHeadupSlot
    L0049d7b7:
            mov eax, dword ptr [gINT_00659d34]
            test eax, eax
            jl L0049d7ca
            mov ecx, 0x65a170
            call PDFatalError
    L0049d7ca:
            mov ecx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test ecx, ecx
            jle L0049d7e9
            mov edx, dword ptr [gThis_net_player_index]
    L0049d7dc:
            cmp eax, edx
            jne L0049d989
            inc eax
            cmp eax, ecx
            jl L0049d7dc
    L0049d7e9:
            xor ebp, ebp
    L0049d7eb:
            test ebp, ebp
            je L0049d981
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 2]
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
            jle L0049d977
            mov ecx, dword ptr [gThis_net_player_index]
            mov ebx, offset gNet_players
    L0049d832:
            cmp eax, ecx
            je L0049d95e
            cmp eax, dword ptr [gINT_00659d34]
            je L0049d95e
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
            jne L0049d870
            mov ecx, 0x65a148
            call PDFatalError
    L0049d870:
            mov esi, dword ptr [ebx + 0xcc]
            test esi, esi
            je L0049d903
            xor edx, edx
            mov dx, word ptr [esi + 0x16]
            add edx, edi
            cmp edx, 0x200
            jle L0049d8ff
            mov eax, dword ptr [gCurrent_net_game]
            mov edi, dword ptr [ebx + 0x24]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L0049d8f3
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L0049d8f3
            mov ecx, offset gNet_players+0x24
    L0049d8c5:
            cmp dword ptr [ecx], edi
            je L0049d8d6
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049d8c5
            jmp L0049d8f3
    L0049d8d6:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, dword ptr [esp + 0x14]
            shl edx, 1
            sub edx, eax
            lea eax, [edx*4 + gNet_players]
            mov edx, esi
            push eax
            call PDNetSendMessageToAddress
    L0049d8f3:
            mov dword ptr [ebx + 0xcc], 0
            xor esi, esi
    L0049d8ff:
            test esi, esi
            jne L0049d921
    L0049d903:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [ebx + 0xcc], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L0049d921:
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
    L0049d95e:
            mov edx, dword ptr [gNumber_of_net_players]
            inc eax
            add ebx, 0xd4
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L0049d832
    L0049d977:
            mov dword ptr [gINT_00659d34], 0xffffffff
    L0049d981:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L0049d989:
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
            jle L0049dae6
            mov ecx, offset gNet_players+0x24
    L0049d9c3:
            cmp dword ptr [ecx], esi
            je L0049d9db
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049d9c3
            xor eax, eax
            mov ebp, eax
            jmp L0049d7eb
    L0049d9db:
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
            jne L0049da10
            mov ecx, 0x65a148
            call PDFatalError
    L0049da10:
            mov esi, dword ptr [ebp + 0xcc]
            test esi, esi
            je L0049daa1
            xor eax, eax
            mov ax, word ptr [esi + 0x16]
            add eax, ebx
            cmp eax, 0x200
            jle L0049da9d
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [ebp + 0x24]
            mov ebx, dword ptr [gCurrent_net_game]
            test eax, eax
            je L0049da8d
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L0049da8d
            mov ecx, offset gNet_players+0x24
    L0049da61:
            cmp dword ptr [ecx], edi
            je L0049da72
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049da61
            jmp L0049da8d
    L0049da72:
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, ebx
            shl edx, 1
            sub edx, eax
            lea eax, [edx*4 + gNet_players]
            mov edx, esi
            push eax
            call PDNetSendMessageToAddress
    L0049da8d:
            mov ebx, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x14]
            xor esi, esi
            mov dword ptr [ebp + 0xcc], esi
    L0049da9d:
            test esi, esi
            jne L0049dabf
    L0049daa1:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [ebp + 0xcc], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L0049dabf:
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
            jmp L0049d7eb
    L0049dae6:
            xor eax, eax
            mov ebp, eax
            jmp L0049d7eb
            nop
    }
}
