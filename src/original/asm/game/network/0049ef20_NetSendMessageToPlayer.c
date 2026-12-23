/* Original assembly of NetSendMessageToPlayer. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049ef20
int C2_NAKED C2_HOOK_FASTCALL NetSendMessageToPlayer(tNet_game_details* pNet_game, tNet_message* pMessage, tPlayer_ID pPlayer_id) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gNumber_of_net_players]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], 0
            jle L0049f074
            mov ebp, offset gNet_players+0x24
    L0049ef45:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [ebp]
            cmp ecx, eax
            jne L0049f057
            xor ebx, ebx
            mov bx, word ptr [edx + 0x16]
            sub ebx, 0x18
            mov byte ptr [edx + 0x18], bl
            mov eax, dword ptr [gThis_net_player_index]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea eax, [ebp - 0x24]
            lea edx, [ecx*4 + gNet_players]
            cmp eax, edx
            jne L0049ef87
            mov ecx, 0x65a148
            call PDFatalError
    L0049ef87:
            mov esi, dword ptr [ebp + 0xa8]
            test esi, esi
            je L0049f016
            xor ecx, ecx
            mov cx, word ptr [esi + 0x16]
            add ecx, ebx
            cmp ecx, 0x200
            jle L0049f012
            mov eax, dword ptr [gNet_mode]
            mov edx, dword ptr [gCurrent_net_game]
            mov edi, dword ptr [ebp]
            mov dword ptr [esp + 0x18], edx
            test eax, eax
            je L0049f00a
            mov eax, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], eax
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L0049f00a
            mov ecx, offset gNet_players+0x24
    L0049efdc:
            cmp dword ptr [ecx], edi
            je L0049efed
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049efdc
            jmp L0049f00a
    L0049efed:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            mov ecx, dword ptr [esp + 0x18]
            push edx
            mov edx, esi
            call PDNetSendMessageToAddress
    L0049f00a:
            xor esi, esi
            mov dword ptr [ebp + 0xa8], esi
    L0049f012:
            test esi, esi
            jne L0049f034
    L0049f016:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [ebp + 0xa8], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L0049f034:
            mov ax, word ptr [esi + 0x16]
            mov edi, esi
            mov ecx, eax
            and ecx, 0xffff
            lea edx, [ebx + eax]
            add edi, ecx
            inc word ptr [esi + 0x14]
            test edi, edi
            mov word ptr [esi + 0x16], dx
            jne L0049f091
            mov edx, dword ptr [esp + 0x14]
    L0049f057:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            add ebp, 0xd4
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L0049ef45
    L0049f074:
            mov ecx, 0xff
            cmp word ptr [edx + 0x14], cx
            je L0049f082
            mov byte ptr [edx + 0x19], cl
    L0049f082:
            mov eax, 0xfffffffd
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
    L0049f091:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, ebx
            mov edx, ecx
            lea esi, [eax + 0x18]
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, 0xff
            cmp word ptr [eax + 0x14], cx
            je L0049f0b6
            mov byte ptr [eax + 0x19], cl
    L0049f0b6:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0xc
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
            nop
            nop
            nop
    }
}
