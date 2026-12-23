/* Original assembly of DRMatrix34RotateCos. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040aed0
void C2_NAKED C2_HOOK_FASTCALL DRMatrix34RotateCos(br_matrix34* pDest, const br_vector3* pAxis, float pCosA) {
    __asm {
            fld dword ptr [esp + 4]
            fcomp dword ptr [gMatchFloat_00589364]
            sub esp, 0x10
            fnstsw ax
            test ah, 1
            je L0040aeee
            mov dword ptr [esp + 0x14], 0xbf800000
            jmp L0040af07
    L0040aeee:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_0058935c]
            fnstsw ax
            test ah, 0x41
            jne L0040af07
            mov dword ptr [esp + 0x14], 0x3f800000
    L0040af07:
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [gFloat_0058935c]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fsubr dword ptr [gFloat_0058935c]
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fsqrt
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fxch st(3)
            fstp dword ptr [esp + 4]
            fxch st(4)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fld dword ptr [edx + 4]
            fxch st(4)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(4)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 4]
            fxch st(3)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(5)
            fld st(4)
            fxch st(3)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(4)
            fst dword ptr [esp + 8]
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(4)
            fsub dword ptr [esp + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fadd dword ptr [esp + 0x14]
            fld dword ptr [edx + 8]
            fmul dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x02
            fxch st(1)
            fmul st(0), st(7)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(3)
            fstp dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [ecx + 8]
            fstp dword ptr [ecx + 0xc]
            fld dword ptr [edx + 4]
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 8]
            xor eax, eax
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [ecx + 0x10]
            fld dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fadd dword ptr [esp + 0xc]
            fxch st(1)
            fadd st(0), st(3)
            fxch st(2)
            fsub dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [ecx + 0x14]
            fxch st(1)
            fstp dword ptr [ecx + 0x18]
            fstp dword ptr [ecx + 0x1c]
            fstp st(0)
            fld dword ptr [edx + 8]
            fld st(0)
            fmul st(0), st(1)
            mov dword ptr [ecx + 0x2c], eax
            mov dword ptr [ecx + 0x28], eax
            mov dword ptr [ecx + 0x24], eax
            fmul st(0), st(2)
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [ecx + 0x20]
            fstp st(0)
            fstp st(0)
            add esp, 0x10
            ret 4
            nop
            nop
    }
}
