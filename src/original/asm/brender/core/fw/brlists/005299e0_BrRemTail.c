/* Original assembly of BrRemTail. brlists.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005299e0
C2_NAKED br_node* C2_HOOK_CDECL BrRemTail(br_list* list) {
    __asm {
            mov ecx, dword ptr [esp + 4]
            mov eax, dword ptr [ecx + 8]
            cmp eax, ecx
            jne L005299ee
            xor eax, eax
            ret
    L005299ee:
            mov edx, dword ptr [eax + 4]
            mov dword ptr [ecx + 8], edx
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
