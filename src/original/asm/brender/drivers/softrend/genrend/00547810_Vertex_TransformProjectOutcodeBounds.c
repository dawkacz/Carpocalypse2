/* Original assembly of Vertex_TransformProjectOutcodeBounds. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00547810
void C2_NAKED C2_HOOK_CDECL Vertex_TransformProjectOutcodeBounds(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov eax, dword ptr [rend+0x38]
            mov edx, dword ptr [rend+0xc]
            push ebp
            xor ebp, ebp
            test eax, eax
            jle L00547ad2
            push edi
            push esi
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            xor esi, esi
    L0054782f:
            mov eax, dword ptr [rend+0x8]
            cmp byte ptr [ebp + eax], 0
            je L00547abb
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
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
            fstp dword ptr [edx + 4]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
            fxch st(2)
            fmul dword ptr [scache+0x4]
            fxch st(1)
            fmul dword ptr [scache+0x14]
            fxch st(2)
            fmul dword ptr [scache+0x24]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [edx + 4]
            fxch st(2)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x34]
            fstp dword ptr [edx + 8]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
            fxch st(2)
            fmul dword ptr [scache+0x8]
            fxch st(1)
            fmul dword ptr [scache+0x18]
            fxch st(2)
            fmul dword ptr [scache+0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x38]
            fstp dword ptr [edx + 0xc]
            mov eax, dword ptr [rend+0x28]
            fld dword ptr [eax + esi]
            fld dword ptr [eax + esi + 4]
            fld dword ptr [eax + esi + 8]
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
            fxch st(1)
            fcomp st(1)
            fstp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 1
            jne L00547937
            xor dword ptr [edx], 0x20002
    L00547937:
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L00547950
            xor dword ptr [edx], 0x10001
    L00547950:
            fld dword ptr [edx + 8]
            fcomp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 1
            jne L00547963
            xor dword ptr [edx], 0x40004
    L00547963:
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L0054797c
            xor dword ptr [edx], 0x80008
    L0054797c:
            fld dword ptr [edx + 0xc]
            fcomp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 1
            jne L0054798f
            xor dword ptr [edx], 0x100010
    L0054798f:
            fld dword ptr [edx + 0xc]
            fld dword ptr [edx + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L005479a8
            xor dword ptr [edx], 0x200020
    L005479a8:
            mov eax, dword ptr [scache+0x110]
            test eax, eax
            je L00547a06
            xor ecx, ecx
            lea edi, [ebx + 0x438]
    L005479b9:
            cmp dword ptr [edi - 8], 0xe1
            jne L005479fd
            fld dword ptr [edi - 4]
            fld dword ptr [edx + 4]
            fld dword ptr [edi + 4]
            fld dword ptr [edx + 0xc]
            fld dword ptr [edi + 8]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x10]
            _emit 0xd9
        _emit 0x07
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [edx + 8]
            faddp st(1), st(0)
            fcomp dword ptr [gMatchData_0058c930]
            fnstsw ax
            test ah, 1
            je L005479fd
            mov eax, 0x400040
            shl eax, cl
            xor dword ptr [edx], eax
    L005479fd:
            inc ecx
            add edi, 0x14
            cmp ecx, 6
            jl L005479b9
    L00547a06:
            test dword ptr [edx], 0xfff
            jne L00547abb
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
            fld dword ptr [edx + 0x14]
            fxch st(1)
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [edx + 0x1c]
            fcomp dword ptr [scache+0xec]
            fnstsw ax
            test ah, 0x41
            jne L00547a72
            mov ecx, dword ptr [edx + 0x14]
            mov dword ptr [scache+0xec], ecx
    L00547a72:
            fld dword ptr [edx + 0x14]
            fcomp dword ptr [scache+0xe4]
            fnstsw ax
            test ah, 1
            je L00547a8a
            mov eax, dword ptr [edx + 0x14]
            mov dword ptr [scache+0xe4], eax
    L00547a8a:
            fld dword ptr [edx + 0x18]
            fcomp dword ptr [scache+0xf0]
            fnstsw ax
            test ah, 0x41
            jne L00547aa3
            mov ecx, dword ptr [edx + 0x18]
            mov dword ptr [scache+0xf0], ecx
    L00547aa3:
            fld dword ptr [edx + 0x18]
            fcomp dword ptr [scache+0xe8]
            fnstsw ax
            test ah, 1
            je L00547abb
            mov eax, dword ptr [edx + 0x18]
            mov dword ptr [scache+0xe8], eax
    L00547abb:
            mov eax, dword ptr [rend+0x38]
            inc ebp
            add esi, 0x20
            add edx, 0x40
            cmp ebp, eax
            jl L0054782f
            pop ebx
            pop esi
            pop edi
    L00547ad2:
            pop ebp
            ret
            nop
            nop
            nop
            nop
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
