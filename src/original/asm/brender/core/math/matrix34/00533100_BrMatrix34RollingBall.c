/* Original assembly of BrMatrix34RollingBall. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00533100
void C2_NAKED C2_HOOK_CDECL BrMatrix34RollingBall(br_matrix34* mat, int dx, int dy, int radius) {
    __asm {
            push ecx
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fst dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x1d
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            je L0053316c
            mov eax, dword ptr [esp + 8]
            mov edx, 0x3f800000
            xor ecx, ecx
            mov dword ptr [eax], edx
            mov dword ptr [eax + 4], ecx
            mov dword ptr [eax + 8], ecx
            mov dword ptr [eax + 0xc], ecx
            mov dword ptr [eax + 0x10], edx
            mov dword ptr [eax + 0x14], ecx
            mov dword ptr [eax + 0x18], ecx
            mov dword ptr [eax + 0x1c], ecx
            mov dword ptr [eax + 0x20], edx
            mov dword ptr [eax + 0x24], ecx
            mov dword ptr [eax + 0x28], ecx
            mov dword ptr [eax + 0x2c], ecx
            pop ecx
            ret
    L0053316c:
            fild dword ptr [esp + 0x14]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fld st(1)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0xc]
            fxch st(2)
            mov eax, dword ptr [esp + 8]
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fdiv dword ptr [esp + 0xc]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(2)
            fdiv dword ptr [esp + 0xc]
            fxch st(1)
            fdiv dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fxch st(4)
            fchs
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(3)
            fstp st(6)
            fxch st(4)
            fsub st(0), st(5)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(4)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fchs
            fxch st(4)
            fst dword ptr [esp + 0xc]
            fld dword ptr [esp + 0xc]
            fxch st(3)
            fadd st(0), st(6)
            _emit 0xd9
        _emit 0x18
            fxch st(4)
            fst dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fxch st(4)
            fstp dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [eax + 0x18]
            fxch st(1)
            fadd st(0), st(5)
            fxch st(4)
            fchs
            fxch st(1)
            fchs
            fxch st(2)
            fstp dword ptr [eax + 4]
            fxch st(3)
            fstp dword ptr [eax + 0x10]
            mov ecx, dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [eax + 0x1c]
            fxch st(1)
            fstp dword ptr [eax + 8]
            mov dword ptr [eax + 0xc], ecx
            xor ecx, ecx
            fstp dword ptr [eax + 0x14]
            fstp dword ptr [eax + 0x20]
            mov dword ptr [eax + 0x24], ecx
            mov dword ptr [eax + 0x28], ecx
            mov dword ptr [eax + 0x2c], ecx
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
    }
}
