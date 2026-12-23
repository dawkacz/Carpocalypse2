/* Original assembly of NetGuaranteedSendMessageToPlayer. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a5e20
int C2_NAKED C2_HOOK_FASTCALL NetGuaranteedSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, undefined4 pPlayer, void* pNotifyFail) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, edx
            mov ebx, 0xff
            push edi
            cmp word ptr [esi + 0x14], bx
            je L004a5e3b
            mov ecx, offset gMatchData_0065a334
            call PDFatalError
    L004a5e3b:
            mov ecx, dword ptr [gNumber_of_net_players]
            xor edi, edi
            test ecx, ecx
            jle L004a6013
            mov edx, dword ptr [esp + 0x14]
            mov eax, offset gNet_players+0x24
    L004a5e54:
            cmp dword ptr [eax], edx
            je L004a5e6c
            inc edi
            add eax, 0xd4
            cmp edi, ecx
            jl L004a5e54
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L004a5e6c:
            mov eax, dword ptr [gLocal_net_ID]
            cmp edx, eax
            jne L004a5eba
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov word ptr [esi + 0x14], 1
            call GetRaceTime
            mov ecx, esi
            push eax
            lea eax, [edi + edi*2]
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, edi
            lea edx, [eax*4 + gNet_players]
            call ReceivedMessage
            cmp word ptr [esi + 0x14], bx
            je L004a600a
            mov byte ptr [esi + 0x19], bl
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L004a5eba:
            mov ecx, dword ptr [esp + 0x18]
            push ecx
            push edx
            xor edx, edx
            mov ecx, esi
            call AddToGuaranteeList
            lea ecx, [esi + 0x18]
            xor ebp, ebp
            mov dword ptr [esp + 0x18], ecx
            mov edx, 2
    L004a5ed7:
            xor eax, eax
            mov al, byte ptr [ecx]
            add ebp, eax
            add ecx, eax
            dec edx
            jne L004a5ed7
            lea eax, [edi + edi*2]
            lea esi, [eax + eax*8]
            mov eax, dword ptr [gThis_net_player_index]
            shl esi, 1
            lea ecx, [eax + eax*2]
            sub esi, edi
            shl esi, 2
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            lea edi, [esi + gNet_players]
            lea eax, [edx*4 + gNet_players]
            cmp edi, eax
            jne L004a5f19
            mov ecx, 0x65a148
            call PDFatalError
    L004a5f19:
            mov ebx, dword ptr [edi + 0xcc]
            test ebx, ebx
            je L004a5fb2
            xor ecx, ecx
            mov cx, word ptr [ebx + 0x16]
            add ecx, ebp
            cmp ecx, 0x200
            jle L004a5fae
            mov eax, dword ptr [gNet_mode]
            mov edx, dword ptr [gCurrent_net_game]
            mov edi, dword ptr [edi + 0x24]
            mov dword ptr [esp + 0x14], edx
            test eax, eax
            je L004a5f9c
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [ebx + 8], eax
            call PDGetTotalTime
            mov dword ptr [ebx + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a5f9c
            mov ecx, offset gNet_players+0x24
    L004a5f6e:
            cmp dword ptr [ecx], edi
            je L004a5f7f
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a5f6e
            jmp L004a5f9c
    L004a5f7f:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            mov ecx, dword ptr [esp + 0x14]
            push edx
            mov edx, ebx
            call PDNetSendMessageToAddress
    L004a5f9c:
            lea edi, [esi + gNet_players]
            xor ebx, ebx
            mov dword ptr [edi + 0xcc], 0
    L004a5fae:
            test ebx, ebx
            jne L004a5fd0
    L004a5fb2:
            mov ecx, 0x200
            call NetAllocateMessage
            mov ebx, eax
            mov dword ptr [edi + 0xcc], eax
            mov word ptr [ebx + 0x16], 0x18
            mov word ptr [ebx + 0x14], 0
    L004a5fd0:
            mov ax, word ptr [ebx + 0x16]
            mov edi, ebx
            mov ecx, eax
            and ecx, 0xffff
            lea edx, [ebp + eax]
            add edi, ecx
            inc word ptr [ebx + 0x14]
            mov word ptr [ebx + 0x16], dx
            mov eax, dword ptr [esi + gNet_players+0xcc]
            mov esi, dword ptr [esp + 0x18]
            mov ecx, ebp
            inc word ptr [eax + 0x14]
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
    L004a600a:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L004a6013:
            pop edi
            pop esi
            pop ebp
            or eax, 0xffffffff
            pop ebx
            ret 8
            nop
            nop
            nop
    }
}
