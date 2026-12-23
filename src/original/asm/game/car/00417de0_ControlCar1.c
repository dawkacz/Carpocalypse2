/* Original assembly of ControlCar1. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00417de0
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar1(tCar_spec* c, undefined4 arg2, br_scalar dt) {
    __asm {
            push ecx
            mov edx, dword ptr [ecx + 0x12d0]
            mov dword ptr [ecx + 0x12b8], 0
            test edx, 0x40000
            je L00417e0b
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fstp dword ptr [ecx + 0x12b8]
    L00417e0b:
            test edx, 0x80000
            je L00417e27
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fchs
            fstp dword ptr [ecx + 0x12b8]
    L00417e27:
            test edx, 0x10000
            je L00417ec2
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417e62
            fld dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_00589718]
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x1254]
            jmp L00417ec2
    L00417e62:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fld st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 8]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [ecx + 0x1254]
            fstp dword ptr [ecx + 0x1254]
            fstp st(0)
    L00417ec2:
            test edx, 0x20000
            je L00417f5d
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417efd
            fld dword ptr [esp + 8]
            fmul qword ptr [gMatchDouble_00589748]
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x1254]
            jmp L00417f5d
    L00417efd:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fld st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 8]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fsubr dword ptr [ecx + 0x1254]
            fstp dword ptr [ecx + 0x1254]
            fstp st(0)
    L00417f5d:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [ecx + 0x1258]
            fnstsw ax
            test ah, 0x41
            jne L00417f7c
            mov edx, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], edx
    L00417f7c:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00417f9f
            fstp dword ptr [ecx + 0x1254]
            pop ecx
            ret 4
    L00417f9f:
            fstp st(0)
            pop ecx
            ret 4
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
