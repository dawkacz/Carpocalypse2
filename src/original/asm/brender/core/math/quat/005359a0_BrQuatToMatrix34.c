/* Original assembly of BrQuatToMatrix34. quat.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005359a0
C2_NAKED br_matrix34* C2_HOOK_CDECL BrQuatToMatrix34(br_matrix34* mat, const br_quat* q) {
    __asm {
            sub esp, 0x1c
            mov eax, dword ptr [esp + 0x24]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fadd st(0), st(0)
            fld dword ptr [eax + 8]
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [eax + 4]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fadd st(0), st(0)
            fld dword ptr [eax + 0xc]
            fld st(1)
            fld dword ptr [eax + 0xc]
            fmul st(0), st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 0xc]
            fmul dword ptr [esp + 0x24]
            fstp dword ptr [esp + 4]
            fxch st(2)
            _emit 0xd8
        _emit 0x08
            fxch st(5)
            _emit 0xd8
        _emit 0x08
            fxch st(4)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            fst dword ptr [esp + 8]
            fld dword ptr [eax + 4]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            fxch st(2)
            fadd dword ptr [esp + 0xc]
            fxch st(4)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(4)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fsub dword ptr [esp + 4]
            fxch st(1)
            fadd dword ptr [esp + 0x14]
            fxch st(4)
            fadd dword ptr [esp + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(5)
            fsubr dword ptr [gMatchFloat_0058b91c]
            fxch st(5)
            fstp dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x20]
            xor ecx, ecx
            fxch st(4)
            _emit 0xd9
        _emit 0x18
            fxch st(3)
            fstp dword ptr [eax + 0xc]
            fxch st(1)
            fstp dword ptr [eax + 0x18]
            fxch st(1)
            fstp dword ptr [eax + 4]
            fstp st(0)
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fadd dword ptr [esp + 0x10]
            fxch st(1)
            fadd dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(4)
            fsubr dword ptr [gMatchFloat_0058b91c]
            fxch st(3)
            fsubr dword ptr [gMatchFloat_0058b91c]
            fxch st(3)
            fstp dword ptr [eax + 0x10]
            fstp dword ptr [eax + 0x1c]
            fstp dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [eax + 0x14]
            fstp dword ptr [eax + 0x20]
            mov dword ptr [eax + 0x24], ecx
            mov dword ptr [eax + 0x28], ecx
            mov dword ptr [eax + 0x2c], ecx
            add esp, 0x1c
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
    }
}
