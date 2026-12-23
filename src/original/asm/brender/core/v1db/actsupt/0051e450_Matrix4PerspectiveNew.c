/* Original assembly of Matrix4PerspectiveNew. actsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051e450
void C2_NAKED C2_HOOK_STDCALL Matrix4PerspectiveNew(br_matrix4* mat, br_angle field_of_view, br_scalar aspect, br_scalar hither, br_scalar yon, br_scalar origin_x, br_scalar origin_y) {
    __asm {
            mov dx, word ptr [esp + 8]
            mov eax, dword ptr [esp + 4]
            shr dx, 1
            and edx, 0xffff
            xor ecx, ecx
            mov dword ptr [esp + 8], edx
            mov dword ptr [eax + 4], ecx
            fild dword ptr [esp + 8]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058b758]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x10]
            fld st(1)
            fld st(2)
            fxch st(1)
            fcos
            mov dword ptr [eax + 8], ecx
            mov dword ptr [eax + 0xc], ecx
            mov dword ptr [eax + 0x10], ecx
            mov dword ptr [eax + 0x18], ecx
            mov dword ptr [eax + 0x1c], ecx
            mov dword ptr [eax + 0x2c], 0xbf800000
            mov dword ptr [eax + 0x30], ecx
            mov dword ptr [eax + 0x34], ecx
            mov dword ptr [eax + 0x3c], ecx
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 8]
            fdivp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 8]
            fxch st(1)
            fdiv dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fdiv dword ptr [esp + 0xc]
            fxch st(3)
            fdiv dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b760]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x14]
            fxch st(6)
            _emit 0xd9
        _emit 0x18
            fxch st(1)
            fchs
            fxch st(1)
            fchs
            fxch st(5)
            fstp dword ptr [eax + 0x14]
            fxch st(2)
            fstp dword ptr [eax + 0x28]
            fstp dword ptr [eax + 0x38]
            fstp dword ptr [eax + 0x20]
            fxch st(1)
            fstp dword ptr [eax + 0x24]
            fstp st(0)
            ret 0x1c
            nop
            nop
    }
}
