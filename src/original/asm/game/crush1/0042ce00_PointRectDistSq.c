/* Original assembly of PointRectDistSq. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042ce00
float C2_NAKED C2_HOOK_FASTCALL PointRectDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB, const br_vector3* pC) {
    __asm {
            sub esp, 0x24
            push esi
            mov esi, dword ptr [esp + 0x30]
            push edi
            mov edi, dword ptr [esp + 0x30]
            fld dword ptr [esi]
            fld dword ptr [edi]
            fxch st(1)
            fsub dword ptr [edx]
            fld dword ptr [esi + 4]
            fld dword ptr [edi + 4]
            fxch st(3)
            fsub dword ptr [edx]
            fxch st(1)
            fsub dword ptr [edx + 4]
            fxch st(3)
            fsub dword ptr [edx + 4]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 8]
            fsub dword ptr [edx + 8]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fxch st(4)
            fst dword ptr [esp + 8]
            fxch st(5)
            fst dword ptr [esp + 0xc]
            fxch st(5)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(4)
            fst dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(1), st(0)
            fabs
            fcomp dword ptr [gFLOAT_00589a7c]
            fnstsw ax
            test ah, 0x41
            jne L0042cf3f
            fstp st(0)
            fld dword ptr [esi]
            fld dword ptr [esi + 4]
            fld dword ptr [edx]
            fld dword ptr [edx + 4]
            fxch st(3)
            fsub dword ptr [edi]
            fxch st(2)
            fsub dword ptr [edi + 4]
            fxch st(1)
            fsub dword ptr [edi]
            fxch st(3)
            fsub dword ptr [edi + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [esi + 8]
            fsub dword ptr [edi + 8]
            fxch st(1)
            fsub dword ptr [edi + 8]
            fxch st(4)
            fst dword ptr [esp + 8]
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fabs
            fcomp dword ptr [gFLOAT_00589a7c]
            fnstsw ax
            test ah, 0x41
            jne L0042cf3d
            fstp st(0)
            fld dword ptr [edx]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edi]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(5)
            fsub dword ptr [esi]
            fxch st(4)
            fsub dword ptr [esi + 4]
            fxch st(3)
            fsub dword ptr [esi + 8]
            fxch st(2)
            fsub dword ptr [esi]
            fxch st(1)
            fsub dword ptr [esi + 4]
            fxch st(5)
            fsub dword ptr [esi + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            mov edx, esi
            fstp dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            jmp L0042cf3f
    L0042cf3d:
            mov edx, edi
    L0042cf3f:
            fld dword ptr [ecx]
            fsub dword ptr [edx]
            fld dword ptr [ecx + 4]
            fsub dword ptr [edx + 4]
            fld dword ptr [ecx + 8]
            fsub dword ptr [edx + 8]
            fld st(3)
            fld dword ptr [esp + 0x18]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fld st(2)
            fxch st(4)
            fmul st(0), st(6)
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fxch st(2)
            fmul st(0), st(6)
            fld dword ptr [esp + 0x20]
            fxch st(5)
            fmul dword ptr [esp + 0x1c]
            faddp st(3), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            faddp st(5), st(0)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(5), st(0)
            fxch st(3)
            fmul dword ptr [esp + 8]
            fld st(2)
            fxch st(5)
            fdivp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fcomp dword ptr [gCrushZero]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fxch st(5)
            fmul dword ptr [esp + 0x10]
            fnstsw ax
            faddp st(4), st(0)
            test ah, 1
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            faddp st(3), st(0)
            fxch st(2)
            fdivp st(1), st(0)
            fstp st(1)
            je L0042cff6
            mov dword ptr [esp + 0x34], 0
            jmp L0042d00f
    L0042cff6:
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gFLOAT_00589a54]
            fnstsw ax
            test ah, 0x41
            jne L0042d00f
            mov dword ptr [esp + 0x34], 0x3f800000
    L0042d00f:
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L0042d026
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L0042d03b
    L0042d026:
            fcom dword ptr [gFLOAT_00589a54]
            fnstsw ax
            test ah, 0x41
            jne L0042d03b
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
    L0042d03b:
            fld st(0)
            fld dword ptr [esp + 0x34]
            fld st(2)
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fxch st(5)
            fmul dword ptr [esp + 8]
            fxch st(5)
            fmul st(0), st(6)
            pop edi
            pop esi
            faddp st(5), st(0)
            fxch st(3)
            fmul dword ptr [esp + 4]
            fld dword ptr [ecx + 4]
            fxch st(5)
            fadd dword ptr [edx]
            fst dword ptr [esp + 0xc]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fadd dword ptr [edx + 4]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [ecx + 8]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fsubr dword ptr [esp + 0x10]
            fxch st(4)
            faddp st(1), st(0)
            fadd dword ptr [edx + 8]
            fxch st(3)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fsubr dword ptr [esp + 0x14]
            fxch st(1)
            fsub dword ptr [ecx]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fstp st(1)
            add esp, 0x24
            ret 8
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
