/* Original assembly of ResetOilSpills. oil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a6c50
void C2_NAKED C2_HOOK_FASTCALL ResetOilSpills(void) {
    __asm {
            push esi
            mov eax, offset gOily_spills+0xc
            mov dl, 1
            xor ecx, ecx
    L004a6c5a:
            mov esi, dword ptr [eax - 0xc]
            add eax, 0x54
            cmp eax, offset gSFS_shortest_dist
            mov byte ptr [esi + 0x20], dl
            mov dword ptr [eax - 0x54], ecx
            mov dword ptr [eax - 0x5c], ecx
            mov dword ptr [eax - 0x4c], ecx
            jl L004a6c5a
            pop esi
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
