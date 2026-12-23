/* Original assembly of Vertex_OS_TransformProjectGeom. genrend.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548690
void C2_NAKED C2_HOOK_CDECL Vertex_OS_TransformProjectGeom(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            push ecx
            mov ecx, dword ptr [rend+0x38]
            push esi
            mov esi, dword ptr [rend+0x28]
            xor eax, eax
            push edi
            mov edi, dword ptr [rend+0xc]
            test ecx, ecx
            mov dword ptr [esp + 8], eax
            jle L0054883f
            push ebp
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
    L005486b9:
            mov ecx, dword ptr [rend+0x8]
            cmp byte ptr [eax + ecx], 0
            je L00548824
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
            mov dword ptr [esp + 0x1c], 0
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
            fadd dword ptr [gScreenZOffset]
            fstp dword ptr [edi + 0x1c]
            mov ecx, dword ptr [ebx + 0x724]
            test ecx, ecx
            jle L00548824
            lea ebp, [ebx + 0x728]
    L005487ef:
            mov edx, dword ptr [rend+0x30]
            push edi
            mov eax, dword ptr [edx + eax*4]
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
            mov dword ptr [esp + 0x1c], eax
            cmp eax, ecx
            mov eax, dword ptr [esp + 0x10]
            jl L005487ef
    L00548824:
            mov ecx, dword ptr [rend+0x38]
            inc eax
            add esi, 0x20
            add edi, 0x40
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            jl L005486b9
            pop ebx
            pop ebp
    L0054883f:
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
            nop
    }
}
