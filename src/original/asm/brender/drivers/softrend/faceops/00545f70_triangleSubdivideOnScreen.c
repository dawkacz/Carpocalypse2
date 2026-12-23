/* Original assembly of triangleSubdivideOnScreen. faceops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00545f70
void C2_NAKED C2_HOOK_STDCALL triangleSubdivideOnScreen(int depth, brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    __asm {
    L00545f70:
            sub esp, 0xc0
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0xd0]
            push edi
            mov edi, dword ptr [esp + 0xe4]
            test esi, esi
            jle L00546069
            mov ebx, dword ptr [esp + 0xe0]
            mov ebp, dword ptr [esp + 0xdc]
            push edi
            push ebx
            push ebp
            call subdivideCheck
            add esp, 0xc
            test eax, eax
            je L00546077
            push edi
            push ebx
            lea eax, [esp + 0x58]
            push ebp
            lea ecx, [esp + 0x9c]
            push eax
            mov eax, dword ptr [rend+0x58]
            lea edx, [esp + 0x20]
            push ecx
            push edx
            push eax
            call averageVerticesOnScreen
            mov edi, dword ptr [esp + 0x108]
            mov ebx, dword ptr [esp + 0x104]
            mov ebp, dword ptr [esp + 0xf4]
            add esp, 0x1c
            lea ecx, [esp + 0x90]
            lea edx, [esp + 0x10]
            push edi
            push ebx
            push ecx
            lea eax, [esp + 0x5c]
            push edx
            dec esi
            push eax
            push ebp
            push esi
            call L00545f70
            push edi
            lea ecx, [esp + 0x94]
            mov eax, dword ptr [esp + 0xe0]
            push ebx
            lea edx, [esp + 0x58]
            push ecx
            push edx
            push eax
            push ebp
            push esi
            call L00545f70
            push edi
            lea ecx, [esp + 0x54]
            mov eax, dword ptr [esp + 0xe4]
            push ebx
            lea edx, [esp + 0x18]
            push ecx
            push edx
            push eax
            push ebp
            push esi
            call L00545f70
            push edi
            lea ecx, [esp + 0x14]
            mov eax, dword ptr [esp + 0xe8]
            push ebx
            lea edx, [esp + 0x98]
            push ecx
            push edx
            push eax
            push ebp
            push esi
            call L00545f70
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret 0x1c
    L00546069:
            mov ebx, dword ptr [esp + 0xe0]
            mov ebp, dword ptr [esp + 0xdc]
    L00546077:
            mov ecx, dword ptr [esp + 0xd8]
            mov edx, dword ptr [esp + 0xec]
            push edx
            mov eax, dword ptr [ecx + 4]
            mov ecx, dword ptr [esp + 0xec]
            push ecx
            push edi
            push ebx
            push ebp
            push eax
            call dword ptr [eax]
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret 0x1c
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
