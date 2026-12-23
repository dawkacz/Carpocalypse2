/* Original assembly of SphereFaceCollide. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x0045e850
void C2_NAKED C2_HOOK_FASTCALL SphereFaceCollide(tFace_ref* pFace, br_vector3* pStart, br_vector3* pEnd, br_scalar pRadius, void* pUnused_point, br_vector3* pNormal, br_scalar* pT) {
    __asm {
            sub esp, 0x34
            push ebx
            mov ebx, dword ptr [esp + 0x4c]
            push esi
            push edi
            mov dword ptr [ebx], 0x42c80000
            mov esi, dword ptr [ecx]
            test esi, esi
            je L0045e887
            mov edi, dword ptr [esi + 4]
            test edi, edi
            je L0045e887
            mov al, byte ptr [edi]
            cmp al, 0x21
            je L0045ecb1
            cmp al, 0x3e
            je L0045ecb1
            cmp al, 0x3f
            je L0045ecb1
    L0045e887:
            fld dword ptr [ecx + 0x38]
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x3c]
            fld dword ptr [edx + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(3)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(2), st(0)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsub dword ptr [ecx + 0x44]
            fst dword ptr [esp + 0x54]
            fcomp dword ptr [gUNK_00589fac]
            fld dword ptr [esp + 0x54]
            fnstsw ax
            test ah, 1
            je L0045e931
            fld dword ptr [esp + 0x48]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L0045ecb1
            test esi, esi
            je L0045ecb1
            mov eax, dword ptr [esi + 0x20]
            test ah, 0x10
            je L0045ecb1
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x3c]
            mov esi, dword ptr [esp + 0x44]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fxch st(4)
            fchs
            fxch st(3)
            fchs
            fxch st(3)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fchs
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fadd dword ptr [ecx + 0x44]
            jmp L0045e978
    L0045e931:
            fcomp dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 1
            jne L0045ecb1
            fld dword ptr [ecx + 0x3c]
            mov esi, dword ptr [esp + 0x44]
            mov eax, dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fxch st(3)
            fstp dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x2c], eax
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsub dword ptr [ecx + 0x44]
    L0045e978:
            fld dword ptr [esp + 0x48]
            fsub qword ptr [gDouble_00589fe0]
            fld st(1)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045ecaf
            fld dword ptr [esp + 0x48]
            fsub dword ptr [esp + 0x54]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fdivp st(1), st(0)
            fst dword ptr [esp + 0x48]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            jne L0045e9bc
            mov dword ptr [esp + 0x48], 0x3f800000
    L0045e9bc:
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L0045e9d5
            mov dword ptr [esp + 0x48], 0
    L0045e9d5:
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x22
            fxch st(1)
            fsub dword ptr [edx + 4]
            fld dword ptr [esi + 8]
            fsub dword ptr [edx + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fld st(1)
            fxch st(3)
            fst dword ptr [esp + 0x38]
            fxch st(3)
            _emit 0xd8
        _emit 0x02
            fxch st(3)
            fadd dword ptr [edx + 4]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fadd dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(5)
            fstp dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x34]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fsub dword ptr [esp + 0x38]
            fld dword ptr [ecx + 0xc]
            fxch st(4)
            fstp dword ptr [esp + 0x3c]
            fxch st(3)
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(5), st(0)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            faddp st(6), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(6)
            fstp dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(5)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fadd dword ptr [esp + 0x34]
            fxch st(5)
            fadd dword ptr [esp + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0x3c]
            fxch st(5)
            fstp dword ptr [esp + 0x34]
            xor edx, edx
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fabs
            fst dword ptr [esp + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x3c]
            fabs
            fst dword ptr [esp + 0x44]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0045eaca
            mov edx, 1
    L0045eaca:
            fld dword ptr [esp + edx*4 + 0x28]
            fld dword ptr [esp + 0x30]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x44]
            fcompp
            fnstsw ax
            test ah, 1
            je L0045eaea
            mov edx, 2
    L0045eaea:
            sub edx, 0
            je L0045eb07
            dec edx
            je L0045eafe
            dec edx
            jne L0045eb13
            xor eax, eax
            mov edx, 1
            jmp L0045eb1b
    L0045eafe:
            xor eax, eax
            mov edx, 2
            jmp L0045eb1b
    L0045eb07:
            mov eax, 1
            mov edx, 2
            jmp L0045eb1b
    L0045eb13:
            mov eax, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x48]
    L0045eb1b:
            fld dword ptr [ecx + edx*4 + 4]
            fld dword ptr [ecx + eax*4 + 4]
            fld dword ptr [ecx + edx*4 + 0x1c]
            fld dword ptr [ecx + eax*4 + 0x10]
            fld dword ptr [ecx + edx*4 + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fsub dword ptr [esp + 0x54]
            fxch st(3)
            fsub dword ptr [esp + 0x54]
            fld dword ptr [ecx + eax*4 + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fsub dword ptr [esp + 0x44]
            fxch st(2)
            fsub dword ptr [esp + 0x44]
            fld dword ptr [esp + edx*4 + 0x34]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            fld dword ptr [esp + eax*4 + 0x34]
            fxch st(4)
            fstp dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fld st(2)
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fsub dword ptr [esp + 0x44]
            fxch st(4)
            fsub dword ptr [esp + 0x54]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            fstp dword ptr [esp + 0xc]
            fsub dword ptr [esp + 0xc]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x44]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fabs
            fmul qword ptr [gDouble_0058a008]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045ecb1
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045ecb1
            fld dword ptr [esp + 0x54]
            fdiv dword ptr [esp + 0x44]
            fst dword ptr [esp + 0x24]
            fcomp qword ptr [gDouble_0058a010]
            fnstsw ax
            test ah, 1
            jne L0045ecb1
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fsubp st(2), st(0)
            fabs
            fmul qword ptr [gDouble_0058a008]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045ecb1
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045ecb1
            fld dword ptr [esp + 0x54]
            fdiv dword ptr [esp + 0x44]
            fcom qword ptr [gDouble_0058a010]
            fnstsw ax
            test ah, 1
            jne L0045ecaf
            fld dword ptr [esp + 0x24]
            fadd st(0), st(1)
            fcomp qword ptr [gDouble_0058a018]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0045ecb1
            mov ecx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [ebx], ecx
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [eax + 4], edx
            _emit 0xd9
        _emit 0x18
            mov dword ptr [eax + 8], ecx
            pop edi
            pop esi
            pop ebx
            add esp, 0x34
            ret 0x14
    L0045ecaf:
            fstp st(0)
    L0045ecb1:
            pop edi
            pop esi
            pop ebx
            add esp, 0x34
            ret 0x14
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
