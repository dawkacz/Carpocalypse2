/* Original assembly of CycleMapOptions. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00494840
void C2_NAKED C2_HOOK_FASTCALL CycleMapOptions(void) {
    __asm {
            mov edx, dword ptr [gCheckpoint_finder_enabled]
            xor eax, eax
            test edx, edx
            sete al
            test eax, eax
            mov dword ptr [gCheckpoint_finder_enabled], eax
            push 0
            mov ecx, 0xff
            jne L00494862
            mov ecx, 0xfe
    L00494862:
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x5dc
            call NewTextHeadupSlot2
            ret
            nop
            nop
            nop
            nop
    }
}
