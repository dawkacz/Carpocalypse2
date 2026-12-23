/* Original assembly of lightingIndexLocal2. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054aa80
void C2_NAKED C2_HOOK_STDCALL lightingIndexLocal2(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x14]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x21
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fld dword ptr [eax + 0xc]
            fsub dword ptr [ecx + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fstp dword ptr [esp + 8]
            mov ecx, dword ptr [eax + 0x34]
            fmul dword ptr [esp + 4]
            fld dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [ecx + 0x34]
            fnstsw ax
            test ah, 0x41
            je L0054ab5f
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058c97c]
            fnstsw ax
            test ah, 1
            jne L0054ab5f
            fld dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x18]
            fsqrt
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x08
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x15
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L0054ab5b
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x34]
            fsub dword ptr [esp + 0x1c]
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [ecx + 0x34]
            fmul st(0), st(4)
            fxch st(1)
            fmulp st(2), st(0)
            fdivp st(1), st(0)
            mov eax, dword ptr [esp + 0x20]
            fmul dword ptr [ecx + 0x30]
            fstp st(2)
            fstp st(0)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
            add esp, 0xc
            ret 0x14
    L0054ab5b:
            fstp st(0)
            fstp st(0)
    L0054ab5f:
            add esp, 0xc
            ret 0x14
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
