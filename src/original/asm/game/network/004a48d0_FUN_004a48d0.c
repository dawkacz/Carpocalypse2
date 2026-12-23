/* Original assembly of FUN_004a48d0. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a48d0
void C2_NAKED C2_HOOK_FASTCALL FUN_004a48d0(void* pPayload, void* pMessage) {
    __asm {
            mov eax, dword ptr [gCurrent_net_game]
            push ebx
            push esi
            push edi
            test eax, eax
            mov ebx, ecx
            je L004a4a3b
            mov eax, dword ptr [gINT_0068d964]
            mov ecx, dword ptr [gINT_00690c30]
            mov esi, 1
    L004a48f2:
            mov edi, dword ptr [ebx + 4]
            test edi, edi
            jle L004a4942
            cmp eax, dword ptr [ebx + 0xc]
            jg L004a4a3b
            test ecx, ecx
            jne L004a4933
            mov eax, dword ptr [edx + 0x10]
            mov dword ptr [gINT_0068d974], eax
            mov eax, offset gReceived_net_player_list+0x4c
    L004a4913:
            mov dword ptr [eax], 0xffffffff
            add eax, 0xd4
            cmp eax, offset gPTR_00690c7c
            jl L004a4913
            mov dword ptr [gINT_00690c30], esi
            mov eax, dword ptr [ebx + 0xc]
            mov dword ptr [gINT_0068d964], eax
    L004a4933:
            cmp eax, dword ptr [ebx + 0xc]
            jge L004a495d
            xor ecx, ecx
            mov dword ptr [gINT_00690c30], ecx
            jmp L004a48f2
    L004a4942:
            mov dword ptr [gINT_0068d988], esi
            mov eax, dword ptr [ebx + 4]
            test eax, eax
            jge L004a4a3b
            mov dword ptr [gINT_00690234], esi
            pop edi
            pop esi
            pop ebx
            ret
    L004a495d:
            mov eax, dword ptr [ebx + 8]
            lea esi, [ebx + 0x10]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            xor eax, eax
            lea edi, [ecx*4 + gReceived_net_player_list]
            mov ecx, 0x35
            rep movsd
            mov edx, dword ptr [ebx + 4]
            test edx, edx
            jle L004a499d
            mov ecx, offset gReceived_net_player_list+0x4c
    L004a4989:
            cmp dword ptr [ecx], 0
            jl L004a4a3b
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a4989
    L004a499d:
            mov dword ptr [gINT_00690c30], 0
            mov ecx, dword ptr [ebx + 4]
            mov edx, offset gReceived_net_player_list
            call NetPlayersChanged
            mov edx, dword ptr [gNumber_of_net_players]
            or edi, 0xffffffff
            xor eax, eax
            mov dword ptr [gThis_net_player_index], edi
            test edx, edx
            jle L004a49ed
            mov esi, dword ptr [gLocal_net_ID]
            mov ecx, offset gNet_players+0x24
    L004a49d4:
            cmp dword ptr [ecx], esi
            je L004a49e5
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a49d4
            jmp L004a49ed
    L004a49e5:
            mov edi, eax
            mov dword ptr [gThis_net_player_index], edi
    L004a49ed:
            test edi, edi
            jge L004a49fb
            push 0x69
            call FatalError
            add esp, 4
    L004a49fb:
            call PDGetTotalTime
            mov edx, dword ptr [gNumber_of_net_players]
            mov dword ptr [gNet_players+0x14], eax
            mov eax, dword ptr [gStart_race_sent]
            mov dword ptr [gCurrent_race+0x90], edx
            test eax, eax
            je L004a4a3b
            xor eax, eax
            test edx, edx
            jle L004a4a3b
            mov ecx, offset gNet_players+0x5c
    L004a4a25:
            mov esi, dword ptr [ecx]
            add ecx, 0xd4
            shl esi, 4
            mov dword ptr [esi + gCurrent_race+0xce8], eax
            inc eax
            cmp eax, edx
            jl L004a4a25
    L004a4a3b:
            pop edi
            pop esi
            pop ebx
            ret
            nop
    }
}
