/* Original assembly of Vertex_OS_TransformProjectBounds. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547d40
void C2_NAKED C2_HOOK_CDECL Vertex_OS_TransformProjectBounds(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov ecx, dword ptr [rend+0x38]
            mov eax, dword ptr [rend+0xc]
            push edi
            xor edi, edi
            test ecx, ecx
            jle L00547f1a
            push esi
            mov esi, dword ptr [esp + 0x10]
            lea ecx, [eax + 8]
            xor edx, edx
    L00547d60:
            mov eax, dword ptr [rend+0x8]
            cmp byte ptr [edi + eax], 0
            je L00547f05
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + edx + 4]
            fld dword ptr [eax + edx + 8]
            fld dword ptr [eax + edx]
            fxch st(2)
            fmul dword ptr [scache+0x10]
            fxch st(1)
            fmul dword ptr [scache+0x20]
            fxch st(2)
            fmul dword ptr [scache]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x30]
            fstp dword ptr [ecx - 4]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + edx + 4]
            fld dword ptr [eax + edx + 8]
            fld dword ptr [eax + edx]
            fxch st(2)
            fmul dword ptr [scache+0x14]
            fxch st(1)
            fmul dword ptr [scache+0x24]
            fxch st(2)
            fmul dword ptr [scache+0x4]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [ecx - 4]
            fxch st(2)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x34]
            _emit 0xd9
        _emit 0x19
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + edx + 4]
            fld dword ptr [eax + edx + 8]
            fld dword ptr [eax + edx]
            fxch st(2)
            fmul dword ptr [scache+0x18]
            fxch st(1)
            fmul dword ptr [scache+0x28]
            fxch st(2)
            fmul dword ptr [scache+0x8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x38]
            fstp dword ptr [ecx + 4]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + edx + 4]
            fld dword ptr [eax + edx + 8]
            fld dword ptr [eax + edx]
            fxch st(2)
            fmul dword ptr [scache+0x1c]
            fxch st(1)
            fmul dword ptr [scache+0x2c]
            fxch st(2)
            fmul dword ptr [scache+0xc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x3c]
            fld st(0)
            fld st(1)
            fxch st(1)
            fstp dword ptr [ecx + 8]
            fld dword ptr [esi + 0x5f8]
            fxch st(3)
            fmulp st(3), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esi + 0x5b8]
            fstp dword ptr [ecx + 0xc]
            fstp st(0)
            fld dword ptr [esi + 0x5fc]
            _emit 0xd8
        _emit 0x09
            fdiv dword ptr [ecx + 8]
            fadd dword ptr [esi + 0x5bc]
            fstp dword ptr [ecx + 0x10]
            fld dword ptr [esi + 0x600]
            fmul dword ptr [ecx + 4]
            fdiv dword ptr [ecx + 8]
            fadd dword ptr [esi + 0x5c0]
            fld dword ptr [ecx + 0xc]
            fxch st(1)
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [ecx + 0x14]
            fcomp dword ptr [scache+0xec]
            fnstsw ax
            test ah, 0x41
            jne L00547ebd
            mov eax, dword ptr [ecx + 0xc]
            mov dword ptr [scache+0xec], eax
    L00547ebd:
            fld dword ptr [ecx + 0xc]
            fcomp dword ptr [scache+0xe4]
            fnstsw ax
            test ah, 1
            je L00547ed5
            mov eax, dword ptr [ecx + 0xc]
            mov dword ptr [scache+0xe4], eax
    L00547ed5:
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [scache+0xf0]
            fnstsw ax
            test ah, 0x41
            jne L00547eed
            mov eax, dword ptr [ecx + 0x10]
            mov dword ptr [scache+0xf0], eax
    L00547eed:
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [scache+0xe8]
            fnstsw ax
            test ah, 1
            je L00547f05
            mov eax, dword ptr [ecx + 0x10]
            mov dword ptr [scache+0xe8], eax
    L00547f05:
            mov eax, dword ptr [rend+0x38]
            inc edi
            add edx, 0x20
            add ecx, 0x40
            cmp edi, eax
            jl L00547d60
            pop esi
    L00547f1a:
            pop edi
            ret
            nop
            nop
            nop
            nop
    }
}
