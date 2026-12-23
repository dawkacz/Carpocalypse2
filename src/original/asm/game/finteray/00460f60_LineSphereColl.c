/* Original assembly of LineSphereColl. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x00460f60
int C2_NAKED C2_HOOK_FASTCALL LineSphereColl(const br_vector3* pStart, const br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            sub esp, 0x1c
            push esi
            mov esi, dword ptr [esp + 0x24]
            push edi
            fld dword ptr [esi + 4]
            _emit 0xd8
        _emit 0x21
            fld dword ptr [esi + 8]
            fsub dword ptr [ecx + 4]
            fld dword ptr [esi + 0xc]
            fsub dword ptr [ecx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 8]
            fcomp dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 1
            je L00460fbd
            or eax, 0xffffffff
            pop edi
            pop esi
            add esp, 0x1c
            ret 0x10
    L00460fbd:
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x21
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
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
            faddp st(1), st(0)
            fst dword ptr [esp + 0x28]
            fcomp qword ptr [gDouble_00589fd8]
            fnstsw ax
            test ah, 1
            jne L0046119c
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x28]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [esp + 0x28]
            fsubr dword ptr [esp + 8]
            fcom dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0046105a
            fstp st(0)
            fstp st(0)
            xor eax, eax
            pop edi
            pop esi
            add esp, 0x1c
            ret 0x10
    L0046105a:
            fsubr dword ptr [esi + 0x10]
            mov eax, dword ptr [esp + 0x34]
            fdiv dword ptr [esp + 0x28]
            fsqrt
            fsubr st(0), st(1)
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gUNK_00589fac]
            fld dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x18
            fnstsw ax
            test ah, 1
            jne L0046119c
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L0046119c
            fld dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            _emit 0xd8
        _emit 0x01
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x2c]
            xor edx, edx
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            fadd dword ptr [ecx + 4]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [eax + 4]
            fadd dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 0x30]
            cmp ecx, edx
            fstp dword ptr [eax + 8]
            je L0046118f
            fld dword ptr [esi + 4]
            _emit 0xd8
        _emit 0x20
            _emit 0xd9
        _emit 0x19
            fld dword ptr [esi + 8]
            fsub dword ptr [eax + 4]
            mov edi, dword ptr [ecx]
            mov dword ptr [esp + 0x2c], edi
            fstp dword ptr [ecx + 4]
            fld dword ptr [esi + 0xc]
            fsub dword ptr [eax + 8]
            fld dword ptr [ecx + 4]
            fstp dword ptr [esp + 0x28]
            fst dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x34]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [ecx + 8]
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 0x41
            jne L00461181
            fdivr qword ptr [gDouble_00589fe8]
            mov eax, 1
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            pop edi
            pop esi
            add esp, 0x1c
            ret 0x10
    L00461181:
            fstp st(0)
            mov dword ptr [ecx], 0x3f800000
            mov dword ptr [ecx + 4], edx
            mov dword ptr [ecx + 8], edx
    L0046118f:
            mov eax, 1
            pop edi
            pop esi
            add esp, 0x1c
            ret 0x10
    L0046119c:
            pop edi
            xor eax, eax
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
    }
}
