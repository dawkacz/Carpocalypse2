/* Original assembly of SetCarSuspGiveAndHeight. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041fc60
void C2_NAKED C2_HOOK_FAKE_THISCALL SetCarSuspGiveAndHeight(tCar_spec* pCar, float pFront_give_factor, float pRear_give_factor, float pDamping_factor, float pExtra_front_height, float pExtra_rear_height) {
    __asm {
            sub esp, 8
            fld dword ptr [ecx + 0x1244]
            fld dword ptr [ecx + 0x122c]
            fsub dword ptr [ecx + 0x60]
            fxch st(1)
            fsub dword ptr [ecx + 0x60]
            mov edx, dword ptr [ecx + 8]
            fdivp st(1), st(0)
            fabs
            fst dword ptr [esp + 4]
            fsub dword ptr [gFloat_00589668]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 0x1210]
            fxch st(2)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [gFloat_005897c4]
            fxch st(1)
            fmul dword ptr [gFloat_005896b4]
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fld qword ptr [gMatchDouble_00589730]
            fsqrt
            fxch st(1)
            fsqrt
            fxch st(2)
            fstp dword ptr [ecx + 0x1200]
            fld dword ptr [edx + 4]
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 4]
            fdivr qword ptr [gZero]
            fxch st(2)
            fstp dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(1)
            fxch st(2)
            fdivp st(1), st(0)
            fld dword ptr [ecx + 0x11fc]
            fld dword ptr [ecx + 0x1214]
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gFloat_005896b4]
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fstp dword ptr [ecx + 0x1208]
            fsub dword ptr [gFloat_00589668]
            fld dword ptr [edx + 4]
            fld dword ptr [esp + 0xc]
            fxch st(1)
            fdiv st(0), st(2)
            fmul dword ptr [gFloat_005897c4]
            fxch st(1)
            fsqrt
            fxch st(1)
            fdiv dword ptr [esp + 0xc]
            fstp dword ptr [ecx + 0x1204]
            fld dword ptr [edx + 4]
            fdiv st(0), st(2)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fdivp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0xc]
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fadd dword ptr [ecx + 0x1220]
            fld dword ptr [ecx + 0x1228]
            fxch st(2)
            fadd dword ptr [ecx + 0x1220]
            fld dword ptr [ecx + 0x1240]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(2)
            fsub dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fld dword ptr [ecx + 0x1208]
            fxch st(3)
            fstp dword ptr [ecx + 0x120c]
            fld dword ptr [ecx + 0x120c]
            fxch st(2)
            fstp st(4)
            fld st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fstp dword ptr [ecx + 0x1208]
            fxch st(1)
            fstp dword ptr [ecx + 0x120c]
            fstp dword ptr [ecx + 0x1218]
            fstp dword ptr [ecx + 0x121c]
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [esp + 0xc], eax
            fnstsw ax
            test ah, 1
            je L0041fe1d
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            jne L0041fe3f
    L0041fe1d:
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L0041fe3b
            fld dword ptr [esp + 0x10]
            fstp dword ptr [edx + 0x40]
            add esp, 8
            ret 0x14
    L0041fe3b:
            fld dword ptr [esp + 0xc]
    L0041fe3f:
            fstp dword ptr [edx + 0x40]
            add esp, 8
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
