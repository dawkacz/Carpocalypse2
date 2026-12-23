/* Original assembly of NetPlayersChanged. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049e450
void C2_NAKED C2_HOOK_FASTCALL NetPlayersChanged(int pPlayer_count, tNet_game_player_info* pPlayers) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gCurrent_net_game]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [gNet_service_disable], 1
            mov ecx, dword ptr [eax + 0x74]
            cmp ecx, 7
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], edi
            jne L0049e492
            mov eax, dword ptr [gIt_or_fox]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, dword ptr [ecx*4 + gNet_players+0x24]
            mov dword ptr [esp + 0x18], eax
    L0049e492:
            xor ebp, ebp
            test edi, edi
            jle L0049e660
            mov ebx, offset gCurrent_race+0xcec
            lea esi, [edx + 0x64]
    L0049e4a4:
            mov eax, dword ptr [gNumber_of_net_players]
            xor ecx, ecx
            test eax, eax
            mov edx, 1
            jle L0049e540
            mov edi, dword ptr [esi - 0x40]
            mov eax, offset gNet_players+0x24
    L0049e4c0:
            cmp edi, dword ptr [eax]
            je L0049e4d4
            inc ecx
            add eax, 0xd4
            cmp ecx, dword ptr [gNumber_of_net_players]
            jl L0049e4c0
            jmp L0049e53c
    L0049e4d4:
            lea eax, [ecx + ecx*2]
            xor edx, edx
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ecx
            shl eax, 2
            mov ecx, dword ptr [eax + gNet_players+0x1c]
            mov dword ptr [esi - 0x48], ecx
            mov ecx, dword ptr [eax + gNet_players+0x48]
            mov dword ptr [esi - 0x1c], ecx
            mov ecx, dword ptr [eax + gNet_players+0x4c]
            mov dword ptr [esi - 0x18], ecx
            mov ecx, dword ptr [eax + gNet_players+0x64]
            mov dword ptr [esi], ecx
            mov ecx, dword ptr [eax + gNet_players+0x68]
            mov dword ptr [esi + 4], ecx
            mov ecx, dword ptr [eax + gNet_players+0x6c]
            mov dword ptr [esi + 8], ecx
            mov ecx, dword ptr [eax + gNet_players+0x70]
            mov dword ptr [esi + 0xc], ecx
            mov ecx, dword ptr [eax + gNet_players+0x58]
            mov dword ptr [esi - 0xc], ecx
            mov ecx, dword ptr [eax + gNet_players+0x8c]
            mov dword ptr [esi + 0x28], ecx
            mov eax, dword ptr [eax + gNet_players+0xc8]
            mov dword ptr [esi + 0x64], eax
    L0049e53c:
            mov edi, dword ptr [esp + 0x10]
    L0049e540:
            test edx, edx
            je L0049e64e
            mov ecx, dword ptr [esi - 0x40]
            mov eax, dword ptr [gLocal_net_ID]
            cmp ecx, eax
            jne L0049e5a0
            mov eax, dword ptr [esi - 0x18]
            lea edx, [esi - 0x3c]
            push offset gNet_cars_storage_space
            push edx
            lea ecx, [eax*8]
            push eax
            sub ecx, eax
            mov eax, dword ptr [gOpponents]
            shl ecx, 6
            push offset gProgram_state+0xac
            mov edx, 8
            lea ecx, [ecx + eax + 0x50]
            call LoadCar
            mov dword ptr [esi + 0x64], offset gProgram_state+0xac
            mov eax, dword ptr [esi - 0x1c]
            cmp eax, 6
            jge L0049e5fb
            mov dword ptr [gProgram_state+0xb0], 1
            jmp L0049e5fb
    L0049e5a0:
            push 0xb6
            push 0x1964
            call BrMemAllocate
            mov ecx, dword ptr [esi - 0x18]
            add esp, 8
            lea edx, [esi - 0x3c]
            mov dword ptr [esi + 0x64], eax
            push offset gNet_cars_storage_space
            push edx
            push ecx
            push eax
            lea eax, [ecx*8]
            mov edx, 7
            sub eax, ecx
            mov ecx, dword ptr [gOpponents]
            shl eax, 6
            lea ecx, [eax + ecx + 0x50]
            call LoadCar
            mov ecx, dword ptr [esi + 0x64]
            call InitialiseCar
            cmp dword ptr [esi - 0x1c], 6
            jge L0049e5fb
            mov edx, dword ptr [esi + 0x64]
            mov dword ptr [edx + 4], 1
    L0049e5fb:
            push 2
            call GetCarTexturingLevel
            mov edx, eax
            mov ecx, offset gNet_cars_storage_space
            call SetCarStorageTexturingLevel
            mov edx, 0x63
            xor ecx, ecx
            mov dword ptr [ebx - 8], 0xffffffff
            call IRandomBetween
            mov dword ptr [ebx], eax
            mov eax, dword ptr [esi + 0x64]
            mov dword ptr [ebx + 4], eax
            mov dword ptr [ebx - 4], ebp
            mov dword ptr [esi - 8], ebp
            mov eax, dword ptr [gNet_mode]
            cmp eax, 2
            mov dword ptr [gCurrent_race+0x90], edi
            jne L0049e64e
            mov ecx, dword ptr [esp + 0x14]
            mov edx, edi
            push ecx
            mov ecx, dword ptr [esi - 0x40]
            call AddPlayerToShapeStatusLists
    L0049e64e:
            inc ebp
            add ebx, 0x10
            add esi, 0xd4
            cmp ebp, edi
            jl L0049e4a4
    L0049e660:
            mov eax, dword ptr [gNumber_of_net_players]
            xor ebx, ebx
            test eax, eax
            jle L0049e87c
    L0049e66f:
            xor esi, esi
            xor ecx, ecx
            test edi, edi
            jle L0049e6a4
            lea eax, [ebx + ebx*2]
            lea edx, [eax + eax*8]
            mov eax, dword ptr [esp + 0x14]
            shl edx, 1
            sub edx, ebx
            add eax, 0x24
            mov edx, dword ptr [edx*4 + gNet_players+0x24]
    L0049e68f:
            cmp edx, dword ptr [eax]
            je L0049e69f
            inc ecx
            add eax, 0xd4
            cmp ecx, edi
            jl L0049e68f
            jmp L0049e6a4
    L0049e69f:
            mov esi, 1
    L0049e6a4:
            test esi, esi
            jne L0049e86e
            mov eax, dword ptr [gNumber_of_net_players]
            xor edx, edx
            test eax, eax
            jle L0049e71f
            mov eax, offset gCurrent_race+0xce8
    L0049e6bc:
            cmp dword ptr [eax], ebx
            je L0049e6d0
            mov ecx, dword ptr [gNumber_of_net_players]
            inc edx
            add eax, 0x10
            cmp edx, ecx
            jl L0049e6bc
            jmp L0049e71f
    L0049e6d0:
            mov ecx, dword ptr [gNumber_of_net_players]
            mov eax, edx
            sub ecx, edx
            shl eax, 4
            dec ecx
            shl ecx, 4
            lea esi, [eax + gCurrent_race+0xcf4]
            lea edi, [eax + gCurrent_race+0xce4]
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x10]
            and ecx, 3
            test eax, eax
            rep movsb
            jle L0049e71f
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x10]
            lea eax, [ecx + 0x5c]
    L0049e70e:
            mov ecx, dword ptr [eax]
            cmp ecx, edx
            jle L0049e717
            dec ecx
            mov dword ptr [eax], ecx
    L0049e717:
            add eax, 0xd4
            dec esi
            jne L0049e70e
    L0049e71f:
            lea eax, [ebx + ebx*2]
            xor ebp, ebp
            lea edi, [eax + eax*8]
            shl edi, 1
            sub edi, ebx
            shl edi, 2
            mov esi, dword ptr [edi + gNet_players+0xc8]
            cmp esi, ebp
            je L0049e7d3
            mov eax, dword ptr [gNumber_of_net_players]
            xor edx, edx
            cmp eax, ebp
            jle L0049e7a8
            mov ecx, offset gNet_players+0xc8
    L0049e74c:
            mov eax, dword ptr [ecx]
            cmp eax, ebp
            je L0049e798
            cmp dword ptr [eax + 0x1560], esi
            jne L0049e760
            mov dword ptr [eax + 0x1560], ebp
    L0049e760:
            cmp dword ptr [eax + 0x1564], esi
            jne L0049e76e
            mov dword ptr [eax + 0x1564], ebp
    L0049e76e:
            cmp dword ptr [eax + 0xc8], esi
            jne L0049e77c
            mov dword ptr [eax + 0xc8], ebp
    L0049e77c:
            cmp dword ptr [eax + 0x13ec], esi
            jne L0049e78a
            mov dword ptr [eax + 0x13ec], ebp
    L0049e78a:
            cmp dword ptr [eax + 0x13f0], esi
            jne L0049e798
            mov dword ptr [eax + 0x13f0], ebp
    L0049e798:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edx
            add ecx, 0xd4
            cmp edx, eax
            jl L0049e74c
    L0049e7a8:
            mov ecx, esi
            call RemoveFromCloakingList
            mov ecx, dword ptr [esi + 8]
            call PHILRemoveObject
            mov ecx, esi
            call RemoveCarsOilSlicks
            mov ecx, esi
            call RemoveExplosions
            mov ecx, esi
            call FUN_004ddde0
            mov ecx, esi
            call RemoveRepulseLinksForCar
    L0049e7d3:
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x70]
            cmp eax, 2
            je L0049e7e6
            cmp eax, 1
            jne L0049e80e
    L0049e7e6:
            mov eax, dword ptr [edi + gNet_players+0x4c]
            cmp eax, ebp
            jl L0049e7fa
            lea eax, [eax + eax*4]
            mov dword ptr [eax*4 + gCar_details], ebp
    L0049e7fa:
            mov eax, dword ptr [edi + gNet_players+0x8c]
            cmp eax, ebp
            jl L0049e80e
            lea ecx, [eax + eax*4]
            mov dword ptr [ecx*4 + gCar_details], ebp
    L0049e80e:
            mov ecx, ebx
            call DisposeCarN
            cmp dword ptr [gInitialised_grid], ebp
            je L0049e845
            mov edx, dword ptr [esp + 0x10]
            xor ebx, ebx
            cmp edx, ebp
            jle L0049e849
            mov eax, dword ptr [esp + 0x14]
            add eax, 0x5c
    L0049e82e:
            mov ecx, dword ptr [eax]
            add eax, 0xd4
            shl ecx, 4
            mov dword ptr [ecx + gCurrent_race+0xce8], ebx
            inc ebx
            cmp ebx, edx
            jl L0049e82e
            jmp L0049e849
    L0049e845:
            mov edx, dword ptr [esp + 0x10]
    L0049e849:
            cmp dword ptr [gNet_mode], 2
            jne L0049e86a
            mov ecx, dword ptr [esp + 0x14]
            lea eax, [ebx + ebx*2]
            push ecx
            lea eax, [eax + eax*8]
            shl eax, 1
            sub eax, ebx
            mov ecx, dword ptr [ecx + eax*4 + 0x24]
            call RemovePlayerFromShapeStatusLists
    L0049e86a:
            mov edi, dword ptr [esp + 0x10]
    L0049e86e:
            mov eax, dword ptr [gNumber_of_net_players]
            inc ebx
            cmp ebx, eax
            jl L0049e66f
    L0049e87c:
            lea eax, [edi + edi*2]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [gNumber_of_net_players], edi
            lea ecx, [eax + eax*8]
            mov eax, dword ptr [esp + 0x10]
            shl ecx, 1
            sub ecx, edi
            mov edi, offset gNet_players
            shl ecx, 2
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            xor esi, esi
            test eax, eax
            jle L0049e8cc
            mov edi, offset gNet_players+0x14
    L0049e8b5:
            call PDGetTotalTime
            mov dword ptr [edi], eax
            mov eax, dword ptr [gNumber_of_net_players]
            inc esi
            add edi, 0xd4
            cmp esi, eax
            jl L0049e8b5
    L0049e8cc:
            call ForceRebuildActiveCarList
            mov eax, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [eax + 0x74]
            cmp eax, 7
            jne L0049e937
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            mov dword ptr [gIt_or_fox], 0xffffffff
            jle L0049e941
            mov ecx, offset gNet_players+0x24
    L0049e8f9:
            mov esi, dword ptr [esp + 0x18]
            mov edi, dword ptr [ecx]
            cmp esi, edi
            je L0049e920
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L0049e8f9
            mov dword ptr [gNet_service_disable], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L0049e920:
            mov dword ptr [gIt_or_fox], eax
            mov dword ptr [gNet_service_disable], 0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret
    L0049e937:
            cmp eax, 6
            jne L0049e941
            call CheckForVampireWinner
    L0049e941:
            pop edi
            pop esi
            pop ebp
            mov dword ptr [gNet_service_disable], 0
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
            nop
            nop
            nop
            jmp PDNetInitClient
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
