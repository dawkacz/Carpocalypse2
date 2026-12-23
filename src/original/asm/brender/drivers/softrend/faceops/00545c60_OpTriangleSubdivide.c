/* Original assembly of OpTriangleSubdivide. faceops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00545c60
void C2_NAKED C2_HOOK_CDECL OpTriangleSubdivide(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    __asm {
            sub esp, 0xc0
            push ebx
            mov ebx, dword ptr [esp + 0xcc]
            push ebp
            push esi
            mov esi, dword ptr [esp + 0xdc]
            mov ecx, dword ptr [ebx]
            push edi
            mov edi, dword ptr [esp + 0xdc]
            mov eax, dword ptr [esi]
            or eax, dword ptr [edi]
            or eax, ecx
            mov ecx, eax
            and ecx, 0xfff0000
            cmp ecx, 0xfff0000
            jne L00545dca
            test eax, 0xfff
            je L00545da8
            push esi
            push edi
            push ebx
            call subdivideCheck
            add esp, 0xc
            test eax, eax
            je L00545d7a
            push esi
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
            mov ebp, dword ptr [esp + 0x104]
            mov eax, dword ptr [esp + 0x100]
            add esp, 0x1c
            lea ecx, [esp + 0x90]
            lea edx, [esp + 0x10]
            push ebp
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0xe0]
            lea eax, [esp + 0x5c]
            push edx
            push eax
            push ecx
            push 5
            call triangleSubdivide
            mov edx, dword ptr [esp + 0xe4]
            push ebp
            lea eax, [esp + 0x94]
            push edx
            lea ecx, [esp + 0x58]
            push eax
            push ecx
            push ebx
            mov ebx, dword ptr [esp + 0xe8]
            push ebx
            push 5
            call triangleSubdivide
            mov edx, dword ptr [esp + 0xe4]
            push ebp
            lea eax, [esp + 0x54]
            push edx
            lea ecx, [esp + 0x18]
            push eax
            push ecx
            push edi
            push ebx
            push 5
            call triangleSubdivide
            mov edx, dword ptr [esp + 0xe4]
            push ebp
            lea eax, [esp + 0x14]
            push edx
            lea ecx, [esp + 0x98]
            push eax
            push ecx
            push esi
            push ebx
            push 5
            call triangleSubdivide
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret
    L00545d7a:
            mov edx, dword ptr [esp + 0xd4]
            mov ecx, dword ptr [esp + 0xe8]
            push ecx
            mov eax, dword ptr [edx + 4]
            mov edx, dword ptr [esp + 0xe8]
            push edx
            push esi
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
            ret
    L00545da8:
            mov eax, dword ptr [esp + 0xe8]
            mov ecx, dword ptr [esp + 0xe4]
            mov edx, dword ptr [esp + 0xd4]
            push eax
            push ecx
            push esi
            push edi
            push ebx
            push edx
            push 6
            call triangleSubdivideOnScreen
    L00545dca:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc0
            ret
    }
}
