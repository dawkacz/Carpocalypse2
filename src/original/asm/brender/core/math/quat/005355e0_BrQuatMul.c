/* Original assembly of BrQuatMul. quat.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005355e0
C2_NAKED br_quat* C2_HOOK_CDECL BrQuatMul(br_quat* q, const br_quat* l, const br_quat* r) {
    __asm {
            sub esp, 0x14
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x20]
            fld dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0xc]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [eax + 0xc]
            fxch st(4)
            _emit 0xd8
        _emit 0x00
            fld dword ptr [ecx + 0xc]
            fxch st(4)
            _emit 0xd8
        _emit 0x01
            fmulp st(1), st(0)
            fstp dword ptr [esp + 8]
            fld dword ptr [eax + 0xc]
            fxch st(2)
            _emit 0xd8
        _emit 0x20
            fld dword ptr [ecx + 8]
            fadd dword ptr [ecx + 4]
            fmulp st(1), st(0)
            fstp dword ptr [esp + 0xc]
            fld dword ptr [ecx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fld dword ptr [eax + 4]
            fadd dword ptr [eax + 8]
            fmulp st(1), st(0)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x01
            fld dword ptr [eax + 4]
            fxch st(2)
            _emit 0xd8
        _emit 0x00
            fmulp st(1), st(0)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fld dword ptr [ecx + 8]
            fxch st(4)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0xc]
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fsub dword ptr [eax + 4]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fstp dword ptr [esp + 4]
            fadd dword ptr [ecx + 8]
            fmulp st(1), st(0)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esp + 4]
            fxch st(2)
            _emit 0xd8
        _emit 0x29
            fxch st(1)
            _emit 0xd8
        _emit 0x20
            fxch st(2)
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fmulp st(1), st(0)
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [ecx + 4]
            fxch st(4)
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 8]
            fxch st(3)
            fadd dword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_0058b918]
            fld st(0)
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(3)
            fsubp st(4), st(0)
            fxch st(3)
            fmulp st(1), st(0)
            fxch st(2)
            fadd dword ptr [esp + 8]
            fld st(1)
            fadd dword ptr [esp + 0xc]
            fxch st(3)
            fadd st(0), st(2)
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(3)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fadd dword ptr [esp + 0x10]
            fxch st(3)
            mov eax, dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x18
            fxch st(1)
            fstp dword ptr [eax + 0xc]
            fxch st(1)
            fsub dword ptr [esp + 4]
            fxch st(1)
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            add esp, 0x14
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
            nop
            nop
            nop
    }
}
