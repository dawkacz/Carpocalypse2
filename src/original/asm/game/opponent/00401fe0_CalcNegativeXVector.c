/* Original assembly of CalcNegativeXVector. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00401fe0
void C2_NAKED C2_HOOK_FASTCALL CalcNegativeXVector(br_vector3* pNegative_x_vector, br_vector3* pStart, br_vector3* pFinish, br_scalar pLength) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x14], 0
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x22
            fld dword ptr [eax + 8]
            fsub dword ptr [edx + 8]
            fld dword ptr [gMatchData_00589310]
            fxch st(2)
            fsubr dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fld st(2)
            fxch st(1)
            fld st(2)
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [eax + 4]
            fsub dword ptr [edx + 4]
            fxch st(1)
            faddp st(2), st(0)
            fld st(2)
            fld st(5)
            fxch st(3)
            fsqrt
            fst dword ptr [esp + 0x14]
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gMatchFloat_00589324]
            fld st(4)
            fxch st(2)
            fstp dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fnstsw ax
            fstp dword ptr [ecx + 8]
            test ah, 0x41
            jne L0040209e
            fld dword ptr [esp + 0x14]
            fdivr qword ptr [gMatchDouble_00589328]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004020b2
    L0040209e:
            fstp st(0)
            fstp st(0)
            xor eax, eax
            mov dword ptr [ecx], 0x3f800000
            fstp st(0)
            mov dword ptr [ecx + 4], eax
            mov dword ptr [ecx + 8], eax
    L004020b2:
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd9
        _emit 0x19
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            add esp, 0x10
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
