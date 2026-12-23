/* Original assembly of CalcGraphicalWheelStuff. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004157e0
void C2_NAKED C2_HOOK_FASTCALL CalcGraphicalWheelStuff(tCar_spec* pCar) {
    __asm {
            fld dword ptr [ecx + 0x122c]
            fld dword ptr [ecx + 0x1260]
            fadd dword ptr [ecx + 0x1254]
            fxch st(1)
            fsub dword ptr [ecx + 0x1244]
            fld1
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [ecx + 0x1228]
            fld dword ptr [ecx + 0x1234]
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fpatan
            fld dword ptr [ecx + 0x1240]
            fld dword ptr [ecx + 0x124c]
            fxch st(3)
            fsub dword ptr [ecx + 0x1264]
            fxch st(4)
            fsub dword ptr [ecx + 0x1268]
            fxch st(1)
            fsub dword ptr [ecx + 0x126c]
            fxch st(3)
            fsub dword ptr [ecx + 0x1270]
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589680]
            fxch st(4)
            fmul qword ptr [gDouble_00589688]
            fxch st(1)
            fmul qword ptr [gDouble_00589688]
            fxch st(3)
            fmul qword ptr [gDouble_00589688]
            fxch st(2)
            fmul qword ptr [gDouble_00589688]
            fxch st(4)
            fstp dword ptr [ecx + 0x4a0]
            fstp dword ptr [ecx + 0x4b0]
            fxch st(1)
            fstp dword ptr [ecx + 0x4b4]
            fstp dword ptr [ecx + 0x4a8]
            fstp dword ptr [ecx + 0x4ac]
            jmp PipeSingleGraphicalWheelStuff
            nop
    }
}
