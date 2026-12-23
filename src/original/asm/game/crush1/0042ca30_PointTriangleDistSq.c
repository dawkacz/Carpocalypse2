/* Original assembly of PointTriangleDistSq. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042ca30
float C2_NAKED C2_HOOK_FASTCALL PointTriangleDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB, const br_vector3* pC) {
    __asm {
            sub esp, 0x30
            push ebx
            mov ebx, dword ptr [esp + 0x3c]
            push ebp
            push esi
            fld dword ptr [ebx]
            push edi
            mov edi, dword ptr [esp + 0x44]
            mov esi, edx
            mov ebp, ecx
            fld dword ptr [edi]
            fxch st(1)
            fsub dword ptr [edi]
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fxch st(3)
            fsub dword ptr [esi]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fsub dword ptr [edi + 4]
            fxch st(4)
            fsub dword ptr [edi + 8]
            fxch st(2)
            fsub dword ptr [esi + 4]
            fxch st(1)
            fsub dword ptr [esi + 8]
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fsubp st(2), st(0)
            fld dword ptr [esi]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            fsub dword ptr [ebx]
            fld dword ptr [esi + 4]
            fsub dword ptr [ebx + 4]
            fld dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x20]
            fxch st(4)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [ebx + 8]
            fstp dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fsubp st(5), st(0)
            fld st(4)
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0042cb2e
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmulp st(3), st(0)
            fmulp st(1), st(0)
            jmp L0042cb48
    L0042cb2e:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
            fld dword ptr [gCrushZero]
            fld dword ptr [gCrushZero]
    L0042cb48:
            fld dword ptr [ebp + 8]
            fld dword ptr [ebp + 4]
            fsub dword ptr [esi + 4]
            fxch st(1)
            fsub dword ptr [esi + 8]
            fld dword ptr [ebp]
            fsub dword ptr [esi]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            lea eax, [esp + 0x10]
            push ebx
            push eax
            mov edx, esi
            fst dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x50]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fsubr dword ptr [ebp]
            fxch st(2)
            fsubr dword ptr [ebp + 4]
            fxch st(1)
            fsubr dword ptr [ebp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            lea ecx, [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            call OutsideEdgeLine
            test eax, eax
            je L0042cbd3
            push edi
            mov edx, esi
            mov ecx, ebp
            call PointEdgeDistSq
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
    L0042cbd3:
            lea ecx, [esp + 0x1c]
            push esi
            push ecx
            mov edx, edi
            lea ecx, [esp + 0x30]
            call OutsideEdgeLine
            test eax, eax
            je L0042cbfc
            push ebx
            mov edx, edi
            mov ecx, ebp
            call PointEdgeDistSq
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
    L0042cbfc:
            lea edx, [esp + 0x34]
            push edi
            push edx
            mov edx, esi
            lea ecx, [esp + 0x30]
            call OutsideEdgeLine
            test eax, eax
            je L0042cc25
            push ebx
            mov edx, esi
            mov ecx, ebp
            call PointEdgeDistSq
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
    L0042cc25:
            fld dword ptr [esp + 0x48]
            fmul dword ptr [esp + 0x48]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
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
    }
}
