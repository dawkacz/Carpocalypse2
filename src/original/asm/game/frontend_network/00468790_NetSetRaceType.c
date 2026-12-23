/* Original assembly of NetSetRaceType. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00468790
int C2_NAKED C2_HOOK_FASTCALL NetSetRaceType(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 8
            push ebx
            mov ebx, ecx
            mov ecx, dword ptr [gFrontend_selected_item_index]
            push ebp
            mov eax, dword ptr [ebx + 0x87a0]
            push esi
            mov esi, dword ptr [ebx + 0x87a4]
            add ecx, -3
            sub eax, esi
            cmp ecx, 3
            push edi
            ja L004687c7
            jmp dword ptr [ecx*4 + 0x468a3c]
            inc eax
            jmp L004687c7
            add eax, 2
            jmp L004687c7
            add eax, 3
    L004687c7:
            cmp eax, 2
            jl L004687cd
            inc eax
    L004687cd:
            mov esi, 1
            mov dword ptr [gFrontend_game_type], eax
            mov dword ptr [ebx + 0x1830], esi
            mov dword ptr [ebx + 0x2850], 0xffffffff
            mov edx, dword ptr [gFrontend_game_type]
            mov dword ptr [gNet_last_game_type], edx
            call SaveOptions
            mov eax, dword ptr [gNet_settings]
            mov ecx, dword ptr [gFrontend_game_type]
            mov edx, dword ptr [gNet_settings+0x4]
            mov dword ptr [gFrontend_net_options], eax
            mov eax, dword ptr [gNet_settings+0x8]
            mov dword ptr [gFrontend_net_options+0x4], edx
            mov edx, dword ptr [gNet_settings+0xc]
            mov dword ptr [gFrontend_net_options+0x8], eax
            lea eax, [ecx + ecx*2]
            mov dword ptr [gFrontend_net_options+0xc], edx
            shl eax, 4
            mov edx, dword ptr [eax + gNet_settings+0x40]
            mov dword ptr [gFrontend_net_options+0x10], edx
            mov edx, dword ptr [gNet_settings+0x14]
            mov dword ptr [gFrontend_net_options+0x14], edx
            mov edx, dword ptr [eax + gNet_settings+0x48]
            test edx, edx
            jne L00468867
            mov edx, dword ptr [ecx*4 + gNet_grid_starts+0x4]
            mov dword ptr [gFrontend_net_options+0x18], 0
            test edx, edx
            je L0046886d
    L00468867:
            mov dword ptr [gFrontend_net_options+0x18], esi
    L0046886d:
            mov ecx, dword ptr [eax + gNet_settings+0x50]
            mov edx, dword ptr [eax + gNet_settings+0x54]
            mov eax, dword ptr [eax + gNet_settings+0x4c]
            mov dword ptr [gFrontend_net_options+0x20], ecx
            mov ecx, dword ptr [gNet_settings+0x2c]
            mov dword ptr [gFrontend_net_options+0x24], edx
            mov edx, dword ptr [gNet_settings+0x28]
            mov dword ptr [gFrontend_net_options+0x2c], ecx
            or ecx, 0xffffffff
            mov dword ptr [gFrontend_net_options+0x28], edx
            mov dword ptr [gFrontend_net_options+0x1c], eax
            call PickNetRace
            mov ecx, dword ptr [gFrontend_game_type]
            mov edx, offset gNumber_of_races
            push ecx
            mov ecx, offset gRace_list
            mov dword ptr [gRace_index], eax
            call LoadRaces
            mov edx, dword ptr [gFrontend_game_type]
            lea esi, [ebx + 0x29d9]
            lea ecx, [edx + 0xc2]
            call GetMiscString
            push eax
            push 0x59101c
            push esi
            call sprintf
            add esp, 0xc
            mov dl, 0x52
            mov ecx, esi
            push 0xd
            call MungeMetaCharactersChar
            mov eax, dword ptr [ebx + 0x87d8]
            mov edi, dword ptr [ebx + 0x87d0]
            mov dword ptr [ebx + 0x87d4], eax
            mov ecx, dword ptr [gNumber_of_races]
            mov edx, eax
            mov dword ptr [ebx + 0x87cc], ecx
            add eax, edi
            xor ecx, ecx
            cmp edx, eax
            jge L00468993
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea eax, [eax + eax*2]
            lea eax, [edx + eax*2]
            lea eax, [ebx + eax*8 + 0x189]
            mov dword ptr [esp + 0x10], eax
            lea eax, [ecx + ecx*8]
            shl eax, 4
            add eax, ecx
            lea ebp, [eax*4 + gRace_list]
    L0046894b:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            add ebp, 0x244
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            inc edx
            rep movsb
            mov ecx, dword ptr [ebx + 0x87d0]
            mov esi, dword ptr [ebx + 0x87d8]
            mov edi, dword ptr [esp + 0x10]
            add ecx, esi
            add edi, 0x158
            cmp edx, ecx
            mov dword ptr [esp + 0x10], edi
            jl L0046894b
    L00468993:
            mov ecx, dword ptr [ebx + 0x87a4]
            mov eax, dword ptr [ebx + 0x87a0]
            mov esi, dword ptr [ebx + 0x879c]
            sub eax, ecx
            mov ebp, ecx
            add ecx, esi
            cmp ebp, ecx
            mov dword ptr [esp + 0x10], eax
            jge L00468a28
            mov ecx, ebp
            shl ecx, 3
            sub ecx, ebp
            lea edx, [ecx + ecx*2]
            lea ecx, [ebp + edx*2]
            lea edx, [ebx + ecx*8 + 0x189]
            mov dword ptr [esp + 0x14], edx
            jmp L004689d2
    L004689ce:
            mov eax, dword ptr [esp + 0x10]
    L004689d2:
            cmp eax, 2
            jl L004689d8
            inc eax
    L004689d8:
            lea ecx, [eax + 0x3b]
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            mov eax, dword ptr [esp + 0x14]
            not ecx
            sub edi, ecx
            mov edx, ecx
            mov esi, edi
            mov edi, eax
            add eax, 0x158
            shr ecx, 2
            rep movsd
            mov ecx, edx
            mov dword ptr [esp + 0x14], eax
            and ecx, 3
            rep movsb
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ebx + 0x879c]
            mov edx, dword ptr [ebx + 0x87a4]
            inc ecx
            inc ebp
            add eax, edx
            cmp ebp, eax
            mov dword ptr [esp + 0x10], ecx
            jl L004689ce
    L00468a28:
            mov ecx, ebx
            call FuckWithWidths
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
            lea ecx, [ecx]
            _emit 0xc7
            _emit 0x87
            _emit 0x46
            _emit 0x00
            _emit 0xbc
            _emit 0x87
            _emit 0x46
            _emit 0x00
            _emit 0xbf
            _emit 0x87
            _emit 0x46
            _emit 0x00
            _emit 0xc4
            _emit 0x87
            _emit 0x46
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
