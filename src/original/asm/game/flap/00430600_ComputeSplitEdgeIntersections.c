/* Original assembly of ComputeSplitEdgeIntersections. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00430600
void C2_NAKED C2_HOOK_FASTCALL ComputeSplitEdgeIntersections(br_vector3* pPositive_intersection, br_vector3* pNegative_intersection, const br_vector3* pPositive_point, const br_vector3* pNegative_point, float pPositive_distance, float pNegative_distance) {
    __asm {
            sub esp, 0x18
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [gFLOAT_00589aa0]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gFLOAT_00589aa4]
            fxch st(1)
            fdiv st(0), st(2)
            fxch st(1)
            mov eax, dword ptr [esp + 0x20]
            push esi
            mov esi, dword ptr [esp + 0x20]
            fdivrp st(2), st(0)
            fld dword ptr [gFLOAT_00589a54]
            fxch st(1)
            fchs
            fstp dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x28]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(4)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esi]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 8]
            fld dword ptr [esp + 0x28]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [eax]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [esp + 8]
            fxch st(2)
            fadd dword ptr [esp + 0xc]
            fld dword ptr [gFLOAT_00589a54]
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            fstp dword ptr [ecx]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(3)
            fchs
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fsub st(0), st(3)
            fxch st(1)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fld dword ptr [esi]
            fmul st(0), st(3)
            fxch st(4)
            fmul dword ptr [eax]
            fxch st(2)
            fxch st(4)
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(4)
            fadd dword ptr [esp + 8]
            fxch st(4)
            fadd dword ptr [esp + 0xc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(3)
            fstp dword ptr [edx + 4]
            fstp dword ptr [edx + 8]
            fxch st(1)
            fstp dword ptr [edx]
            fstp st(0)
            pop esi
            add esp, 0x18
            ret 0x10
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
            nop
    }
}
