/* Original assembly of BrMatrix34Inverse. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00532bd0
br_scalar C2_NAKED C2_HOOK_CDECL BrMatrix34Inverse(br_matrix34* B, const br_matrix34* A) {
    __asm {
            push ecx
            mov ecx, dword ptr [esp + 0xc]
            fld dword ptr [ecx + 0x10]
            _emit 0xd8
        _emit 0x09
            fmul dword ptr [ecx + 0x20]
            _emit 0xd9
        _emit 0x05
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            _emit 0xd9
        _emit 0x05
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x1d
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00532c08
            fld dword ptr [esp + 0xc]
            jmp L00532c12
    L00532c08:
            fstp st(0)
            fld dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
    L00532c12:
            fld dword ptr [ecx + 0x14]
            fmul dword ptr [ecx + 4]
            fmul dword ptr [ecx + 0x18]
            _emit 0xd8
        _emit 0x15
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00532c2c
            faddp st(1), st(0)
            jmp L00532c2e
    L00532c2c:
            faddp st(2), st(0)
    L00532c2e:
            fld dword ptr [ecx + 8]
            fmul dword ptr [ecx + 0xc]
            fmul dword ptr [ecx + 0x1c]
            _emit 0xd8
        _emit 0x15
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00532c48
            faddp st(1), st(0)
            jmp L00532c4a
    L00532c48:
            faddp st(2), st(0)
    L00532c4a:
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x10]
            fmulp st(1), st(0)
            fmul dword ptr [ecx + 0x18]
            fchs
            _emit 0xd8
        _emit 0x15
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00532c68
            faddp st(1), st(0)
            jmp L00532c6a
    L00532c68:
            faddp st(2), st(0)
    L00532c6a:
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 4]
            fmulp st(1), st(0)
            fmul dword ptr [ecx + 0x20]
            fchs
            _emit 0xd8
        _emit 0x15
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00532c88
            faddp st(1), st(0)
            jmp L00532c8a
    L00532c88:
            faddp st(2), st(0)
    L00532c8a:
            fld dword ptr [ecx + 0x14]
            _emit 0xd8
        _emit 0x09
            fmul dword ptr [ecx + 0x1c]
            fchs
            _emit 0xd8
        _emit 0x15
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00532ca5
            faddp st(1), st(0)
            jmp L00532ca7
    L00532ca5:
            faddp st(2), st(0)
    L00532ca7:
            fld st(1)
            fadd st(0), st(1)
            fst dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x1d
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fld dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L00532cc2
            fchs
    L00532cc2:
            fcomp dword ptr [gMatchFloat_0058b8c0]
            fnstsw ax
            test ah, 0x41
            je L00532cdb
            fstp st(0)
            fstp st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            pop ecx
            ret
    L00532cdb:
            fsubrp st(1), st(0)
            fdivr dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x15
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L00532cf0
            fchs
    L00532cf0:
            fcomp dword ptr [gMatchFloat_0058b8c4]
            fnstsw ax
            test ah, 1
            je L00532d05
            _emit 0xd9
        _emit 0x05
        _emit 0xbc
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            pop ecx
            ret
    L00532d05:
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fdiv dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 8]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 0x1c]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 0x20]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x18]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 0x20]
            fxch st(3)
            fchs
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x20]
            fxch st(1)
            fchs
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmul dword ptr [ecx + 0x18]
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x10]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fchs
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x1c]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x10]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fchs
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 8]
            fxch st(1)
            fchs
            fld dword ptr [ecx + 0xc]
            fxch st(1)
            fmul dword ptr [ecx + 0x14]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x14]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x10]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fchs
            fmul dword ptr [ecx + 0xc]
            faddp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x20]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x28]
            fxch st(2)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            fmul dword ptr [eax + 0x18]
            fxch st(2)
            fmul dword ptr [eax + 0xc]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [eax + 0x24]
            fstp st(0)
            fld dword ptr [ecx + 0x24]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [eax + 0x10]
            fld dword ptr [ecx + 0x2c]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x1c]
            fld dword ptr [eax + 8]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [eax + 0x14]
            fxch st(2)
            fchs
            fstp dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [ecx + 0x28]
            fld dword ptr [ecx + 0x2c]
            fxch st(3)
            fmulp st(2), st(0)
            fld dword ptr [eax + 0x20]
            fxch st(1)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esp + 0xc]
            fxch st(2)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [eax + 0x2c]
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
            nop
            nop
    }
}
