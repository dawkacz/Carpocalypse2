/* Original assembly of ViewNetPlayer. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040e430
void C2_NAKED C2_HOOK_FASTCALL ViewNetPlayer(void) {
    __asm {
            mov eax, dword ptr [gOpponent_viewing_mode]
            push esi
            test eax, eax
            push edi
            je L0040e528
            mov eax, dword ptr [gNet_player_to_view_index]
            mov ecx, dword ptr [gNumber_of_net_players]
            inc eax
            cmp eax, ecx
            mov dword ptr [gNet_player_to_view_index], eax
            jl L0040e45c
            or eax, 0xffffffff
            mov dword ptr [gNet_player_to_view_index], eax
    L0040e45c:
            test eax, eax
            jge L0040e484
            mov eax, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [gNet_players+0x94]
            mov esi, dword ptr [gNet_players+0xc8]
            cmp dword ptr [eax + 0x74], 7
            jne L0040e497
            mov eax, dword ptr [gIt_or_fox]
            test eax, eax
            jl L0040e497
            cmp eax, ecx
            jge L0040e497
    L0040e484:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov esi, dword ptr [ecx*4 + gNet_players+0xc8]
            jmp L0040e4b7
    L0040e497:
            cmp ecx, 1
            jle L0040e4b7
            mov eax, offset gNet_players+0x168
            lea edi, [ecx - 1]
    L0040e4a4:
            mov ecx, dword ptr [eax]
            cmp ecx, edx
            jge L0040e4af
            mov esi, dword ptr [eax + 0x34]
            mov edx, ecx
    L0040e4af:
            add eax, 0xd4
            dec edi
            jne L0040e4a4
    L0040e4b7:
            mov ecx, esi
            call NetPlayerFromCar
            mov ecx, dword ptr [gNet_mode]
            cmp ecx, 2
            jne L0040e4f0
            mov dword ptr [gCar_to_view], esi
            mov word ptr [gCamera_yaw], 0
            call InitialiseExternalCamera
            mov ecx, dword ptr [gCar_to_view]
            mov edx, 0xc8
            call PositionExternalCamera
            pop edi
            pop esi
            ret
    L0040e4f0:
            cmp ecx, 3
            jne L0040e528
            mov eax, dword ptr [eax + 0x24]
            mov ecx, dword ptr [gCar_to_view_id]
            cmp ecx, eax
            je L0040e528
            xor edx, edx
            mov cl, 0x2f
            mov dword ptr [gCar_to_view_id], eax
            call NetBuildGuaranteedMessage
            mov edx, dword ptr [gCar_to_view_id]
            mov dword ptr [eax + 0x1c], edx
            mov ecx, dword ptr [gCurrent_net_game]
            push 0
            mov edx, eax
            call NetGuaranteedSendMessageToHost
    L0040e528:
            pop edi
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
