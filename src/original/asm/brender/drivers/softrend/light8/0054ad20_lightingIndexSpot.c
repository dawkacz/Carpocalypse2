/* Original assembly of lightingIndexSpot. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054ad20
void C2_NAKED C2_HOOK_STDCALL lightingIndexSpot(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    __asm {
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 8]
            sub esp, 0xc
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 8]
            push esi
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
            fcom dword ptr [gMatchFloat_0058c984]
            fnstsw ax
            test ah, 0x41
            jne L0054ad92
            fdivr qword ptr [gMatchDouble_0058c988]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 4]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fstp dword ptr [esp + 0xc]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L0054adb2
    L0054ad92:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 4], 0x3f800000
            mov dword ptr [esp + 8], 0
            mov dword ptr [esp + 0xc], 0
    L0054adb2:
            fld dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [esp + 4]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            mov edx, dword ptr [ecx + 0x34]
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [edx + 0x24]
            fnstsw ax
            test ah, 1
            jne L0054aef3
            mov esi, dword ptr [esp + 0x1c]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esp + 4]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x18]
            fst dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0054aef3
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [edx + 0x28]
            fnstsw ax
            test ah, 1
            je L0054ae4f
            fld dword ptr [edx + 0x24]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [edx + 0x24]
            fsub dword ptr [edx + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            fdivp st(1), st(0)
            jmp L0054ae52
    L0054ae4f:
            fld dword ptr [ecx + 0x28]
    L0054ae52:
            mov ecx, dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x34]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fld dword ptr [ecx + 0x30]
            fmul dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 0x40
            jne L0054aee3
            fld dword ptr [esp + 0x18]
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
            fsub dword ptr [esp + 0xc]
            fxch st(2)
            fsub dword ptr [esp + 8]
            fxch st(1)
            fsub dword ptr [esp + 4]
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
            jne L0054aee1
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
    L0054aee1:
            fstp st(0)
    L0054aee3:
            mov eax, dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(1)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
            fstp st(0)
    L0054aef3:
            pop esi
            add esp, 0xc
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
