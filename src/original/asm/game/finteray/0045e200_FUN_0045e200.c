/* Original assembly of FUN_0045e200. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045e200
void C2_NAKED C2_HOOK_FASTCALL FUN_0045e200(br_scalar* pClearance, tCollision_shape_polyhedron_data* pShape, const br_vector3* pStart, const br_vector3* pEnd, br_vector3* pHit_position, br_vector3* pNormal, br_scalar* pFactor) {
    __asm {
            sub esp, 0x400
            mov eax, edx
            push ebx
            mov edx, ecx
            push ebp
            mov ecx, dword ptr [esp + 0x41c]
            push esi
            push edi
            xor ebx, ebx
            mov dword ptr [ecx], 0x42c80000
            mov edi, dword ptr [eax + 8]
            mov ecx, dword ptr [esp + 0x418]
            mov dword ptr [esp + 0x14], eax
            test edi, edi
            jle L0045e2c3
            mov esi, dword ptr [eax + 0x14]
    L0045e236:
            mov ebp, dword ptr [esp + 0x414]
            _emit 0xd9
        _emit 0x06
            fld dword ptr [ebp + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [ebp + 8]
            fxch st(4)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x09
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x02
            fld dword ptr [ecx + 8]
            fmulp st(2), st(0)
            fadd dword ptr [esi + 0xc]
            fld dword ptr [esi + 4]
            fxch st(2)
            faddp st(3), st(0)
            fcom qword ptr [gDouble_00589fe0]
            fld dword ptr [ecx + 4]
            fmulp st(2), st(0)
            fxch st(1)
            fnstsw ax
            faddp st(2), st(0)
            test ah, 1
            fstp dword ptr [esp + ebx*4 + 0x220]
            _emit 0xd8
        _emit 0x02
            fadd dword ptr [esi + 0xc]
            fst dword ptr [esp + ebx*4 + 0x30]
            je L0045e2b3
            fcomp qword ptr [gDouble_00589fe0]
            fnstsw ax
            test ah, 1
            jne L0045e4c4
            jmp L0045e2b5
    L0045e2b3:
            fstp st(0)
    L0045e2b5:
            inc ebx
            add esi, 0x10
            cmp ebx, edi
            jl L0045e236
            jmp L0045e2ca
    L0045e2c3:
            mov ebp, dword ptr [esp + 0x414]
    L0045e2ca:
            xor eax, eax
            cmp edi, eax
            mov dword ptr [esp + 0x10], eax
            jle L0045e4c4
            mov esi, dword ptr [esp + 0x41c]
            mov dword ptr [esp + 0x1c], eax
    L0045e2e3:
            mov eax, dword ptr [esp + 0x10]
            lea ebx, [eax*4]
            fld dword ptr [esp + ebx + 0x30]
            fcomp qword ptr [gDouble_00589fe0]
            lea eax, [esp + ebx + 0x30]
            mov dword ptr [esp + 0x18], eax
            fnstsw ax
            test ah, 0x41
            jne L0045e464
            fld dword ptr [esp + ebx + 0x220]
            fcomp dword ptr [gUNK_00589fac]
            lea ebx, [esp + ebx + 0x220]
            fnstsw ax
            test ah, 1
            je L0045e464
            mov edi, dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x07
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045e355
            mov eax, dword ptr [ecx]
            fld dword ptr [gUNK_00589fb0]
            mov dword ptr [esi], eax
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [esi + 4], eax
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [esi + 8], eax
            jmp L0045e3b8
    L0045e355:
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fchs
            fxch st(1)
            fdivp st(1), st(0)
            fld dword ptr [gUNK_00589fb0]
            fsub st(0), st(1)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [ebp + 4]
            fmul st(0), st(1)
            fstp dword ptr [esi + 4]
            fld dword ptr [ebp + 8]
            fmul st(0), st(1)
            fstp dword ptr [esi + 8]
            fstp st(0)
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x1e
    L0045e3b8:
            mov eax, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x1c]
            xor ebx, ebx
            mov eax, dword ptr [eax + 0x14]
            add eax, edi
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            _emit 0xd9
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fst dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x1e
            fstp dword ptr [esi + 8]
            mov edi, dword ptr [eax + 8]
            test edi, edi
            jle L0045e45e
            xor ebp, ebp
    L0045e410:
            cmp ebx, dword ptr [esp + 0x10]
            je L0045e44f
            mov eax, dword ptr [esp + 0x14]
            mov eax, dword ptr [eax + 0x14]
            add eax, ebp
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [eax + 0xc]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L0045e457
    L0045e44f:
            inc ebx
            add ebp, 0x10
            cmp ebx, edi
            jl L0045e410
    L0045e457:
            mov ebp, dword ptr [esp + 0x414]
    L0045e45e:
            cmp ebx, edi
            je L0045e48d
            fstp st(0)
    L0045e464:
            mov eax, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x1c]
            inc eax
            add ebx, 0x10
            cmp eax, edi
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x1c], ebx
            jl L0045e2e3
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x400
            ret 0x14
    L0045e48d:
            mov ecx, dword ptr [esp + 0x424]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x19
            mov ecx, dword ptr [edx + 0x14]
            shl eax, 4
            mov esi, dword ptr [eax + ecx]
            mov ecx, dword ptr [esp + 0x420]
            mov dword ptr [ecx], esi
            mov esi, dword ptr [edx + 0x14]
            mov esi, dword ptr [eax + esi + 4]
            mov dword ptr [ecx + 4], esi
            mov edx, dword ptr [edx + 0x14]
            mov eax, dword ptr [eax + edx + 8]
            mov dword ptr [ecx + 8], eax
    L0045e4c4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x400
            ret 0x14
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
