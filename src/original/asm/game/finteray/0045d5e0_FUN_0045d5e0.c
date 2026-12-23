/* Original assembly of FUN_0045d5e0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045d5e0
void C2_NAKED C2_HOOK_FASTCALL FUN_0045d5e0(tCollision_shape_sphere_data* pSphere1, tCollision_shape_sphere_data* pSphere2, br_vector3* pStart, br_vector3* pEnd, br_vector3* pNormal, float* pFactor) {
    __asm {
            sub esp, 0x1c
            push esi
            mov esi, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x24]
            push edi
            mov edi, edx
            mov dword ptr [esi], 0x42c80000
            mov edx, dword ptr [esp + 0x2c]
            add ecx, 4
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [edx + 8]
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [eax + 8]
            fld dword ptr [ecx - 4]
            fxch st(4)
            fst dword ptr [esp + 0x28]
            fcomp qword ptr [gDouble_00589fd8]
            fxch st(2)
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fsub dword ptr [ecx + 8]
            fxch st(3)
            _emit 0xd8
        _emit 0x07
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x34]
            jne L0045d71e
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x1c]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fdiv dword ptr [esp + 0x28]
            fchs
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fld dword ptr [esp + 0x34]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fsub qword ptr [gDouble_00589fe0]
            fxch st(2)
            faddp st(4), st(0)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(3), st(0)
            fld st(0)
            fmul st(0), st(1)
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L0045d72e
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x2c]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0045d736
            fstp st(0)
    L0045d71e:
            mov eax, dword ptr [esp + 0x30]
            push esi
            push eax
            mov eax, dword ptr [esp + 0x3c]
            push eax
            call PointSphereCollision
    L0045d72e:
            pop edi
            pop esi
            add esp, 0x1c
            ret 0x10
    L0045d736:
            fsub dword ptr [esp + 0x2c]
            fdiv dword ptr [esp + 0x28]
            fsqrt
            fsubr dword ptr [esp + 8]
            fst dword ptr [esp + 0x28]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045d71e
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L0045d71e
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fld dword ptr [esp + 0xc]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fsub dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            fld st(1)
            fld st(3)
            fxch st(2)
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x34]
            fxch st(2)
            faddp st(3), st(0)
            mov ecx, dword ptr [esp + 0x30]
            fld st(3)
            fld st(5)
            fxch st(4)
            fsqrt
            fst dword ptr [esp + 0x30]
            fst dword ptr [esp + 0x30]
            fcomp dword ptr [gUNK_00589fc4]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fnstsw ax
            fstp dword ptr [ecx + 4]
            test ah, 0x41
            fstp dword ptr [ecx + 8]
            fxch st(1)
            jne L0045d83b
            fld dword ptr [esp + 0x30]
            fdivr qword ptr [gDouble_00589fe8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            fstp st(0)
            pop edi
            pop esi
            add esp, 0x1c
            ret 0x10
    L0045d83b:
            fstp st(0)
            xor eax, eax
            pop edi
            fstp st(0)
            mov dword ptr [ecx], 0x3f800000
            mov dword ptr [ecx + 4], eax
            mov dword ptr [ecx + 8], eax
            pop esi
            add esp, 0x1c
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
    }
}
