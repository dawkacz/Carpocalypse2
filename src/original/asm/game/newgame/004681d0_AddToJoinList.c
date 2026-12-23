/* Original assembly of AddToJoinList. newgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004681d0
void C2_NAKED C2_HOOK_FASTCALL AddToJoinList(tNet_game_details* pGame) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x10], ecx
            or ebp, 0xffffffff
            _emit 0xe8
        _emit 0x4f
        _emit 0x6c
        _emit 0x03
        _emit 0x00
            mov ebx, eax
            xor edi, edi
            mov esi, offset gGames_to_join
    L004681ea:
            mov ecx, dword ptr [esi]
            test ecx, ecx
            je L004681f9
            _emit 0xe8
        _emit 0x3b
        _emit 0x6c
        _emit 0x03
        _emit 0x00
            cmp eax, ebx
            je L00468207
    L004681f9:
            add esi, 8
            inc edi
            cmp esi, offset gINT_00688748
            jl L004681ea
            jmp L00468220
    L00468207:
            mov ecx, dword ptr [edi*8 + gGames_to_join]
            call NetDisposeGameDetails
            mov dword ptr [edi*8 + gGames_to_join], 0
            mov ebp, edi
    L00468220:
            test ebp, ebp
            jge L00468243
            xor ecx, ecx
            mov eax, offset gGames_to_join
    L0046822b:
            cmp dword ptr [eax], 0
            je L0046823d
            add eax, 8
            inc ecx
            cmp eax, offset gINT_00688748
            jl L0046822b
            jmp L0046823f
    L0046823d:
            mov ebp, ecx
    L0046823f:
            test ebp, ebp
            jl L0046825a
    L00468243:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [ebp*8 + gGames_to_join], eax
            call PDGetTotalTime
            mov dword ptr [ebp*8 + gGames_to_join+0x4], eax
    L0046825a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    }
}
