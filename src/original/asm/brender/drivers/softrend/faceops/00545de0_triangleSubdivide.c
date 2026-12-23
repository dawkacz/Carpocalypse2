/* Original assembly of triangleSubdivide. faceops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00545de0
void C2_NAKED C2_HOOK_STDCALL triangleSubdivide(int depth, brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    __asm {
    L00545de0:
            sub esp, 0xc0
            push ebx
            mov ebx, dword ptr [esp + 0xd0]
            push ebp
            mov ebp, dword ptr [esp + 0xdc]
            mov edx, dword ptr [ebx]
            push esi
            mov ecx, dword ptr [ebp]
            push edi
            mov edi, dword ptr [esp + 0xe0]
            mov eax, dword ptr [edi]
            or eax, edx
            or eax, ecx
            mov ecx, eax
            and ecx, 0xfff0000
            cmp ecx, 0xfff0000
            jne L00545f5c
            test eax, 0xfff
            je L00545f34
            mov esi, dword ptr [esp + 0xd4]
            test esi, esi
            jle L00545f04
            push ebp
            push edi
            push ebx
            call subdivideCheck
            add esp, 0xc
            test eax, eax
            je L00545f04
            push ebp
            push edi
            lea edx, [esp + 0x58]
            push ebx
            lea eax, [esp + 0x9c]
            push edx
            mov edx, dword ptr [rend+0x58]
            lea ecx, [esp + 0x20]
            push eax
            push ecx
            push edx
            call averageVertices
            mov edi, dword ptr [esp + 0x108]
            mov ebx, dword ptr [esp + 0x104]
            mov ebp, dword ptr [esp + 0xf4]
            add esp, 0x1c
            lea eax, [esp + 0x90]
            lea ecx, [esp + 0x10]
            push edi
            push ebx
            push eax
            lea edx, [esp + 0x5c]
            push ecx
            dec esi
            push edx
            push ebp
            push esi
            call L00545de0
            push edi
            lea eax, [esp + 0x94]
            mov edx, dword ptr [esp + 0xe0]
            push ebx
            lea ecx, [esp + 0x58]
            push eax
            push ecx
            push edx
            push ebp
            push esi
            call L00545de0
            push edi
            lea eax, [esp + 0x54]
            mov edx, dword ptr [esp + 0xe4]
            push ebx
            lea ecx, [esp + 0x18]
            push eax
            push ecx
            push edx
            push ebp
            push esi
            call L00545de0
            push edi
            lea eax, [esp + 0x14]
            mov edx, dword ptr [esp + 0xe8]
            push ebx
            lea ecx, [esp + 0x98]
            push eax
            push ecx
            push edx
            push ebp
            push esi
            call L00545de0
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret 0x1c
    L00545f04:
            mov ecx, dword ptr [esp + 0xec]
            mov edx, dword ptr [esp + 0xe8]
            mov eax, dword ptr [esp + 0xd8]
            push ecx
            push edx
            push ebp
            mov eax, dword ptr [eax + 4]
            push edi
            push ebx
            push eax
            call dword ptr [eax]
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret 0x1c
    L00545f34:
            mov eax, dword ptr [esp + 0xec]
            mov ecx, dword ptr [esp + 0xe8]
            mov edx, dword ptr [esp + 0xd8]
            push eax
            mov eax, dword ptr [esp + 0xd8]
            push ecx
            push ebp
            push edi
            push ebx
            push edx
            push eax
            call triangleSubdivideOnScreen
    L00545f5c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret 0x1c
    }
}
