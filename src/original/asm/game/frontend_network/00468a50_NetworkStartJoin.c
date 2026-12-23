/* Original assembly of NetworkStartJoin. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00468a50
int C2_NAKED C2_HOOK_FASTCALL NetworkStartJoin(tFrontend_spec* pFrontend) {
    __asm {
            push ebx
            push ebp
            push esi
            mov ebp, 1
            push edi
            mov dword ptr [gFrontend_net_mode], ebp
            call ClearAlwaysTyping
            mov eax, dword ptr [gLast_graph_sel]
            test eax, eax
            jl L00468d66
            call NetEndJoinList
            mov ebx, dword ptr [gLast_graph_sel]
            xor edi, edi
            mov esi, offset gGames_to_join
    L00468a83:
            cmp edi, ebx
            je L00468a98
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L00468a98
            call NetDisposeGameDetails
            mov dword ptr [esi], 0
    L00468a98:
            add esi, 8
            inc edi
            cmp esi, offset gINT_00688748
            jl L00468a83
            call SaveOptions
            mov eax, dword ptr [gLast_graph_sel]
            mov ecx, dword ptr [gFrontend_net_mode]
            cmp ecx, ebp
            mov eax, dword ptr [eax*8 + gGames_to_join]
            mov dword ptr [gGame_to_join], eax
            jne L00468c60
            xor esi, esi
            cmp eax, esi
            je L00468d41
            push ebp
            push esi
            push ebp
            push 0x64
            mov edx, 0xc8
            mov ecx, offset gMatchString_0065573c
            call SolidPolyFontText
            mov dword ptr [gFrontend_net_car_index], 0xffffffff
    L00468af0:
            mov dword ptr [gNet_join_host_result], esi
            mov eax, offset gCurrent_race+0xcf0
    L00468afb:
            mov dword ptr [eax], esi
            add eax, 0x10
            cmp eax, offset gCurrent_race+0xdb0
            jl L00468afb
            push 0x32
            push 0x7d0
            push 0x7d0
            push 0x32
            push 0x7d0
            mov edx, offset gNet_cars_storage_space
            xor ecx, ecx
            mov dword ptr [gNet_storage_space_initialized], ebp
            call InitialiseStorageSpace
            mov ecx, dword ptr [gFrontend_net_car_index]
            mov edx, offset gProgram_state+0x1a10
            push ecx
            mov ecx, dword ptr [gGame_to_join]
            call NetJoinGame
            cmp eax, esi
            mov dword ptr [gNet_join_host_result], eax
            jne L00468c22
            mov edx, dword ptr [gCurrent_net_game]
            mov ecx, offset gRace_list
            mov eax, dword ptr [edx + 0x74]
            mov edx, offset gNumber_of_races
            push eax
            call LoadRaces
            mov eax, dword ptr [gGame_to_join]
            mov dword ptr [gProgram_state+0x20], ebp
            mov ecx, dword ptr [eax + 0x38]
            call InitGame
            call ReenableNetService
            mov ecx, 0x3a
            call GetMiscString
            mov edx, eax
            or ecx, 0xffffffff
            mov edi, offset gProgram_state+0x1a10
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [gJoined_game_notification], edx
            mov eax, ecx
            mov esi, edi
            shr ecx, 2
            mov edi, offset gFrontend_host_join_buffer
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x58f640
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov ebx, ecx
            mov edi, offset gFrontend_host_join_buffer
            or ecx, 0xffffffff
            repne scasb
            mov ecx, ebx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, ebx
            and ecx, 3
            rep movsb
            mov edi, edx
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edx, ecx
            mov edi, offset gFrontend_host_join_buffer
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov ecx, offset gFrontend_host_join_buffer
            call NetSendHeadupToAllPlayers
            mov eax, ebp
            xor esi, esi
            mov dword ptr [gNet_join_host_result], eax
            jmp L00468c3f
    L00468c22:
            cmp dword ptr [gNet_storage_space_initialized], esi
            je L00468c39
            mov ecx, offset gNet_cars_storage_space
            call DisposeStorageSpace
            mov eax, dword ptr [gNet_join_host_result]
    L00468c39:
            mov dword ptr [gNet_storage_space_initialized], esi
    L00468c3f:
            cmp eax, -4
            je L00468af0
            cmp eax, esi
            jg L00468d0b
            mov ecx, dword ptr [gGame_to_join]
            call NetDisposeGameDetails
            jmp L00468d41
    L00468c60:
            mov eax, dword ptr [gProgram_state+0x78]
            mov ecx, dword ptr [gCurrent_net_game]
            push ebp
            push offset gFrontend_net_car_index
            mov edx, offset gFrontend_net_options
            mov dword ptr [gFrontend_net_car_index], 0xffffffff
            mov dword ptr [gRace_index], eax
            call ChooseNetCar
            test eax, eax
            je L00468d3f
            mov eax, offset gCurrent_race+0xcf0
    L00468c97:
            mov dword ptr [eax], 0
            add eax, 0x10
            cmp eax, offset gCurrent_race+0xdb0
            jl L00468c97
            push 0x32
            push 0x7d0
            push 0x7d0
            push 0x32
            push 0x7d0
            mov edx, offset gNet_cars_storage_space
            xor ecx, ecx
            mov dword ptr [gNet_storage_space_initialized], ebp
            call InitialiseStorageSpace
            mov ecx, dword ptr [gFrontend_net_car_index]
            mov edx, dword ptr [gRace_index]
            push ecx
            mov ecx, dword ptr [gFrontend_game_type]
            push offset gProgram_state+0x1a10
            push edx
            mov edx, offset gFrontend_net_options
            call NetHostGame
            test eax, eax
            je L00468d12
            mov eax, dword ptr [gCurrent_net_game]
            mov dword ptr [gProgram_state+0x20], ebp
            mov ecx, dword ptr [eax + 0x38]
            call InitGame
            call ReenableNetService
    L00468d0b:
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00468d12:
            mov eax, dword ptr [gNet_storage_space_initialized]
            test eax, eax
            je L00468d25
            mov ecx, offset gNet_cars_storage_space
            call DisposeStorageSpace
    L00468d25:
            mov dword ptr [gNet_storage_space_initialized], 0
            call ReenableNetService
            mov ecx, dword ptr [gCurrent_net_game]
            call NetLeaveGame
    L00468d3f:
            xor esi, esi
    L00468d41:
            mov eax, offset gGames_to_join
    L00468d46:
            mov dword ptr [eax], esi
            add eax, 8
            cmp eax, offset gINT_00688748
            jl L00468d46
            mov ecx, offset AddToJoinList
            mov dword ptr [gLast_graph_sel], 0xffffffff
            call NetStartProducingJoinList
    L00468d66:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret
            nop
            nop
            nop
    }
}
