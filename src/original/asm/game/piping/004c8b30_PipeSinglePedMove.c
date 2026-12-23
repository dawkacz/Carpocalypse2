/* Original assembly of PipeSinglePedMove. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c8b30
void C2_NAKED C2_HOOK_FASTCALL PipeSinglePedMove(tPedestrian* pPed, tS16 pArg2, tS16 pOriginal_move_id, tS16 pMove_id, undefined4 pArg5,undefined4 pArg6, int pArg7, undefined4 pArg8, br_vector3* pOriginal_pos, br_vector3* pPos, int pOriginal_action, int pAction, br_matrix34* pArg13) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 0x18]
            xor eax, eax
            test esi, esi
            je L004c8b40
            mov eax, 1
    L004c8b40:
            mov esi, dword ptr [esp + 0x10]
            mov dword ptr [gUNK_0069410c], esi
            mov esi, dword ptr [esp + 0x30]
            push esi
            mov esi, dword ptr [esp + 0x30]
            push 0x34
            push 0x30
            push esi
            mov esi, dword ptr [esp + 0x38]
            push 0x30
            push 4
            push esi
            mov esi, dword ptr [esp + 0x40]
            push 0x2c
            push 4
            push esi
            mov esi, dword ptr [esp + 0x48]
            push 0x20
            push 0xc
            push esi
            mov esi, dword ptr [esp + 0x50]
            push 0x14
            push 0xc
            push esi
            push 0x10
            push 4
            push eax
            mov eax, dword ptr [gUNK_0069410c]
            push 4
            push 2
            push eax
            push 8
            push 4
            push eax
            push 0xc
            movsx eax, dx
            movsx edx, word ptr [esp + 0x74]
            push 4
            push eax
            movsx eax, word ptr [esp + 0x78]
            push 6
            push 2
            push edx
            push 0
            push 2
            push eax
            push 2
            push 2
            push 0xc
            push ecx
            push 0x2a
            call ARDoSingleVariedSession
            add esp, 0x9c
            pop esi
            ret 0x2c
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
