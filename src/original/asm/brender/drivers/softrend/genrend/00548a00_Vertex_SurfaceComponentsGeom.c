/* Original assembly of Vertex_SurfaceComponentsGeom. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548a00
void C2_NAKED C2_HOOK_CDECL Vertex_SurfaceComponentsGeom(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [rend+0xc]
            mov ecx, dword ptr [rend+0x38]
            mov dword ptr [esp + 4], eax
            xor eax, eax
            push ebp
            mov ebp, dword ptr [rend+0x28]
            test ecx, ecx
            mov dword ptr [esp + 4], eax
            jle L00548a98
            push edi
            mov edi, dword ptr [esp + 0x18]
            push esi
            push ebx
    L00548a2a:
            mov ecx, dword ptr [rend+0x8]
            cmp byte ptr [eax + ecx], 0
            je L00548a78
            mov ecx, dword ptr [edi + 0x724]
            xor ebx, ebx
            test ecx, ecx
            jle L00548a78
            lea esi, [edi + 0x728]
    L00548a48:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [rend+0x30]
            push edx
            mov edx, dword ptr [ecx + eax*4]
            lea eax, [ebp + 0x14]
            push edx
            push eax
            lea eax, [ebp + 0xc]
            push eax
            push ebp
            push edi
            call dword ptr [esi]
            mov eax, dword ptr [edi + 0x724]
            add esp, 0x18
            inc ebx
            add esi, 4
            cmp ebx, eax
            mov eax, dword ptr [esp + 0x10]
            jl L00548a48
    L00548a78:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [rend+0x38]
            inc eax
            add ebp, 0x20
            add edx, 0x40
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edx
            jl L00548a2a
            pop ebx
            pop esi
            pop edi
    L00548a98:
            pop ebp
            add esp, 8
            ret
            nop
            nop
            nop
    }
}
