/* Original assembly of lightingIndexSpotAttn. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054af00
void C2_NAKED C2_HOOK_STDCALL lightingIndexSpotAttn(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    __asm {
            sub esp, 0x10
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x18]
            push esi
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 8]
            fxch st(1)
            fld st(2)
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058c984]
            fnstsw ax
            test ah, 0x41
            jne L0054b101
            fld dword ptr [esp + 0x24]
            fdivr qword ptr [gMatchDouble_0058c988]
            mov edx, dword ptr [ecx + 0x34]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [edx + 0x24]
            fnstsw ax
            test ah, 1
            jne L0054b103
            mov esi, dword ptr [esp + 0x20]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x20]
            fst dword ptr [esp + 4]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0054b103
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058c994]
            fnstsw ax
            test ah, 1
            jne L0054b022
            fld dword ptr [gMatchFloat_0058c998]
            jmp L0054b02a
    L0054b022:
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
    L0054b02a:
            fld dword ptr [edx + 0x2c]
            fld dword ptr [edx + 0x34]
            fmulp st(2), st(0)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            fcomp dword ptr [edx + 0x28]
            fadd dword ptr [edx + 0x30]
            fnstsw ax
            fdivr qword ptr [gMatchDouble_0058c988]
            test ah, 1
            je L0054b064
            fld dword ptr [edx + 0x24]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [edx + 0x24]
            fsub dword ptr [edx + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            fdivp st(1), st(0)
    L0054b064:
            mov ecx, dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x34]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fld dword ptr [ecx + 0x30]
            fmul dword ptr [esp + 4]
            fnstsw ax
            test ah, 0x40
            jne L0054b0f5
            fld dword ptr [esp + 0x20]
            fadd st(0), st(0)
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld st(2)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0xc]
            fxch st(1)
            fsub dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [rend+0x48]
            fxch st(1)
            fmul dword ptr [rend+0x44]
            fxch st(2)
            fmul dword ptr [rend+0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058c980]
            fnstsw ax
            test ah, 0x41
            jne L0054b0f3
            fld dword ptr [ecx + 0x38]
            fmul st(0), st(1)
            fld dword ptr [ecx + 0x34]
            fxch st(1)
            fsubr dword ptr [ecx + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fdivp st(1), st(0)
            faddp st(2), st(0)
    L0054b0f3:
            fstp st(0)
    L0054b0f5:
            mov eax, dword ptr [esp + 0x28]
            fmul st(0), st(1)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
    L0054b101:
            fstp st(0)
    L0054b103:
            pop esi
            add esp, 0x10
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
