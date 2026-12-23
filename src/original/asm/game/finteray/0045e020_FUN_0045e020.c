/* Original assembly of FUN_0045e020. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x0045e020
void C2_NAKED C2_HOOK_FASTCALL FUN_0045e020(const br_vector3* pVertex, const br_vector3* pSphere_start, const br_vector3* pSphere_end, const br_vector3* pSphere_direction, const tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            sub esp, 0x10
            push esi
            mov esi, dword ptr [esp + 0x1c]
            push edi
            mov edi, dword ptr [esp + 0x24]
            fld dword ptr [esi + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [esi + 8]
            fxch st(2)
            fsub dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fsub dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(3)
            _emit 0xd8
        _emit 0x22
            fst dword ptr [esp + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(5)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x24]
            fld st(3)
            fxch st(5)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esi + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fxch st(5)
            fmul st(0), st(4)
            faddp st(5), st(0)
            fmul dword ptr [esp + 0x14]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x10]
            faddp st(5), st(0)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            faddp st(4), st(0)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fdiv dword ptr [esp + 0x20]
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 8]
            fstp st(0)
            fld dword ptr [esp + 8]
            fcomp dword ptr [edi + 0x10]
            fnstsw ax
            test ah, 0x41
            je L0045e1f4
            fld dword ptr [edi + 0x10]
            fsub dword ptr [esp + 8]
            fdiv dword ptr [esp + 0x20]
            fsqrt
            fsubr dword ptr [esp + 0x24]
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045e1f4
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L0045e1f4
            mov eax, dword ptr [esp + 0x28]
            mov edi, dword ptr [ecx]
            mov dword ptr [eax], edi
            mov edi, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edi
            fld dword ptr [ecx + 8]
            fst dword ptr [eax + 8]
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esi + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            _emit 0xd8
        _emit 0x02
            fxch st(2)
            fadd dword ptr [edx + 4]
            fxch st(1)
            fadd dword ptr [edx + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x28
            fxch st(1)
            fsubr dword ptr [eax + 4]
            fxch st(2)
            fsubr st(0), st(3)
            fxch st(1)
            fstp st(3)
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 0x41
            jne L0045e1d0
            fdivr qword ptr [gDouble_00589fe8]
            mov eax, dword ptr [esp + 0x2c]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            fxch st(1)
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            mov eax, dword ptr [esp + 0x30]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            _emit 0xd9
        _emit 0x18
            pop edi
            pop esi
            add esp, 0x10
            ret 0x18
    L0045e1d0:
            mov eax, dword ptr [esp + 0x2c]
            xor ecx, ecx
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            mov dword ptr [eax], 0x3f800000
            mov dword ptr [eax + 4], ecx
            mov dword ptr [eax + 8], ecx
            mov eax, dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x18
    L0045e1f4:
            pop edi
            pop esi
            add esp, 0x10
            ret 0x18
            nop
            nop
            nop
            nop
    }
}
