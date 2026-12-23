/* Original assembly of Vertex_OS_TransformProject. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547f20
void C2_NAKED C2_HOOK_CDECL Vertex_OS_TransformProject(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov ecx, dword ptr [rend+0x38]
            mov eax, dword ptr [rend+0xc]
            push edi
            xor edi, edi
            test ecx, ecx
            jle L0054809a
            mov edx, dword ptr [esp + 0xc]
            push esi
            lea ecx, [eax + 4]
            xor eax, eax
    L00547f40:
            mov esi, dword ptr [rend+0x8]
            cmp byte ptr [edi + esi], 0
            je L00548084
            mov esi, dword ptr [rend+0x28]
            fld dword ptr [esi + eax]
            fld dword ptr [esi + eax + 4]
            fld dword ptr [esi + eax + 8]
            fxch st(2)
            fmul dword ptr [scache]
            fxch st(1)
            fmul dword ptr [scache+0x10]
            fxch st(2)
            fmul dword ptr [scache+0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x30]
            _emit 0xd9
        _emit 0x19
            mov esi, dword ptr [rend+0x28]
            fld dword ptr [esi + eax]
            fld dword ptr [esi + eax + 4]
            fld dword ptr [esi + eax + 8]
            fxch st(2)
            fmul dword ptr [scache+0x4]
            fxch st(1)
            fmul dword ptr [scache+0x14]
            fxch st(2)
            fmul dword ptr [scache+0x24]
            fxch st(2)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x34]
            fstp dword ptr [ecx + 4]
            mov esi, dword ptr [rend+0x28]
            fld dword ptr [esi + eax]
            fld dword ptr [esi + eax + 4]
            fld dword ptr [esi + eax + 8]
            fxch st(2)
            fmul dword ptr [scache+0x8]
            fxch st(1)
            fmul dword ptr [scache+0x18]
            fxch st(2)
            fmul dword ptr [scache+0x28]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [ecx + 4]
            fxch st(2)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x38]
            fstp dword ptr [ecx + 8]
            mov esi, dword ptr [rend+0x28]
            fld dword ptr [esi + eax]
            fld dword ptr [esi + eax + 4]
            fld dword ptr [esi + eax + 8]
            fxch st(2)
            fmul dword ptr [scache+0xc]
            fxch st(1)
            fmul dword ptr [scache+0x1c]
            fxch st(2)
            fmul dword ptr [scache+0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x3c]
            fst dword ptr [ecx + 0xc]
            fld dword ptr [edx + 0x5f8]
            fxch st(3)
            fmulp st(3), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fadd dword ptr [edx + 0x5b8]
            fstp dword ptr [ecx + 0x10]
            fld dword ptr [edx + 0x5fc]
            fxch st(1)
            fmulp st(1), st(0)
            fdiv dword ptr [ecx + 0xc]
            fadd dword ptr [edx + 0x5bc]
            fstp dword ptr [ecx + 0x14]
            fld dword ptr [edx + 0x600]
            fmul dword ptr [ecx + 8]
            fdiv dword ptr [ecx + 0xc]
            fadd dword ptr [edx + 0x5c0]
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [ecx + 0x18]
    L00548084:
            mov esi, dword ptr [rend+0x38]
            inc edi
            add eax, 0x20
            add ecx, 0x40
            cmp edi, esi
            jl L00547f40
            pop esi
    L0054809a:
            pop edi
            ret
            nop
            nop
            nop
            nop
    }
}
