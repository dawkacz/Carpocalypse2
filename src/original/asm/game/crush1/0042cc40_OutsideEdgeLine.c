/* Original assembly of OutsideEdgeLine. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042cc40
int C2_NAKED C2_HOOK_FASTCALL OutsideEdgeLine(const br_vector3* pPoint, const br_vector3* pA, const br_vector3* pDirection, const br_vector3* pInside) {
    __asm {
            sub esp, 0x1c
            push esi
            mov esi, dword ptr [esp + 0x24]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0042ccb5
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            jmp L0042cccf
    L0042ccb5:
            fstp st(0)
            mov dword ptr [esp + 8], 0x3f800000
            mov dword ptr [esp + 0xc], 0
            mov dword ptr [esp + 0x10], 0
    L0042cccf:
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fsub dword ptr [edx + 8]
            fxch st(1)
            fsub dword ptr [edx]
            fxch st(2)
            fsub dword ptr [edx + 4]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0xc]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fadd dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fadd st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 8]
            mov eax, dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x18]
            fld dword ptr [eax]
            fxch st(2)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 0x14]
            fxch st(4)
            fsub dword ptr [esp + 8]
            fld dword ptr [eax + 4]
            fxch st(5)
            fstp dword ptr [esp + 0x28]
            fxch st(3)
            fadd dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fsub dword ptr [edx]
            fxch st(4)
            fsub dword ptr [edx + 4]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fsub dword ptr [esp + 0xc]
            fxch st(1)
            fadd dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(3)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [edx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0042cdea
            mov eax, 1
            pop esi
            add esp, 0x1c
            ret 8
    L0042cdea:
            xor eax, eax
            pop esi
            add esp, 0x1c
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
            nop
            nop
    }
}
