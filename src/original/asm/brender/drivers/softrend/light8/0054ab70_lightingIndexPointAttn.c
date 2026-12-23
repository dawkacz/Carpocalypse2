/* Original assembly of lightingIndexPointAttn. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054ab70
void C2_NAKED C2_HOOK_STDCALL lightingIndexPointAttn(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    __asm {
            sub esp, 0xc
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x14]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 8]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058c984]
            fnstsw ax
            test ah, 0x41
            jne L0054ad0c
            fld dword ptr [esp + 0x1c]
            fdivr qword ptr [gMatchDouble_0058c988]
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gMatchFloat_0058c994]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 4]
            fstp dword ptr [esp + 8]
            fnstsw ax
            fstp st(0)
            fstp st(0)
            test ah, 1
            fstp st(0)
            jne L0054ac04
            fld dword ptr [gMatchFloat_0058c998]
            jmp L0054ac0c
    L0054ac04:
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
    L0054ac0c:
            mov eax, dword ptr [ecx + 0x34]
            mov ecx, dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x2c]
            fld dword ptr [eax + 0x34]
            fmulp st(2), st(0)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 8]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ecx + 4]
            fxch st(2)
            fadd dword ptr [eax + 0x30]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fdivr qword ptr [gMatchDouble_0058c988]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(3)
            fmul dword ptr [esp + 4]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x15
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fst dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 0x41
            jne L0054ad0e
            mov edx, dword ptr [esp + 0x10]
            fld dword ptr [edx + 0x34]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fmul dword ptr [edx + 0x30]
            fnstsw ax
            test ah, 0x40
            jne L0054acf8
            fld dword ptr [esp + 0x1c]
            fadd st(0), st(0)
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld st(2)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fsub dword ptr [esp + 4]
            fxch st(2)
            fsub dword ptr [esp + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fmul dword ptr [rend+0x44]
            fxch st(1)
            fmul dword ptr [rend+0x48]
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
            jne L0054acf6
            fld dword ptr [edx + 0x38]
            fmul st(0), st(1)
            fld dword ptr [edx + 0x34]
            fxch st(1)
            fsubr dword ptr [edx + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fdivp st(1), st(0)
            faddp st(2), st(0)
    L0054acf6:
            fstp st(0)
    L0054acf8:
            mov eax, dword ptr [esp + 0x20]
            fmul st(0), st(1)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
            fstp st(0)
            add esp, 0xc
            ret 0x14
    L0054ad0c:
            fstp st(0)
    L0054ad0e:
            fstp st(0)
            fstp st(0)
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
    }
}
