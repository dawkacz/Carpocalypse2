/* Original assembly of PipeSingleGrooveStop. replay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c80b0
void C2_NAKED C2_HOOK_FASTCALL PipeSingleGrooveStop(int pGroove_index, br_matrix34* pMatrix, int pPath_interrupt, int pObject_interrupt, float pPath_resumption, float pObject_resumption) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            push edx
            push 0x10
            push 0x30
            push eax
            push 0xc
            push 4
            mov dword ptr [gUNK_0069410c], eax
            push eax
            mov eax, dword ptr [esp + 0x24]
            push 8
            push 4
            push eax
            push 4
            push 4
            push eax
            push 0
            push 4
            push 5
            push ecx
            push 0xd
            call ARDoSingleVariedSession
            add esp, 0x48
            ret 0x10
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
