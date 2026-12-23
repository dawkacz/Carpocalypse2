/* Original assembly of CyclePollKeys. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00482160
void C2_NAKED C2_HOOK_FASTCALL CyclePollKeys(void) {
    __asm {
            mov ecx, dword ptr [gKey_poll_counter]
            push esi
            xor edx, edx
            xor eax, eax
            or esi, 0xffffffff
    L0048216e:
            cmp dword ptr [eax + gKey_array], ecx
            jle L00482189
            cmp eax, 0x23c
            mov dword ptr [eax + gKey_array], edx
            jle L00482189
            mov dword ptr [eax + gMatchData_0074b384], esi
    L00482189:
            add eax, 4
            cmp eax, 0x25c
            jl L0048216e
            mov dword ptr [gKey_poll_counter], edx
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
