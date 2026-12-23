/* Original assembly of StationarySphereEdgeCollide. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x0045dea0
void C2_NAKED C2_HOOK_FASTCALL StationarySphereEdgeCollide(const br_vector3* pEdge_start, const br_vector3* pEdge_end, br_vector3* pEdge_direction, br_scalar pEdge_length_squared, const br_vector3* pSphere_end, const tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            push esi
            push edi
            mov edi, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0xc]
            fld dword ptr [edi + 4]
            fld dword ptr [edi]
            fsub dword ptr [ecx]
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fld dword ptr [edi + 8]
            fld dword ptr [esi + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            fxch st(3)
            fmul dword ptr [esi]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esi + 8]
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x14]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            je L0045deff
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], ecx
            jmp L0045df60
    L0045deff:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 1
            jne L0045df26
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [edx]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [eax + 4], ecx
            mov edx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], edx
            jmp L0045df60
    L0045df26:
            fld dword ptr [esi]
            fmul dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x1c]
            fstp dword ptr [eax]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [eax]
            fxch st(1)
            fstp dword ptr [eax + 4]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x14]
            fstp dword ptr [eax + 8]
            fadd dword ptr [ecx]
            fstp dword ptr [eax]
            fld dword ptr [ecx + 4]
            fadd dword ptr [eax + 4]
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fadd dword ptr [eax + 8]
            fstp dword ptr [eax + 8]
    L0045df60:
            fld dword ptr [eax]
            fsub dword ptr [edi]
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x18]
            fstp dword ptr [ecx]
            fld dword ptr [eax + 4]
            fsub dword ptr [edi + 4]
            mov esi, dword ptr [ecx]
            mov dword ptr [esp + 0xc], esi
            fstp dword ptr [ecx + 4]
            fld dword ptr [eax + 8]
            fsub dword ptr [edi + 8]
            fld dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x1c]
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [edx + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0045e017
            fld dword ptr [edx]
            fmul dword ptr [gFLOAT_00589ff4]
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589ff8]
            fsubr dword ptr [edx + 0x10]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L0045e017
            fld dword ptr [esp + 0x1c]
            fsqrt
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [eax], 0x3f800000
            fld dword ptr [ecx]
            fdiv st(0), st(1)
            fstp dword ptr [ecx]
            fld dword ptr [ecx + 4]
            fdiv st(0), st(1)
            fstp dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fdiv st(0), st(1)
            fstp dword ptr [ecx + 8]
            fstp st(0)
    L0045e017:
            pop edi
            pop esi
            ret 0x1c
            nop
            nop
            nop
            nop
    }
}
