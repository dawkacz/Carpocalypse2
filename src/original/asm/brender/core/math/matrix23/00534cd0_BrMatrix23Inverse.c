/* Original assembly of BrMatrix23Inverse. matrix23.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534cd0
br_scalar C2_NAKED C2_HOOK_CDECL BrMatrix23Inverse(br_matrix23* B, const br_matrix23* A) {
    __asm {
            push ecx
            mov ecx, dword ptr [esp + 0xc]
            fld dword ptr [ecx + 0xc]
            _emit 0xd8
        _emit 0x09
            fld dword ptr [gMatchData_0058b8f8]
            fld dword ptr [gMatchData_0058b8f8]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchData_0058b8f8]
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L00534d03
            fld dword ptr [esp + 0xc]
            jmp L00534d0d
    L00534d03:
            fstp st(0)
            fld dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
    L00534d0d:
            fld dword ptr [ecx + 8]
            fchs
            fmul dword ptr [ecx + 4]
            fcom dword ptr [gMatchData_0058b8f8]
            fnstsw ax
            test ah, 1
            jne L00534d2a
            fxch st(1)
            fadd st(0), st(1)
            fxch st(1)
            jmp L00534d30
    L00534d2a:
            fxch st(2)
            fadd st(0), st(2)
            fxch st(2)
    L00534d30:
            fstp st(0)
            fld st(1)
            fadd st(0), st(1)
            fst dword ptr [esp + 0xc]
            fabs
            fcomp dword ptr [gMatchFloat_0058b8fc]
            fnstsw ax
            test ah, 0x41
            je L00534d55
            fstp st(0)
            fstp st(0)
            fld dword ptr [gMatchData_0058b8f8]
            pop ecx
            ret
    L00534d55:
            fsub st(0), st(1)
            fdivr dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchFloat_0058b900]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00534d72
            fld dword ptr [gMatchData_0058b8f8]
            pop ecx
            ret
    L00534d72:
            fld dword ptr [esp + 0xc]
            fdivr qword ptr [gMatchDouble_0058b908]
            mov eax, dword ptr [esp + 8]
            fld dword ptr [ecx + 0xc]
            fmul st(0), st(1)
            fld st(1)
            fld dword ptr [esp + 0xc]
            fxch st(2)
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 4]
            fmul st(0), st(2)
            fchs
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fmul st(0), st(2)
            fchs
            fstp dword ptr [eax + 8]
            _emit 0xd8
        _emit 0x09
            fstp dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x10]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0xc]
            fsubp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x10]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x14]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmulp st(2), st(0)
            fsubp st(1), st(0)
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x14]
            fstp st(0)
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
