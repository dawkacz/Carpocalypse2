/* Original assembly of FUN_0049b7e0. netgame.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049b7e0
void C2_NAKED C2_HOOK_FASTCALL FUN_0049b7e0(tU32 pPlayer_id) {
    __asm {
            mov eax, dword ptr [gCurrent_net_game]
            push ebx
            push esi
            push edi
            mov eax, dword ptr [eax + 0x74]
            mov ebx, ecx
            sub eax, 2
            je L0049b8bb
            sub eax, 4
            je L0049b879
            dec eax
            jne L0049b8c1
            mov eax, dword ptr [gIt_or_fox]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            cmp dword ptr [ecx*4 + gNet_players+0x24], ebx
            je L0049b8c1
            mov eax, dword ptr [gNumber_of_net_players]
            xor esi, esi
            test eax, eax
            jle L0049b845
            mov edi, offset gNet_players+0xc8
    L0049b82e:
            mov ecx, dword ptr [edi]
            call StopCarBeingIt
            mov eax, dword ptr [gNumber_of_net_players]
            inc esi
            add edi, 0xd4
            cmp esi, eax
            jl L0049b82e
    L0049b845:
            xor esi, esi
            test eax, eax
            jle L0049b8c1
            mov edi, offset gNet_players+0xc8
    L0049b850:
            cmp dword ptr [edi - 0xa4], ebx
            jne L0049b86a
            mov ecx, dword ptr [edi]
            call DisposeKevStuffCar
            mov eax, dword ptr [gNumber_of_net_players]
            mov dword ptr [gIt_or_fox], esi
    L0049b86a:
            inc esi
            add edi, 0xd4
            cmp esi, eax
            jl L0049b850
            pop edi
            pop esi
            pop ebx
            ret
    L0049b879:
            mov eax, dword ptr [gNumber_of_net_players]
            xor esi, esi
            test eax, eax
            jle L0049b8c1
            mov edi, offset gNet_players
    L0049b889:
            mov eax, dword ptr [edi + 0x80]
            test eax, eax
            jne L0049b8a7
            mov edx, 1
            mov ecx, esi
            shl edx, cl
            test edx, ebx
            je L0049b8a7
            mov ecx, edi
            call PlayerIsInfected
    L0049b8a7:
            mov eax, dword ptr [gNumber_of_net_players]
            inc esi
            add edi, 0xd4
            cmp esi, eax
            jl L0049b889
            pop edi
            pop esi
            pop ebx
            ret
    L0049b8bb:
            mov dword ptr [gINT_0068d920], ebx
    L0049b8c1:
            pop edi
            pop esi
            pop ebx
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
    }
}
