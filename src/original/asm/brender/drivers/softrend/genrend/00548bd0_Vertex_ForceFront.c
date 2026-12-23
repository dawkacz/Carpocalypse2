/* Original assembly of Vertex_ForceFront. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548bd0
void C2_NAKED C2_HOOK_CDECL Vertex_ForceFront(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov eax, dword ptr [rend+0xc]
            push esi
            mov esi, dword ptr [rend+0x38]
            xor edx, edx
            xor ecx, ecx
            cmp esi, edx
            jle L00548c0e
            add eax, 0x10
    L00548be7:
            mov esi, dword ptr [rend+0x8]
            cmp byte ptr [ecx + esi], dl
            je L00548c00
            _emit 0xd9
        _emit 0x00
            fsub dword ptr [gMatchFloat_0058c934]
            mov dword ptr [eax + 0xc], edx
            fstp dword ptr [eax - 4]
    L00548c00:
            mov esi, dword ptr [rend+0x38]
            inc ecx
            add eax, 0x40
            cmp ecx, esi
            jl L00548be7
    L00548c0e:
            pop esi
            ret
    }
}
