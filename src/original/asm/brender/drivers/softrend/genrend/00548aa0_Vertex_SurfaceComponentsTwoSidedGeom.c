/* Original assembly of Vertex_SurfaceComponentsTwoSidedGeom. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548aa0
void C2_NAKED C2_HOOK_CDECL Vertex_SurfaceComponentsTwoSidedGeom(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [rend+0xc]
            mov ecx, dword ptr [rend+0x38]
            mov dword ptr [esp], eax
            xor eax, eax
            push edi
            mov edi, dword ptr [rend+0x28]
            cmp ecx, eax
            mov dword ptr [esp + 0xc], eax
            jle L00548bc7
            push esi
            mov esi, dword ptr [esp + 0x28]
            push ebp
            push ebx
            mov dword ptr [esp + 0x14], eax
    L00548ad2:
            mov ecx, dword ptr [rend+0x8]
            cmp byte ptr [eax + ecx], 0
            je L00548b94
            mov edx, dword ptr [esp + 0x10]
            test dword ptr [edx], 0x80000000
            je L00548b36
            mov eax, dword ptr [esi + 0x724]
            xor ebp, ebp
            test eax, eax
            jle L00548b94
            lea ebx, [esi + 0x728]
    L00548b04:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [rend+0x30]
            mov edx, dword ptr [esp + 0x14]
            push eax
            mov eax, dword ptr [ecx + edx]
            push eax
            lea eax, [edi + 0x14]
            push eax
            lea eax, [edi + 0xc]
            push eax
            push edi
            push esi
            call dword ptr [ebx]
            mov eax, dword ptr [esi + 0x724]
            add esp, 0x18
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L00548b04
            jmp L00548b94
    L00548b36:
            fld dword ptr [edi + 0x14]
            fchs
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [edi + 0x18]
            mov eax, dword ptr [esi + 0x724]
            xor ebp, ebp
            fchs
            fstp dword ptr [esp + 0x20]
            fld dword ptr [edi + 0x1c]
            fchs
            fstp dword ptr [esp + 0x24]
            test eax, eax
            jle L00548b94
            lea ebx, [esi + 0x728]
    L00548b63:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [rend+0x30]
            mov eax, dword ptr [esp + 0x14]
            push ecx
            mov ecx, dword ptr [edx + eax]
            lea edx, [esp + 0x20]
            push ecx
            lea eax, [edi + 0xc]
            push edx
            push eax
            push edi
            push esi
            call dword ptr [ebx]
            mov eax, dword ptr [esi + 0x724]
            add esp, 0x18
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L00548b63
    L00548b94:
            mov eax, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [rend+0x38]
            inc eax
            add ebp, 4
            add edi, 0x20
            add edx, 0x40
            cmp eax, ecx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x10], edx
            jl L00548ad2
            pop ebx
            pop ebp
            pop esi
    L00548bc7:
            pop edi
            add esp, 0x18
            ret
            nop
            nop
            nop
            nop
    }
}
