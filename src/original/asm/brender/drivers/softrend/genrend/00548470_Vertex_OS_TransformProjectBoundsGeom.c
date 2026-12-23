/* Original assembly of Vertex_OS_TransformProjectBoundsGeom. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548470
void C2_NAKED C2_HOOK_CDECL Vertex_OS_TransformProjectBoundsGeom(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            push ecx
            mov eax, dword ptr [rend+0x38]
            push esi
            mov esi, dword ptr [rend+0x28]
            xor ecx, ecx
            push edi
            mov edi, dword ptr [rend+0xc]
            test eax, eax
            mov dword ptr [esp + 8], ecx
            jle L00548680
            push ebp
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
    L00548498:
            mov eax, dword ptr [rend+0x8]
            cmp byte ptr [ecx + eax], 0
            je L00548666
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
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
            fstp dword ptr [edi + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [scache+0x14]
            fxch st(1)
            fmul dword ptr [scache+0x24]
            fld dword ptr [edi + 4]
            fxch st(3)
            fmul dword ptr [scache+0x4]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x34]
            fstp dword ptr [edi + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [scache+0x18]
            fxch st(1)
            fmul dword ptr [scache+0x28]
            fld dword ptr [edi + 8]
            fxch st(3)
            fmul dword ptr [scache+0x8]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [scache+0x38]
            fstp dword ptr [edi + 0xc]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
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
            fst dword ptr [edi + 0x10]
            fld dword ptr [ebx + 0x5f8]
            fxch st(3)
            fmulp st(3), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ebx + 0x5b8]
            fstp dword ptr [edi + 0x14]
            fld dword ptr [ebx + 0x5fc]
            fxch st(1)
            fmulp st(1), st(0)
            fdiv dword ptr [edi + 0x10]
            fadd dword ptr [ebx + 0x5bc]
            fstp dword ptr [edi + 0x18]
            fld dword ptr [ebx + 0x600]
            fmul dword ptr [edi + 0xc]
            fdiv dword ptr [edi + 0x10]
            fadd dword ptr [ebx + 0x5c0]
            fld dword ptr [edi + 0x14]
            fxch st(1)
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [edi + 0x1c]
            fcomp dword ptr [scache+0xec]
            fnstsw ax
            test ah, 0x41
            jne L005485d0
            mov edx, dword ptr [edi + 0x14]
            mov dword ptr [scache+0xec], edx
    L005485d0:
            fld dword ptr [edi + 0x14]
            fcomp dword ptr [scache+0xe4]
            fnstsw ax
            test ah, 1
            je L005485e8
            mov eax, dword ptr [edi + 0x14]
            mov dword ptr [scache+0xe4], eax
    L005485e8:
            fld dword ptr [edi + 0x18]
            fcomp dword ptr [scache+0xf0]
            fnstsw ax
            test ah, 0x41
            jne L00548601
            mov edx, dword ptr [edi + 0x18]
            mov dword ptr [scache+0xf0], edx
    L00548601:
            fld dword ptr [edi + 0x18]
            fcomp dword ptr [scache+0xe8]
            fnstsw ax
            test ah, 1
            je L00548619
            mov eax, dword ptr [edi + 0x18]
            mov dword ptr [scache+0xe8], eax
    L00548619:
            mov eax, dword ptr [ebx + 0x724]
            mov dword ptr [esp + 0x1c], 0
            test eax, eax
            jle L00548666
            lea ebp, [ebx + 0x728]
    L00548631:
            mov edx, dword ptr [rend+0x30]
            push edi
            mov eax, dword ptr [edx + ecx*4]
            push eax
            lea eax, [esi + 0x14]
            push eax
            lea eax, [esi + 0xc]
            push eax
            push esi
            push ebx
            call dword ptr [ebp]
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [ebx + 0x724]
            add esp, 0x18
            inc eax
            add ebp, 4
            cmp eax, ecx
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x1c], eax
            jl L00548631
    L00548666:
            mov eax, dword ptr [rend+0x38]
            inc ecx
            add esi, 0x20
            add edi, 0x40
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            jl L00548498
            pop ebx
            pop ebp
    L00548680:
            pop edi
            pop esi
            pop ecx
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
