/* Original assembly of lightingIndexDirect. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054a7c0
void C2_NAKED C2_HOOK_STDCALL lightingIndexDirect(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    __asm {
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0xc]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x15
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0054a864
            push esi
            mov esi, dword ptr [esp + 8]
            fld dword ptr [esi + 0x34]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fmul dword ptr [esi + 0x30]
            fnstsw ax
            test ah, 0x40
            jne L0054a856
            fld dword ptr [ecx + 0x20]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [ecx + 0x1c]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [edx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_0058c980]
            fnstsw ax
            test ah, 0x41
            jne L0054a854
            fld dword ptr [esi + 0x38]
            fld dword ptr [ecx + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [esi + 0x34]
            fxch st(1)
            fsubr dword ptr [esi + 0x38]
            fadd st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fdivp st(1), st(0)
            faddp st(2), st(0)
    L0054a854:
            fstp st(0)
    L0054a856:
            mov eax, dword ptr [esp + 0x18]
            pop esi
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
            ret 0x14
    L0054a864:
            fstp st(0)
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
