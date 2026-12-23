/* Original assembly of BroadcastStatus. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a4ac0
void C2_NAKED C2_HOOK_FASTCALL BroadcastStatus(void) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            sub esp, 0xc
            sub eax, 2
            push ebx
            push ebp
            push esi
            push edi
            je L004a4b4e
            dec eax
            jne L004a4cdc
            xor edx, edx
            mov cl, 0xb
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L004a4b01
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 0xb
    L004a4b01:
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov dx, word ptr [ecx*4 + gNet_players+0x48]
            mov word ptr [esi + 0x1a], dx
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            je L004a4cdc
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov edx, esi
            mov ecx, edi
            push edi
            mov dword ptr [esi + 0x10], eax
            call PDNetSendMessageToAddress
            jmp L004a4cdc
    L004a4b4e:
            mov edx, dword ptr [gNumber_of_net_players]
            mov cl, 0x2e
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x18], esi
            je L004a4b7f
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 0x2e
    L004a4b7f:
            mov dword ptr [esi + 0x1c], 0
            mov cl, byte ptr [gNumber_of_net_players]
            mov byte ptr [esi + 0x20], cl
            mov ecx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test ecx, ecx
            jle L004a4bc2
            mov ecx, offset gNet_players+0x48
    L004a4ba0:
            mov edx, dword ptr [ecx - 0x24]
            mov ebp, dword ptr [esi + 0x1c]
            add ebp, edx
            inc eax
            mov dword ptr [esi + 0x1c], ebp
            mov dl, byte ptr [ecx]
            mov byte ptr [eax + esi + 0x20], dl
            mov edx, dword ptr [gNumber_of_net_players]
            add ecx, 0xd4
            cmp eax, edx
            jl L004a4ba0
    L004a4bc2:
            xor ebx, ebx
            lea eax, [esi + 0x18]
            mov bx, word ptr [esi + 0x16]
            mov dword ptr [esp + 0x14], eax
            sub ebx, 0x18
            xor ecx, ecx
            mov byte ptr [eax], bl
            mov eax, dword ptr [gNumber_of_net_players]
            test eax, eax
            mov dword ptr [esp + 0x10], ecx
            jle L004a4cce
            mov eax, dword ptr [gThis_net_player_index]
            mov ebp, offset gNet_players+0xcc
    L004a4bf1:
            cmp ecx, eax
            je L004a4cb1
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea eax, [ebp - 0xcc]
            lea edx, [ecx*4 + gNet_players]
            cmp eax, edx
            jne L004a4c1e
            mov ecx, 0x65a148
            call PDFatalError
    L004a4c1e:
            mov edx, dword ptr [ebp]
            test edx, edx
            je L004a4c54
            xor ecx, ecx
            mov cx, word ptr [edx + 0x16]
            add ecx, ebx
            cmp ecx, 0x200
            jle L004a4c50
            mov eax, dword ptr [ebp - 0xa8]
            mov ecx, dword ptr [gCurrent_net_game]
            push eax
            call NetReallySendMessageToPlayer
            mov dword ptr [ebp], 0
            xor edx, edx
    L004a4c50:
            test edx, edx
            jne L004a4c6f
    L004a4c54:
            mov ecx, 0x200
            call NetAllocateMessage
            mov edx, eax
            mov dword ptr [ebp], eax
            mov word ptr [edx + 0x16], 0x18
            mov word ptr [edx + 0x14], 0
    L004a4c6f:
            mov ax, word ptr [edx + 0x16]
            mov edi, edx
            mov ecx, eax
            add eax, ebx
            and ecx, 0xffff
            mov word ptr [edx + 0x16], ax
            add edi, ecx
            inc word ptr [edx + 0x14]
            test edi, edi
            je L004a4cac
            mov esi, dword ptr [esp + 0x14]
            mov ecx, ebx
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gThis_net_player_index]
            mov esi, dword ptr [esp + 0x18]
            jmp L004a4cb1
    L004a4cac:
            mov eax, dword ptr [gThis_net_player_index]
    L004a4cb1:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [gNumber_of_net_players]
            inc ecx
            add ebp, 0xd4
            cmp ecx, edx
            mov dword ptr [esp + 0x10], ecx
            jl L004a4bf1
    L004a4cce:
            mov eax, 0xff
            cmp word ptr [esi + 0x14], ax
            je L004a4cdc
            mov byte ptr [esi + 0x19], al
    L004a4cdc:
            call PDGetTotalTime
            mov edx, dword ptr [gNumber_of_net_players]
            mov dword ptr [gLast_flush_message], eax
            test edx, edx
            mov dword ptr [esp + 0x10], 0
            jle L004a4d8e
            mov ebp, offset gNet_players+0xcc
    L004a4d01:
            mov esi, dword ptr [ebp]
            test esi, esi
            je L004a4d77
            mov eax, dword ptr [gNet_mode]
            mov ebx, dword ptr [ebp - 0xa8]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            je L004a4d70
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a4d70
            mov ecx, offset gNet_players+0x24
    L004a4d3e:
            cmp dword ptr [ecx], ebx
            je L004a4d4f
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a4d3e
            jmp L004a4d70
    L004a4d4f:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            mov ecx, edi
            push edx
            mov edx, esi
            call PDNetSendMessageToAddress
            mov edx, dword ptr [gNumber_of_net_players]
    L004a4d70:
            mov dword ptr [ebp], 0
    L004a4d77:
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0xd4
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L004a4d01
    L004a4d8e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
            nop
    }
}
