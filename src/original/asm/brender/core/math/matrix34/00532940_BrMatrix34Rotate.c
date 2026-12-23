/* Original assembly of BrMatrix34Rotate. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00532940
void C2_NAKED C2_HOOK_CDECL BrMatrix34Rotate(br_matrix34* mat, br_angle r, const br_vector3* a) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x24]
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            _emit 0xd9
        _emit 0x05
        _emit 0xb8
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            _emit 0xdc
        _emit 0x0d
        _emit 0xb0
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            fcos
            fld st(3)
            fsin
            fst dword ptr [esp + 0x20]
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(4)
            _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
            fld dword ptr [ecx + 8]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            _emit 0xd8
        _emit 0x09
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fmulp st(4), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0xc]
            fxch st(5)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fld dword ptr [ecx + 4]
            fxch st(5)
            _emit 0xd8
        _emit 0x09
            fstp dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 4]
            fxch st(4)
            fmul dword ptr [esp + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(4)
            fst dword ptr [esp + 8]
            fadd dword ptr [esp + 0x20]
            fxch st(5)
            fsub dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x20]
            fxch st(3)
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(4)
            mov eax, dword ptr [esp + 0x1c]
            fstp dword ptr [eax + 4]
            fxch st(2)
            fstp dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [eax + 0xc]
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            fstp st(0)
            fld dword ptr [ecx + 4]
            fld st(0)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fadd dword ptr [esp + 0xc]
            fxch st(3)
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(3)
            fstp dword ptr [eax + 0x14]
            fxch st(1)
            fstp dword ptr [eax + 0x18]
            fstp dword ptr [eax + 0x1c]
            fstp dword ptr [eax + 0x10]
            fstp st(0)
            fld dword ptr [ecx + 8]
            fld st(0)
            fmul st(0), st(1)
            xor ecx, ecx
            mov dword ptr [eax + 0x2c], ecx
            mov dword ptr [eax + 0x28], ecx
            fmul dword ptr [esp + 0x24]
            mov dword ptr [eax + 0x24], ecx
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fstp dword ptr [eax + 0x20]
            fstp st(0)
            add esp, 0x18
            ret
            nop
            nop
            nop
    }
}
