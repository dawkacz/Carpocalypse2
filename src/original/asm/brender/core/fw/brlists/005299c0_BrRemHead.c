/* Original assembly of BrRemHead. brlists.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005299c0
C2_NAKED br_node* C2_HOOK_CDECL BrRemHead(br_list* list) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            mov eax, dword ptr [ecx]
            lea edx, [ecx + 4]
            cmp eax, edx
            jne L005299d0
            xor eax, eax
            ret
    L005299d0:
            mov edx, dword ptr [eax]
            mov dword ptr [ecx], edx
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
