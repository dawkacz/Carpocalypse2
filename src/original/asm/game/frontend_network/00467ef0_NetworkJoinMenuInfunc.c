/* Original assembly of NetworkJoinMenuInfunc. frontend_network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00467ef0
int C2_NAKED C2_HOOK_FASTCALL NetworkJoinMenuInfunc(tFrontend_spec* pFrontend) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            mov ebp, ecx
            xor ebx, ebx
            push esi
            push edi
            cmp dword ptr [ebp + 0xad1c], ebx
            jne L00467f08
            call LoadMenuSettings
    L00467f08:
            cmp dword ptr [gValid_stashed_save_game], ebx
            jne L00467f1a
            mov ecx, offset gStashed_save_game
            call MakeSavedGame
    L00467f1a:
            mov dword ptr [gValid_stashed_save_game], 1
            mov byte ptr [ebp + 0x29d9], 0
            mov ecx, dword ptr [gFrontend_game_type]
            mov edx, offset gFrontend_net_options
            call SetOptions
            mov edx, dword ptr [gFrontend_net_options+0x28]
            or ecx, 0xffffffff
            call PickNetRace
            mov dword ptr [gRace_index], eax
            mov eax, dword ptr [gFrontend_game_type]
            push eax
            mov edx, offset gNumber_of_races
            mov ecx, offset gRace_list
            call LoadRaces
            mov edi, offset gProgram_state+0x1a10
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [ebp + 0x2479]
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
            mov ecx, ebp
            call FuckWithWidths
            call PDGetTotalTime
            mov dword ptr [gFrontend_time_last_input], eax
            mov ecx, dword ptr [ebp + 0x104]
            xor eax, eax
            cmp ecx, ebx
            jle L00467fd4
            lea ecx, [ebp + 0x15c]
    L00467fae:
            cmp eax, 0x13
            mov dword ptr [ecx], 1
            je L00467fbe
            cmp eax, 0x18
            jne L00467fc3
    L00467fbe:
            mov dword ptr [ecx], ebx
            mov dword ptr [ecx - 4], ebx
    L00467fc3:
            mov edx, dword ptr [ebp + 0x104]
            inc eax
            add ecx, 0x158
            cmp eax, edx
            jl L00467fae
    L00467fd4:
            mov eax, dword ptr [ebp + 0x87d8]
            mov ecx, dword ptr [ebp + 0x87d4]
            mov edi, dword ptr [ebp + 0x87d0]
            sub ecx, eax
            mov edx, eax
            add eax, edi
            cmp edx, eax
            jge L0046805f
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea eax, [eax + eax*2]
            lea eax, [edx + eax*2]
            lea eax, [ebp + eax*8 + 0x189]
            mov dword ptr [esp + 0x10], eax
            lea eax, [ecx + ecx*8]
            shl eax, 4
            add eax, ecx
            lea ebx, [eax*4 + gRace_list]
    L00468017:
            mov edi, ebx
            or ecx, 0xffffffff
            xor eax, eax
            add ebx, 0x244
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
            mov ecx, dword ptr [ebp + 0x87d0]
            mov esi, dword ptr [ebp + 0x87d8]
            mov edi, dword ptr [esp + 0x10]
            add ecx, esi
            add edi, 0x158
            cmp edx, ecx
            mov dword ptr [esp + 0x10], edi
            jl L00468017
    L0046805f:
            mov ecx, dword ptr [ebp + 0x87a4]
            mov eax, dword ptr [ebp + 0x87a0]
            mov esi, dword ptr [ebp + 0x879c]
            sub eax, ecx
            mov ebx, ecx
            add ecx, esi
            cmp ebx, ecx
            mov dword ptr [esp + 0x10], eax
            jge L004680f3
            mov ecx, ebx
            shl ecx, 3
            sub ecx, ebx
            lea edx, [ecx + ecx*2]
            lea ecx, [ebx + edx*2]
            lea edx, [ebp + ecx*8 + 0x189]
            mov dword ptr [esp + 0x14], edx
            jmp L0046809d
    L00468099:
            mov eax, dword ptr [esp + 0x10]
    L0046809d:
            cmp eax, 2
            jl L004680a3
            inc eax
    L004680a3:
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
            mov eax, dword ptr [ebp + 0x879c]
            mov edx, dword ptr [ebp + 0x87a4]
            inc ecx
            inc ebx
            add eax, edx
            cmp ebx, eax
            mov dword ptr [esp + 0x10], ecx
            jl L00468099
    L004680f3:
            mov ecx, ebp
            call FuckWithWidths
            mov dword ptr [gINT_0068703c], 0
            call SetAlwaysTyping
            mov eax, offset gGames_to_join
    L0046810e:
            mov dword ptr [eax], 0
            add eax, 8
            cmp eax, offset gINT_00688748
            jl L0046810e
            mov ecx, offset AddToJoinList
            call NetStartProducingJoinList
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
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
            nop
    }
}
