/* Original assembly of Vertex_SurfaceComponentsSurf. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548850
void C2_NAKED C2_HOOK_CDECL Vertex_SurfaceComponentsSurf(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [rend+0xc]
            mov ecx, dword ptr [rend+0x38]
            mov dword ptr [esp], eax
            xor eax, eax
            push ebp
            mov ebp, dword ptr [rend+0x28]
            test ecx, ecx
            mov dword ptr [esp + 8], eax
            jle L005488e4
            push edi
            mov edi, dword ptr [esp + 0x18]
            push esi
            push ebx
    L0054887a:
            mov ecx, dword ptr [rend+0x8]
            cmp byte ptr [eax + ecx], 0
            je L005488c4
            mov ecx, dword ptr [edi + 0x724]
            xor ebx, ebx
            test ecx, ecx
            jle L005488c4
            lea esi, [edi + 0x728]
    L00548898:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [scache+0xe0]
            push edx
            push eax
            lea eax, [ebp + 0x14]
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
            jl L00548898
            mov eax, dword ptr [esp + 0x14]
    L005488c4:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [rend+0x38]
            inc eax
            add ebp, 0x20
            add edx, 0x40
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edx
            jl L0054887a
            pop ebx
            pop esi
            pop edi
    L005488e4:
            pop ebp
            add esp, 8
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
