/* Original assembly of NetEndJoinList. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049dc00
void C2_NAKED C2_HOOK_FASTCALL NetEndJoinList(void) {
    __asm {
            mov eax, dword ptr [gJoin_list_mode]
            test eax, eax
            je L0049dc66
            mov ecx, dword ptr [gCurrent_join_poll_game]
            mov dword ptr [gJoin_list_mode], 0
            test ecx, ecx
            je L0049dc4d
            push ecx
            call BrMemFree
            xor ecx, ecx
            add esp, 4
            test ecx, ecx
            mov dword ptr [gCurrent_join_poll_game], ecx
            je L0049dc4d
            cmp dword ptr [gNet_mode], 2
            jne L0049dc48
            mov ecx, dword ptr [gCurrent_net_game]
            call PDNetHostFinishGame
            jmp L0049dc4d
    L0049dc48:
            call PDNetLeaveGame
    L0049dc4d:
            mov dword ptr [gTime_for_next_one], 1
            mov dword ptr [gCurrent_join_poll_game], 0
            jmp PDNetEndJoinList
    L0049dc66:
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
    }
}
