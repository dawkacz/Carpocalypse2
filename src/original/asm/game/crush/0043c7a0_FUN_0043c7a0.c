/* Original assembly of FUN_0043c7a0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043c7a0
void C2_NAKED C2_HOOK_FASTCALL FUN_0043c7a0(br_vector3* pVertex, int pCount, float* pVectors, br_vector3* pDirection, br_scalar pForce, tU32 pFlags, const tCar_crush_limits* pLimits, int pFound) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [gMax_crush_dist_sq]
            push ebx
            push esi
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0xc], eax
            mov ecx, dword ptr [esp + 0x20]
            push ecx
            mov ecx, edi
            call DistSq
            fcom dword ptr [gMax_crush_dist_sq]
            fnstsw ax
            test ah, 0x41
            jne L0043c7d4
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L0043c7e0
    L0043c7d4:
            fdiv dword ptr [esp + 0xc]
            fsqrt
            fsubr dword ptr [gFLOAT_00589a54]
    L0043c7e0:
            fcom dword ptr [gCrushZero]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [gForce_to_movement_factor]
            fnstsw ax
            test ah, 0x40
            jne L0043c91e
            mov ebx, dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x03
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            fmulp st(1), st(0)
            fnstsw ax
            test ah, 0x41
            jne L0043c816
            xor ecx, ecx
            jmp L0043c832
    L0043c816:
            fld dword ptr [ebx + 4]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov ecx, 1
            fnstsw ax
            test ah, 0x41
            je L0043c832
            mov ecx, 2
    L0043c832:
            fld dword ptr [ebx + ecx*4]
            fld dword ptr [edi + ecx*4]
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0043c84e
            mov eax, 1
            jmp L0043c850
    L0043c84e:
            xor eax, eax
    L0043c850:
            mov edx, dword ptr [esp + 0x2c]
            lea esi, [ecx + ecx]
            and edx, 0xffff
            lea ecx, [esi + eax]
            mov eax, dword ptr [esp + 0x34]
            shl ecx, 1
            shr edx, cl
            and edx, 3
            cmp edx, eax
            jle L0043c87d
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L0043c8d9
    L0043c87d:
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L0043c893
            mov eax, 1
            jmp L0043c895
    L0043c893:
            xor eax, eax
    L0043c895:
            add esi, eax
            mov eax, dword ptr [esp + 0x30]
            lea edx, [edx + esi*4]
            fld dword ptr [eax + edx*4]
            fsub st(0), st(1)
            fdiv st(0), st(2)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L0043c8c8
            fstp st(0)
            fld dword ptr [gCrushZero]
            jmp L0043c8d9
    L0043c8c8:
            fcom dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L0043c8d9
            fstp st(0)
            fld dword ptr [esp + 0x20]
    L0043c8d9:
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L0043c920
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [edi + 4]
            fxch st(2)
            fadd dword ptr [edi + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x07
            fxch st(2)
            fstp dword ptr [edi + 4]
            fstp dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x1f
            jmp L0043c922
    L0043c91e:
            fstp st(0)
    L0043c920:
            fstp st(0)
    L0043c922:
            mov ecx, edi
            call DRVector3TestForNan
            test eax, eax
            je L0043c937
            mov ecx, 0x58fbcc
            call PDEnterDebugger
    L0043c937:
            pop edi
            pop esi
            pop ebx
            add esp, 0x10
            ret 0x18
    }
}
