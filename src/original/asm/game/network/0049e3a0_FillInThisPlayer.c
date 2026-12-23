/* Original assembly of FillInThisPlayer. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049e3a0
void C2_NAKED C2_HOOK_FASTCALL FillInThisPlayer(tNet_game_details* pGame, tNet_game_player_info* pPlayer, int pCar_index, int pHost) {
    __asm {
            mov eax, dword ptr [esp + 8]
            push ebx
            push ebp
            mov ebx, edx
            push esi
            push edi
            mov ebp, ecx
            mov dword ptr [ebx + 0x20], eax
            _emit 0xe8
        _emit 0x7c
        _emit 0xbd
        _emit 0x07
        _emit 0x00
            mov dword ptr [ebx + 0x24], eax
            mov edi, offset gProgram_state+0x1a10
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            lea edx, [ebx + 0x28]
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            call PDGetTotalTime
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [ebx + 0x10], eax
            xor eax, eax
            mov dword ptr [ebx + 0x4c], ecx
            mov dword ptr [ebx + 0x18], eax
            mov dword ptr [ebx + 0x1c], eax
            mov dword ptr [ebx + 0x70], eax
            mov dword ptr [ebx + 0x58], eax
            mov dword ptr [ebx + 0x74], 1
            mov dword ptr [ebx + 0x7c], eax
            mov dword ptr [ebx + 0x88], eax
            mov dword ptr [ebx + 0x90], eax
            mov dword ptr [ebx + 0x80], eax
            mov dword ptr [ebx + 0x84], eax
            mov dword ptr [ebx + 0xcc], eax
            mov dword ptr [ebx + 0xd0], eax
            mov ebp, dword ptr [ebp + 0x70]
            cmp ebp, 2
            je L0049e434
            cmp ebp, 1
            jne L0049e43e
    L0049e434:
            mov dword ptr [ebx + 0x8c], 0xffffffff
    L0049e43e:
            mov ecx, ebx
            call InitialisePlayerScore
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
            nop
            nop
            nop
            nop
    }
}
