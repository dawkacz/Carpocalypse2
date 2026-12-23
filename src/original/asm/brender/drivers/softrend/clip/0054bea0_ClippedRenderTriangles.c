/* Original assembly of ClippedRenderTriangles. clip.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054bea0
void C2_NAKED C2_HOOK_STDCALL ClippedRenderTriangles(br_soft_renderer* renderer, brp_block* block, brp_vertex* cp_in, int n, br_uint_16 *fp_vertices, br_uint_16 *fp_edges) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0x14]
            push ebp
            push esi
            test ebx, ebx
            push edi
            jle L0054bf7b
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x14]
            mov esi, ebx
            mov edi, 0x20000fff
            lea ecx, [eax + 0x10]
    L0054bec2:
            test dword ptr [ecx - 0x10], edi
            je L0054bf71
            fld dword ptr [edx + 0x5f8]
            fld dword ptr [ecx - 0xc]
            fmulp st(1), st(0)
            _emit 0xd8
        _emit 0x31
            fadd dword ptr [edx + 0x5b8]
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 0x5fc]
            fmul dword ptr [ecx - 8]
            _emit 0xd8
        _emit 0x31
            fadd dword ptr [edx + 0x5bc]
            fstp dword ptr [ecx + 8]
            fld dword ptr [edx + 0x600]
            fmul dword ptr [ecx - 4]
            _emit 0xd8
        _emit 0x31
            fadd dword ptr [edx + 0x5c0]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [ecx + 0xc]
            fcomp dword ptr [scache+0xec]
            fnstsw ax
            test ah, 0x41
            jne L0054bf29
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [scache+0xec], eax
    L0054bf29:
            fld dword ptr [ecx + 4]
            fcomp dword ptr [scache+0xe4]
            fnstsw ax
            test ah, 1
            je L0054bf41
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [scache+0xe4], eax
    L0054bf41:
            fld dword ptr [ecx + 8]
            fcomp dword ptr [scache+0xf0]
            fnstsw ax
            test ah, 0x41
            jne L0054bf59
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [scache+0xf0], eax
    L0054bf59:
            fld dword ptr [ecx + 8]
            fcomp dword ptr [scache+0xe8]
            fnstsw ax
            test ah, 1
            je L0054bf71
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [scache+0xe8], eax
    L0054bf71:
            add ecx, 0x40
            dec esi
            jne L0054bec2
    L0054bf7b:
            cmp ebx, 2
            jle L0054bfb1
            mov ecx, dword ptr [esp + 0x1c]
            mov ebp, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x18]
            add ebx, -2
            lea esi, [ecx + 0x80]
    L0054bf95:
            mov edx, dword ptr [esp + 0x24]
            mov ecx, dword ptr [esp + 0x1c]
            push ebp
            push edx
            lea eax, [esi - 0x40]
            push esi
            push eax
            push ecx
            push edi
            call dword ptr [edi]
            add esp, 0x18
            add esi, 0x40
            dec ebx
            jne L0054bf95
    L0054bfb1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x18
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
