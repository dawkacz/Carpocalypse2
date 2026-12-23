/* Original assembly of CheckForDisappearees. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a4da0
void C2_NAKED C2_HOOK_FASTCALL CheckForDisappearees(void) {
    __asm {
            sub esp, 0x110
            push ebx
            push ebp
            push esi
            push edi
            call PDGetTotalTime
            mov ecx, eax
            mov eax, dword ptr [gNet_mode]
            mov esi, 2
            mov dword ptr [esp + 0x1c], ecx
            cmp eax, esi
            jne L004a5063
            mov eax, dword ptr [gNumber_of_net_players]
            mov dword ptr [esp + 0x14], 0
            test eax, eax
            jle L004a50a4
            mov ebx, offset gNet_players+0x14
            mov dword ptr [esp + 0x10], ebx
            jmp L004a4deb
    L004a4de7:
            mov ecx, dword ptr [esp + 0x1c]
    L004a4deb:
            mov eax, dword ptr [ebx + 0xc]
            test eax, eax
            jne L004a5037
            mov eax, dword ptr [ebx]
            test eax, eax
            je L004a5037
            sub ecx, eax
            cmp ecx, 0xea60
            jl L004a5037
            lea edi, [ebx + 0x14]
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x20]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, 0x5a
            call GetMiscString
            mov edx, eax
            mov edi, 0x58f640
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea ebp, [esp + 0x20]
            mov esi, edi
            mov edi, ebp
            mov ebp, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebp
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebp
            lea ebp, [esp + 0x20]
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, ebp
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [gNet_mode]
            mov ecx, edx
            and ecx, 3
            test eax, eax
            rep movsb
            je L004a500e
            mov eax, dword ptr [gINT_00659d34]
            test eax, eax
            jl L004a4eb5
            mov ecx, 0x65a170
            call PDFatalError
    L004a4eb5:
            mov ecx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test ecx, ecx
            jle L004a4ed4
            mov edx, dword ptr [gThis_net_player_index]
    L004a4ec7:
            cmp eax, edx
            jne L004a50af
            inc eax
            cmp eax, ecx
            jl L004a4ec7
    L004a4ed4:
            xor ebp, ebp
    L004a4ed6:
            test ebp, ebp
            je L004a500e
            lea edi, [esp + 0x20]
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
            mov dword ptr [esp + 0x18], eax
            rep movsb
            mov ecx, dword ptr [gNumber_of_net_players]
            test ecx, ecx
            jle L004a5004
            mov ecx, dword ptr [gThis_net_player_index]
            mov ebx, offset gNet_players+0xcc
    L004a4f21:
            cmp eax, ecx
            je L004a4fe7
            cmp eax, dword ptr [gINT_00659d34]
            je L004a4fe7
            lea eax, [ecx + ecx*2]
            xor edx, edx
            mov dl, byte ptr [ebp]
            lea eax, [eax + eax*8]
            mov esi, edx
            shl eax, 1
            sub eax, ecx
            lea edx, [ebx - 0xcc]
            lea ecx, [eax*4 + gNet_players]
            cmp edx, ecx
            jne L004a4f61
            mov ecx, 0x65a148
            call PDFatalError
    L004a4f61:
            mov edx, dword ptr [ebx]
            test edx, edx
            je L004a4f94
            xor eax, eax
            mov ax, word ptr [edx + 0x16]
            add eax, esi
            cmp eax, 0x200
            jle L004a4f90
            mov ecx, dword ptr [ebx - 0xa8]
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call NetReallySendMessageToPlayer
            mov dword ptr [ebx], 0
            xor edx, edx
    L004a4f90:
            test edx, edx
            jne L004a4fae
    L004a4f94:
            mov ecx, 0x200
            call NetAllocateMessage
            mov edx, eax
            mov dword ptr [ebx], eax
            mov word ptr [edx + 0x16], 0x18
            mov word ptr [edx + 0x14], 0
    L004a4fae:
            mov ax, word ptr [edx + 0x16]
            mov edi, edx
            mov ecx, eax
            add esi, eax
            and ecx, 0xffff
            mov word ptr [edx + 0x16], si
            add edi, ecx
            inc word ptr [edx + 0x14]
            xor ecx, ecx
            mov esi, ebp
            mov cl, byte ptr [ebp]
            mov eax, dword ptr [esp + 0x18]
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [gThis_net_player_index]
    L004a4fe7:
            mov edx, dword ptr [gNumber_of_net_players]
            inc eax
            add ebx, 0xd4
            cmp eax, edx
            mov dword ptr [esp + 0x18], eax
            jl L004a4f21
            mov ebx, dword ptr [esp + 0x10]
    L004a5004:
            mov dword ptr [gINT_00659d34], 0xffffffff
    L004a500e:
            mov ecx, dword ptr [ebx + 0x10]
            call RemoveNetPlayer
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004a5037
            lea eax, [esp + 0x20]
            xor edx, edx
            push eax
            push -4
            push 0xbb8
            mov ecx, 4
            call NewTextHeadupSlot
    L004a5037:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            add ebx, 0xd4
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], ebx
            jl L004a4de7
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x110
            ret
    L004a5063:
            mov eax, dword ptr [gINT_0068d968]
            test eax, eax
            jne L004a50a4
            mov eax, dword ptr [gNumber_of_net_players]
            test eax, eax
            je L004a50a4
            mov eax, dword ptr [gNet_players+0x14]
            test eax, eax
            je L004a50a4
            sub ecx, eax
            cmp ecx, 0xea60
            jl L004a50a4
            xor edx, edx
            mov ecx, 0x5b
            mov dword ptr [gINT_0068d968], 1
            call NetFullScreenMessage
            mov dword ptr [gProgram_state+0xa4], esi
    L004a50a4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x110
            ret
    L004a50af:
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
            test edx, edx
            jle L004a5126
            mov ecx, offset gNet_players+0x24
    L004a50e1:
            cmp dword ptr [ecx], esi
            je L004a50fd
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a50e1
            mov ebx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ebp, eax
            jmp L004a4ed6
    L004a50fd:
            lea ecx, [eax + eax*2]
            mov edx, ebx
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea ecx, [ecx*4 + gNet_players]
            call NetGetToPlayerContentsSize
            mov byte ptr [eax], bl
            mov ebx, dword ptr [esp + 0x10]
            mov byte ptr [eax + 1], 0xd
            mov ebp, eax
            jmp L004a4ed6
    L004a5126:
            mov ebx, dword ptr [esp + 0x10]
            xor eax, eax
            mov ebp, eax
            jmp L004a4ed6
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
