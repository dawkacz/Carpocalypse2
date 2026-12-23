/* Original assembly of NetHostGame. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049e210
C2_NAKED tNet_game_details* C2_HOOK_FASTCALL NetHostGame(tNet_game_type pNet_type, tNet_game_options* pOptions, int pRace_index, const char* pHost_name, int pCar_index) {
    __asm {
            sub esp, 0xe0
            push ebx
            push ebp
            push esi
            push edi
            push 0xb5
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x14], ecx
            push 0x78
            call BrMemAllocate
            mov edi, dword ptr [esp + 0x100]
            mov ebp, eax
            xor ebx, ebx
            add esp, 8
            cmp byte ptr [edi], bl
            jne L0049e253
            push offset gMatchString_0065a2ac
            push 0x59101c
            push edi
            call sprintf
            add esp, 0xc
    L0049e253:
            lea eax, [esp + 0x14]
            mov edx, edi
            push eax
            mov ecx, ebp
            mov dword ptr [gNet_service_disable], 1
            call PDNetHostGame
            test eax, eax
            je L0049e376
            or ecx, 0xffffffff
            xor eax, eax
            mov dword ptr [gCurrent_net_game], ebp
            mov dword ptr [gSynch_race_start], ebx
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebp + 0xe]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            mov ecx, ebp
            _emit 0xe8
        _emit 0x8a
        _emit 0xbe
        _emit 0x07
        _emit 0x00
            mov esi, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0xf4]
            mov dword ptr [ebp + 0x30], eax
            mov eax, 1
            lea edi, [ebp + 0x44]
            mov ecx, 0xc
            mov dword ptr [ebp + 0x34], eax
            push eax
            rep movsd
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [ebp + 0x40], ebx
            mov dword ptr [ebp + 0x74], ecx
            mov dword ptr [ebp + 0x38], edx
            mov edx, dword ptr [esp + 0x100]
            mov dword ptr [ebp + 0x3c], eax
            mov dword ptr [gINT_00690c30], ebx
            mov dword ptr [gINT_0068d968], ebx
            mov dword ptr [gNumber_of_net_players], ebx
            mov dword ptr [gThis_net_player_index], ebx
            mov ecx, dword ptr [ebp + 0x30]
            push edx
            mov dword ptr [gLocal_net_ID], ecx
            lea edx, [esp + 0x24]
            mov ecx, ebp
            call FillInThisPlayer
            lea ecx, [esp + 0x1c]
            mov edx, dword ptr [esp + 0x14]
            call PDNetSetPlayerSystemInfo
            lea edx, [esp + 0x1c]
            mov ecx, 1
            call NetPlayersChanged
            mov esi, offset gNet_players+0x48
    L0049e32b:
            call PDGetTotalTime
            mov dword ptr [esi - 0x34], eax
            mov dword ptr [esi], 2
            add esi, 0xd4
            cmp esi, offset gViewable_car_list+0x18
            jl L0049e32b
            mov eax, dword ptr [gNet_players+0xc8]
            mov dword ptr [gNet_mode], 2
            mov ecx, dword ptr [eax + 0x18d4]
            call InitNetworkShapesStuff
            mov dword ptr [gDont_allow_joiners], ebx
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xe0
            ret 0xc
    L0049e376:
            cmp ebp, ebx
            je L0049e383
            push ebp
            call BrMemFree
            add esp, 4
    L0049e383:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0xe0
            ret 0xc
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
