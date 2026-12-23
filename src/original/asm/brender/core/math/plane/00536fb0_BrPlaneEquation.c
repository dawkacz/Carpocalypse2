/* Original assembly of BrPlaneEquation. plane.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00536fb0
br_int_32 C2_NAKED C2_HOOK_CDECL BrPlaneEquation(br_vector4* eqn, const br_vector3* v0, const br_vector3* v1, const br_vector3* v2) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [esp + 0x28]
            push esi
            mov esi, dword ptr [esp + 0x24]
            push ecx
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            mov eax, dword ptr [esp + 0x2c]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x26
            fstp dword ptr [esp + 8]
            fxch st(4)
            _emit 0xd8
        _emit 0x26
            fxch st(3)
            fsub dword ptr [esi + 4]
            fxch st(2)
            fsub dword ptr [esi + 8]
            fxch st(4)
            fsub dword ptr [esi + 4]
            fxch st(1)
            fsub dword ptr [esi + 8]
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(4)
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(4)
            fmul dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            fxch st(2)
            fsubp st(3), st(0)
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(3)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call BrFloatSqrt
            fcom dword ptr [gMatchData_0058b95c]
            add esp, 4
            fnstsw ax
            test ah, 0x40
            jne L005370a3
            fdivr dword ptr [gMatchFloat_0058b960]
            fld st(0)
            fld st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            jmp L005370b5
    L005370a3:
            fld dword ptr [gMatchData_0058b95c]
            fld dword ptr [gMatchData_0058b95c]
            fld dword ptr [gMatchFloat_0058b960]
    L005370b5:
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fld st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(2)
            faddp st(1), st(0)
            fxch st(5)
            fcomp dword ptr [gMatchData_0058b95c]
            faddp st(4), st(0)
            fxch st(3)
            fnstsw ax
            fst dword ptr [esp + 0x2c]
            test ah, 0x40
            mov eax, dword ptr [esp + 0x20]
            fxch st(2)
            _emit 0xd9
        _emit 0x18
            fstp dword ptr [eax + 4]
            fxch st(1)
            fstp dword ptr [eax + 8]
            fstp dword ptr [eax + 0xc]
            je L00537101
            mov eax, 1
            pop esi
            add esp, 0x18
            ret
    L00537101:
            xor eax, eax
            pop esi
            add esp, 0x18
            ret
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
