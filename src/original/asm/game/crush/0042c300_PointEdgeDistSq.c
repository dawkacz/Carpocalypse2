/* Original assembly of PointEdgeDistSq. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042c300
float C2_NAKED C2_HOOK_FASTCALL PointEdgeDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [eax + 4]
            fld dword ptr [eax]
            fsub dword ptr [edx]
            fld dword ptr [eax + 8]
            fxch st(2)
            fsub dword ptr [edx + 4]
            fxch st(2)
            fsub dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld st(3)
            fxch st(5)
            fst dword ptr [esp + 4]
            fxch st(3)
            fst dword ptr [esp + 8]
            fxch st(2)
            fsub dword ptr [edx + 4]
            fmul dword ptr [esp + 4]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fmul dword ptr [esp + 8]
            faddp st(1), st(0)
            fld dword ptr [ecx]
            fsub dword ptr [edx]
            fmul st(0), st(4)
            faddp st(1), st(0)
            fxch st(4)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L0042c37c
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L0042c391
    L0042c37c:
            fcom dword ptr [gFLOAT_00589a54]
            fnstsw ax
            test ah, 0x41
            jne L0042c391
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
    L0042c391:
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(3), st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(3)
            fadd dword ptr [edx]
            fxch st(1)
            fadd dword ptr [edx + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx]
            fxch st(5)
            fadd dword ptr [edx + 8]
            fld dword ptr [ecx + 8]
            fxch st(4)
            fxch st(6)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(3)
            fsub st(0), st(6)
            fxch st(2)
            fstp dword ptr [esp + 4]
            fxch st(2)
            fstp dword ptr [esp + 8]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 4]
            fxch st(2)
            fsub dword ptr [esp + 8]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp st(2)
            fstp st(0)
            add esp, 0xc
            ret 4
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
