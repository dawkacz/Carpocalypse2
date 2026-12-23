/* Original assembly of SortNetScoresDescending. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049a3a0
int C2_NAKED C2_HOOK_CDECL SortNetScoresDescending(const void* pFirst, const void* pSecond) {
    __asm {
            mov edx, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 8]
            push esi
            mov eax, dword ptr [edx + 8]
            test eax, eax
            je L0049a3be
            mov ecx, dword ptr [ecx + 8]
            test ecx, ecx
            jne L0049a400
            mov eax, 0x7fffffff
            pop esi
            ret
    L0049a3be:
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            je L0049a3cc
            mov eax, 0x80000001
            pop esi
            ret
    L0049a3cc:
            mov esi, dword ptr [edx + 4]
            mov eax, dword ptr [ecx + 4]
            cmp esi, eax
            je L0049a3da
            sub eax, esi
            pop esi
            ret
    L0049a3da:
            mov eax, dword ptr [ecx]
            lea ecx, [eax + eax*2]
            lea esi, [ecx + ecx*8]
            shl esi, 1
            sub esi, eax
            mov eax, dword ptr [edx]
            lea ecx, [eax + eax*2]
            lea edx, [ecx + ecx*8]
            mov ecx, dword ptr [esi*4 + gNet_players+0x94]
            shl edx, 1
            sub edx, eax
            mov eax, dword ptr [edx*4 + gNet_players+0x94]
    L0049a400:
            sub eax, ecx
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
            nop
    }
}
