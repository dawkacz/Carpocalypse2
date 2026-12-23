/* Original assembly of CalcRenderBoundsCentre. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00451bd0
void C2_NAKED C2_HOOK_FASTCALL CalcRenderBoundsCentre(void) {
    __asm {
            fld dword ptr [gCamera_to_world+0x18]
            fld dword ptr [gCamera_to_world+0x1c]
            fld dword ptr [gCamera_to_world+0x20]
            fxch st(2)
            fchs
            fxch st(1)
            fchs
            fld st(1)
            fmul st(0), st(2)
            fld st(1)
            fmul st(0), st(2)
            fxch st(4)
            fchs
            fld st(0)
            fmul st(0), st(1)
            fxch st(5)
            faddp st(2), st(0)
            fxch st(4)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_00589de4]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L00451c2d
            fdivr qword ptr [gMatchDouble_00589de8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L00451c47
    L00451c2d:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gMatchFloat_00589dc8]
            fld dword ptr [gDrone_render_zero]
            fld dword ptr [gDrone_render_zero]
    L00451c47:
            fld st(0)
            fxch st(3)
            fmul dword ptr [gMatchFloat_00589e60]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589e60]
            fxch st(3)
            fmul dword ptr [gMatchFloat_00589e60]
            fxch st(2)
            fadd dword ptr [gCamera_to_world+0x24]
            fxch st(3)
            fadd dword ptr [gCamera_to_world+0x28]
            fxch st(2)
            fadd dword ptr [gCamera_to_world+0x2c]
            fxch st(3)
            fstp dword ptr [gRender_bounds_centre]
            fxch st(1)
            fstp dword ptr [gRender_bounds_centre+0x4]
            fxch st(1)
            fstp dword ptr [gRender_bounds_centre+0x8]
            fstp st(0)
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
