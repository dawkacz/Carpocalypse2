/* Original assembly of NormalSideOfPlane. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00515700
int C2_NAKED C2_HOOK_FASTCALL NormalSideOfPlane(br_vector3* pPoint, br_vector3* pNormal, br_scalar pD) {
    __asm {
            sub esp, 8
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 8]
            fxch st(4)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(3)
            fst dword ptr [esp + 4]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [ecx + 4]
            fxch st(4)
            fmulp st(6), st(0)
            _emit 0xd9
        _emit 0x02
            fxch st(3)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(5), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fld st(2)
            fxch st(1)
            faddp st(5), st(0)
            fxch st(3)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(4)
            fsub dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            faddp st(4), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fmulp st(1), st(0)
            fcomp dword ptr [gFloatZero_0058b280]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L00515777
            mov eax, 1
            add esp, 8
            ret 4
    L00515777:
            xor eax, eax
            add esp, 8
            ret 4
    }
}
