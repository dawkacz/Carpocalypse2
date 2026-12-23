/* Original assembly of Vertex_SurfaceComponentsTwoSidedSurf. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005488f0
void C2_NAKED C2_HOOK_CDECL Vertex_SurfaceComponentsTwoSidedSurf(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            sub esp, 0x14
            mov eax, dword ptr [rend+0xc]
            mov ecx, dword ptr [rend+0x38]
            mov dword ptr [esp], eax
            xor eax, eax
            push edi
            mov edi, dword ptr [rend+0x28]
            test ecx, ecx
            mov dword ptr [esp + 8], eax
            jle L005489f9
            push esi
            mov esi, dword ptr [esp + 0x24]
            push ebp
            push ebx
    L0054891e:
            mov ecx, dword ptr [rend+0x8]
            cmp byte ptr [eax + ecx], 0
            je L005489d1
            mov edx, dword ptr [esp + 0x10]
            test dword ptr [edx], 0x80000000
            je L0054897b
            mov eax, dword ptr [esi + 0x724]
            xor ebp, ebp
            test eax, eax
            jle L005489d1
            lea ebx, [esi + 0x728]
    L00548950:
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [scache+0xe0]
            push eax
            lea eax, [edi + 0x14]
            push ecx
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
            jl L00548950
            jmp L005489d1
    L0054897b:
            fld dword ptr [edi + 0x14]
            fchs
            fstp dword ptr [esp + 0x18]
            fld dword ptr [edi + 0x18]
            mov eax, dword ptr [esi + 0x724]
            xor ebp, ebp
            fchs
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [edi + 0x1c]
            fchs
            fstp dword ptr [esp + 0x20]
            test eax, eax
            jle L005489d1
            lea ebx, [esi + 0x728]
    L005489a8:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [scache+0xe0]
            push edx
            push eax
            lea ecx, [esp + 0x20]
            lea eax, [edi + 0xc]
            push ecx
            push eax
            push edi
            push esi
            call dword ptr [ebx]
            mov eax, dword ptr [esi + 0x724]
            add esp, 0x18
            inc ebp
            add ebx, 4
            cmp ebp, eax
            jl L005489a8
    L005489d1:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [rend+0x38]
            inc eax
            add edi, 0x20
            add edx, 0x40
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edx
            jl L0054891e
            pop ebx
            pop ebp
            pop esi
    L005489f9:
            pop edi
            add esp, 0x14
            ret
            nop
            nop
    }
}
