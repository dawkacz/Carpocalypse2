/* Original assembly of NetPlayerStatusChanged. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a57e0
void C2_NAKED C2_HOOK_FASTCALL NetPlayerStatusChanged(tPlayer_status pNew_status) {
    __asm {
            sub esp, 0x10
            mov edx, dword ptr [gNet_mode]
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            test edx, edx
            mov dword ptr [esp + 0x14], ebp
            je L004a5b27
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea eax, [ecx*4 + gNet_players+0x48]
            mov ecx, dword ptr [ecx*4 + gNet_players+0x48]
            cmp ecx, ebp
            je L004a5b27
            mov dword ptr [eax], ebp
            mov eax, edx
            sub eax, 2
            je L004a58a7
            dec eax
            jne L004a5a39
            xor edx, edx
            mov cl, 0xb
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            je L004a5859
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 0xb
    L004a5859:
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov ax, word ptr [edx*4 + gNet_players+0x48]
            mov word ptr [esi + 0x1a], ax
            mov eax, dword ptr [gNet_mode]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            je L004a5a39
            mov ecx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], ecx
            call PDGetTotalTime
            mov edx, esi
            mov ecx, edi
            push edi
            mov dword ptr [esi + 0x10], eax
            call PDNetSendMessageToAddress
            jmp L004a5a39
    L004a58a7:
            mov edx, dword ptr [gNumber_of_net_players]
            mov cl, 0x2e
            call NetGetContentsSize
            mov edi, eax
            add edi, 0x18
            mov ecx, edi
            call NetAllocateMessage
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x1c], esi
            je L004a58d8
            mov word ptr [esi + 0x14], 1
            mov word ptr [esi + 0x16], di
            mov byte ptr [esi + 0x19], 0x2e
    L004a58d8:
            mov dword ptr [esi + 0x1c], 0
            mov dl, byte ptr [gNumber_of_net_players]
            mov byte ptr [esi + 0x20], dl
            mov ecx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test ecx, ecx
            jle L004a591b
            mov ecx, offset gNet_players+0x48
    L004a58f9:
            mov edx, dword ptr [ecx - 0x24]
            mov edi, dword ptr [esi + 0x1c]
            add edi, edx
            inc eax
            mov dword ptr [esi + 0x1c], edi
            mov dl, byte ptr [ecx]
            mov byte ptr [eax + esi + 0x20], dl
            mov edx, dword ptr [gNumber_of_net_players]
            add ecx, 0xd4
            cmp eax, edx
            jl L004a58f9
    L004a591b:
            xor ebx, ebx
            lea eax, [esi + 0x18]
            mov bx, word ptr [esi + 0x16]
            mov dword ptr [esp + 0x18], eax
            sub ebx, 0x18
            xor ecx, ecx
            mov byte ptr [eax], bl
            mov eax, dword ptr [gNumber_of_net_players]
            test eax, eax
            mov dword ptr [esp + 0x10], ecx
            jle L004a5a2b
            mov eax, dword ptr [gThis_net_player_index]
            mov ebp, offset gNet_players+0xcc
    L004a594a:
            cmp ecx, eax
            je L004a5a0a
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea eax, [ebp - 0xcc]
            lea edx, [ecx*4 + gNet_players]
            cmp eax, edx
            jne L004a5977
            mov ecx, 0x65a148
            call PDFatalError
    L004a5977:
            mov edx, dword ptr [ebp]
            test edx, edx
            je L004a59ad
            xor ecx, ecx
            mov cx, word ptr [edx + 0x16]
            add ecx, ebx
            cmp ecx, 0x200
            jle L004a59a9
            mov eax, dword ptr [ebp - 0xa8]
            mov ecx, dword ptr [gCurrent_net_game]
            push eax
            call NetReallySendMessageToPlayer
            mov dword ptr [ebp], 0
            xor edx, edx
    L004a59a9:
            test edx, edx
            jne L004a59c8
    L004a59ad:
            mov ecx, 0x200
            call NetAllocateMessage
            mov edx, eax
            mov dword ptr [ebp], eax
            mov word ptr [edx + 0x16], 0x18
            mov word ptr [edx + 0x14], 0
    L004a59c8:
            mov ax, word ptr [edx + 0x16]
            mov edi, edx
            mov ecx, eax
            add eax, ebx
            and ecx, 0xffff
            mov word ptr [edx + 0x16], ax
            add edi, ecx
            inc word ptr [edx + 0x14]
            test edi, edi
            je L004a5a05
            mov esi, dword ptr [esp + 0x18]
            mov ecx, ebx
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gThis_net_player_index]
            mov esi, dword ptr [esp + 0x1c]
            jmp L004a5a0a
    L004a5a05:
            mov eax, dword ptr [gThis_net_player_index]
    L004a5a0a:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [gNumber_of_net_players]
            inc ecx
            add ebp, 0xd4
            cmp ecx, edx
            mov dword ptr [esp + 0x10], ecx
            jl L004a594a
            mov ebp, dword ptr [esp + 0x14]
    L004a5a2b:
            mov eax, 0xff
            cmp word ptr [esi + 0x14], ax
            je L004a5a39
            mov byte ptr [esi + 0x19], al
    L004a5a39:
            call PDGetTotalTime
            mov edx, dword ptr [gNumber_of_net_players]
            mov dword ptr [gLast_flush_message], eax
            test edx, edx
            mov dword ptr [esp + 0x10], 0
            jle L004a5aef
            mov ebp, offset gNet_players+0xcc
    L004a5a5e:
            mov esi, dword ptr [ebp]
            test esi, esi
            je L004a5ad4
            mov eax, dword ptr [gNet_mode]
            mov ebx, dword ptr [ebp - 0xa8]
            mov edi, dword ptr [gCurrent_net_game]
            test eax, eax
            je L004a5acd
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a5acd
            mov ecx, offset gNet_players+0x24
    L004a5a9b:
            cmp dword ptr [ecx], ebx
            je L004a5aac
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a5a9b
            jmp L004a5acd
    L004a5aac:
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
    L004a5acd:
            mov dword ptr [ebp], 0
    L004a5ad4:
            mov eax, dword ptr [esp + 0x10]
            add ebp, 0xd4
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L004a5a5e
            mov ebp, dword ptr [esp + 0x14]
    L004a5aef:
            mov eax, dword ptr [gProgram_state+0xb0]
            test eax, eax
            je L004a5b18
            cmp ebp, 6
            jl L004a5b14
            cmp ebp, 8
            je L004a5b14
            mov ecx, offset gProgram_state+0xac
            call EnableCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
    L004a5b14:
            test eax, eax
            jne L004a5b27
    L004a5b18:
            cmp ebp, 6
            jge L004a5b27
            mov ecx, offset gProgram_state+0xac
            call DisableCar
    L004a5b27:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
            nop
    }
}
