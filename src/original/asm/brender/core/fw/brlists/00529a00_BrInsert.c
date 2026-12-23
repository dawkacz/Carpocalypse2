/* Original assembly of BrInsert. brlists.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00529a00
void C2_NAKED C2_HOOK_CDECL BrInsert(br_list* list, br_node* here, br_node* node) {
    __asm {
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0xc]
            mov edx, dword ptr [eax]
            mov dword ptr [ecx + 4], eax
            mov dword ptr [ecx], edx
            mov edx, dword ptr [eax]
            mov dword ptr [edx + 4], ecx
            mov dword ptr [eax], ecx
            ret
    }
}
