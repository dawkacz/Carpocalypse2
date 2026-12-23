/* Original assembly of SortNetScoresAscending. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049a330
int C2_NAKED C2_HOOK_CDECL SortNetScoresAscending(const void* pFirst, const void* pSecond) {
    __asm {
            mov edx, dword ptr [esp + 4]
            mov ecx, dword ptr [esp + 8]
            push esi
            mov eax, dword ptr [edx + 8]
            test eax, eax
            je L0049a34e
            mov ecx, dword ptr [ecx + 8]
            test ecx, ecx
            jne L0049a390
            mov eax, 0x7fffffff
            pop esi
            ret
    L0049a34e:
            mov eax, dword ptr [ecx + 8]
            test eax, eax
            je L0049a35c
            mov eax, 0x80000001
            pop esi
            ret
    L0049a35c:
            mov eax, dword ptr [edx + 4]
            mov esi, dword ptr [ecx + 4]
            cmp eax, esi
            je L0049a36a
            sub eax, esi
            pop esi
            ret
    L0049a36a:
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
    L0049a390:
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
