/* Original assembly of lightingIndexLocal1. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054a9f0
void C2_NAKED C2_HOOK_STDCALL lightingIndexLocal1(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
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
            fxch st(1)
            fmul dword ptr [esp + 4]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov ecx, dword ptr [eax + 0x34]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [ecx + 0x34]
            fnstsw ax
            test ah, 0x41
            je L0054aa7a
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058c97c]
            fnstsw ax
            test ah, 1
            jne L0054aa7a
            fld dword ptr [ecx + 0x34]
            fsub dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [eax + 0x30]
            fmulp st(2), st(0)
            mov eax, dword ptr [esp + 0x20]
            fdivp st(1), st(0)
            fmul dword ptr [ecx + 0x30]
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
    L0054aa7a:
            add esp, 0xc
            ret 0x14
    }
}
