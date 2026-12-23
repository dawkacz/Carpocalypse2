/* Original assembly of Vertex_TransformProjectOutcode. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547ae0
void C2_NAKED C2_HOOK_CDECL Vertex_TransformProjectOutcode(br_geometry *self, br_soft_renderer* renderer) {
    __asm {
            mov eax, dword ptr [rend+0x38]
            mov edx, dword ptr [rend+0xc]
            push ebp
            xor ebp, ebp
            test eax, eax
            jle L00547d3a
            push edi
            push esi
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            xor esi, esi
    L00547aff:
            mov eax, dword ptr [rend+0x8]
            cmp byte ptr [ebp + eax], 0
            je L00547d23
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
            fld dword ptr [eax + esi]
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
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
            fld dword ptr [eax + esi]
            fxch st(2)
            fmul dword ptr [scache+0x14]
            fxch st(1)
            fmul dword ptr [scache+0x24]
            fxch st(2)
            fmul dword ptr [scache+0x4]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [edx + 4]
            fxch st(2)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x34]
            fstp dword ptr [edx + 8]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
            fld dword ptr [eax + esi]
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
            fstp dword ptr [edx + 0xc]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
            fld dword ptr [eax + esi]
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
            fxch st(1)
            fcomp st(1)
            fstp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 1
            jne L00547c07
            xor dword ptr [edx], 0x20002
    L00547c07:
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L00547c20
            xor dword ptr [edx], 0x10001
    L00547c20:
            fld dword ptr [edx + 8]
            fcomp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 1
            jne L00547c33
            xor dword ptr [edx], 0x40004
    L00547c33:
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L00547c4c
            xor dword ptr [edx], 0x80008
    L00547c4c:
            fld dword ptr [edx + 0xc]
            fcomp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 1
            jne L00547c5f
            xor dword ptr [edx], 0x100010
    L00547c5f:
            fld dword ptr [edx + 0xc]
            fld dword ptr [edx + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L00547c78
            xor dword ptr [edx], 0x200020
    L00547c78:
            mov eax, dword ptr [scache+0x110]
            test eax, eax
            je L00547cd6
            xor ecx, ecx
            lea edi, [ebx + 0x438]
    L00547c89:
            cmp dword ptr [edi - 8], 0xe1
            jne L00547ccd
            fld dword ptr [edi - 4]
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edx + 8]
            fld dword ptr [edi + 8]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x10]
            fld dword ptr [edi + 4]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0xc]
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058c930]
            fnstsw ax
            test ah, 1
            je L00547ccd
            mov eax, 0x400040
            shl eax, cl
            xor dword ptr [edx], eax
    L00547ccd:
            inc ecx
            add edi, 0x14
            cmp ecx, 6
            jl L00547c89
    L00547cd6:
            test dword ptr [edx], 0xfff
            jne L00547d23
            fld dword ptr [ebx + 0x5f8]
            fmul dword ptr [edx + 4]
            fdiv dword ptr [edx + 0x10]
            fadd dword ptr [ebx + 0x5b8]
            fstp dword ptr [edx + 0x14]
            fld dword ptr [ebx + 0x5fc]
            fmul dword ptr [edx + 8]
            fdiv dword ptr [edx + 0x10]
            fadd dword ptr [ebx + 0x5bc]
            fstp dword ptr [edx + 0x18]
            fld dword ptr [ebx + 0x600]
            fmul dword ptr [edx + 0xc]
            fdiv dword ptr [edx + 0x10]
            fadd dword ptr [ebx + 0x5c0]
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [edx + 0x1c]
    L00547d23:
            mov eax, dword ptr [rend+0x38]
            inc ebp
            add esi, 0x20
            add edx, 0x40
            cmp ebp, eax
            jl L00547aff
            pop ebx
            pop esi
            pop edi
    L00547d3a:
            pop ebp
            ret
            nop
            nop
            nop
            nop
    }
}
