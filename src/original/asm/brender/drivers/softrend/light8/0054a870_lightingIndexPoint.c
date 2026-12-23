/* Original assembly of lightingIndexPoint. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054a870
void C2_NAKED C2_HOOK_STDCALL lightingIndexPoint(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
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
            jne L0054a8e2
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
            jmp L0054a902
    L0054a8e2:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 4], 0x3f800000
            mov dword ptr [esp + 8], 0
            mov dword ptr [esp + 0xc], 0
    L0054a902:
            mov edx, dword ptr [esp + 0x1c]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [esp + 4]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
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
            fst dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L0054a9d9
            mov esi, dword ptr [esp + 0x14]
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
            jne L0054a9ca
            fld dword ptr [esp + 0x20]
            fadd st(0), st(0)
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld st(2)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            fsub dword ptr [esp + 8]
            fxch st(2)
            fsub dword ptr [esp + 0xc]
            fxch st(1)
            fsub dword ptr [esp + 4]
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
            jne L0054a9c8
            fld dword ptr [esi + 0x38]
            fmul st(0), st(1)
            fld dword ptr [esi + 0x34]
            fxch st(1)
            fsubr dword ptr [esi + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fdivp st(1), st(0)
            faddp st(2), st(0)
    L0054a9c8:
            fstp st(0)
    L0054a9ca:
            fld dword ptr [ecx + 0x28]
            mov eax, dword ptr [esp + 0x24]
            fmul st(0), st(1)
            fadd dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x28]
    L0054a9d9:
            fstp st(0)
            pop esi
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
            nop
            nop
            nop
    }
}
