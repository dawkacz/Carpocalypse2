/* Original assembly of BrSimpleInsert. brlists.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00529aa0
void C2_NAKED C2_HOOK_CDECL BrSimpleInsert(br_simple_list* list, br_simple_node* here, br_simple_node* node) {
    __asm {
            mov edx, dword ptr [esp + 8]
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [edx]
            mov dword ptr [eax + 4], edx
            test ecx, ecx
            mov dword ptr [eax], ecx
            je L00529ab6
            mov dword ptr [ecx + 4], eax
    L00529ab6:
            mov dword ptr [edx], eax
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
