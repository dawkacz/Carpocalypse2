/* Original assembly of SortScores. frontend_networksummary.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004743c0
static int C2_NAKED C2_HOOK_CDECL SortScores(const void* pArg1, const void* pArg2) {
    __asm {
            mov eax, dword ptr [esp + 4]
            mov eax, dword ptr [eax]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [esp + 8]
            mov eax, dword ptr [eax]
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            mov eax, dword ptr [ecx*4 + gNet_players+0x90]
            mov ecx, dword ptr [edx*4 + gNet_players+0x90]
            sub eax, ecx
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
            nop
    }
}
