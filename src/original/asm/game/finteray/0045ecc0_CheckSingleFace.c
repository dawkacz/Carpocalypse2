/* Original assembly of CheckSingleFace. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045ecc0
void C2_NAKED C2_HOOK_FASTCALL CheckSingleFace(tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt, br_vector3* coll_pos) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x34]
            push esi
            mov esi, dword ptr [ecx]
            push edi
            mov edi, dword ptr [esp + 0x34]
            mov dword ptr [ebp], 0x42c80000
            fld dword ptr [ecx + 0x34]
            fld dword ptr [edi + 8]
            fld dword ptr [ecx + 0x3c]
            fld dword ptr [ecx + 0x38]
            fxch st(3)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [edi + 4]
            test esi, esi
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x3c]
            je L0045ed1c
            mov eax, dword ptr [esi + 0x20]
            test ah, 0x18
            jne L0045ed1c
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            je L0045f0c1
    L0045ed1c:
            test esi, esi
            je L0045ed42
            mov esi, dword ptr [esi + 4]
            test esi, esi
            je L0045ed42
            mov al, byte ptr [esi]
            cmp al, 0x21
            je L0045ed35
            cmp al, 0x3e
            je L0045ed35
            cmp al, 0x3f
            jne L0045ed42
    L0045ed35:
            mov eax, dword ptr [gPling_materials]
            test eax, eax
            jne L0045f0c1
    L0045ed42:
            fld dword ptr [esp + 0x3c]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 1
            jne L0045f0c1
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fsub dword ptr [ecx + 8]
            fxch st(1)
            fsub dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x3c]
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fmulp st(4), st(0)
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fcomp dword ptr [gUNK_00589fb0]
            fmul dword ptr [ecx + 0x34]
            fnstsw ax
            faddp st(1), st(0)
            test ah, 1
            fstp dword ptr [esp + 0x34]
            je L0045edbf
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchData_00589fbc]
            fxch st(1)
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f0c1
    L0045edbf:
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gUNK_00589fac]
            fld dword ptr [esp + 0x34]
            fnstsw ax
            test ah, 0x41
            je L0045ee08
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045f0c1
            fld dword ptr [esp + 0x3c]
            fsubr qword ptr [gMatchDouble_0058a020]
            fld dword ptr [esp + 0x34]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L0045ee32
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x10
    L0045ee08:
            fchs
            fcom dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L0045f0bf
            fld dword ptr [esp + 0x3c]
            fsub qword ptr [gMatchDouble_0058a028]
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f0c1
    L0045ee32:
            fld dword ptr [esp + 0x34]
            fdiv dword ptr [esp + 0x3c]
            fchs
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            jne L0045ee55
            mov dword ptr [esp + 0x10], 0x3f800000
    L0045ee55:
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x0f
            mov esi, dword ptr [esp + 0x40]
            xor ebx, ebx
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [edi + 4]
            fmul dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fstp dword ptr [esi + 4]
            fld dword ptr [edi + 8]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x02
            _emit 0xd9
        _emit 0x1e
            fadd dword ptr [edx + 4]
            fstp dword ptr [esi + 4]
            fld dword ptr [edx + 8]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esi + 8]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x38]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x34]
            fcompp
            fnstsw ax
            test ah, 1
            je L0045eeb3
            mov ebx, 1
    L0045eeb3:
            fld dword ptr [ecx + ebx*4 + 0x34]
            fld dword ptr [ecx + 0x3c]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x34]
            fcompp
            fnstsw ax
            test ah, 1
            je L0045eed2
            mov ebx, 2
    L0045eed2:
            sub ebx, 0
            je L0045eeef
            dec ebx
            je L0045eee6
            dec ebx
            jne L0045eefb
            xor eax, eax
            mov edx, 1
            jmp L0045ef03
    L0045eee6:
            xor eax, eax
            mov edx, 2
            jmp L0045ef03
    L0045eeef:
            mov eax, 1
            mov edx, 2
            jmp L0045ef03
    L0045eefb:
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x34]
    L0045ef03:
            fld dword ptr [ecx + edx*4 + 4]
            fld dword ptr [ecx + eax*4 + 4]
            fld dword ptr [ecx + edx*4 + 0x1c]
            fld dword ptr [ecx + eax*4 + 0x10]
            fld dword ptr [ecx + edx*4 + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x40]
            fxch st(1)
            fsub dword ptr [esp + 0x40]
            fxch st(3)
            fsub dword ptr [esp + 0x40]
            fld dword ptr [ecx + eax*4 + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x34]
            fld dword ptr [esi + edx*4]
            fxch st(4)
            fst dword ptr [esp + 0x1c]
            fld dword ptr [esi + eax*4]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            fsub dword ptr [esp + 0x34]
            fxch st(4)
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fsubp st(1), st(0)
            fxch st(1)
            fabs
            fmul qword ptr [gDouble_0058a018]
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f0c1
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045f0c1
            fld dword ptr [esp + 0x40]
            fdiv dword ptr [esp + 0x34]
            fst dword ptr [esp + 0x2c]
            fcomp qword ptr [gDouble_0058a010]
            fnstsw ax
            test ah, 1
            jne L0045f0c1
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fsubp st(2), st(0)
            fabs
            fmul qword ptr [gDouble_0058a018]
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L0045f0c1
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L0045f0c1
            fld dword ptr [esp + 0x40]
            fdiv dword ptr [esp + 0x34]
            fcom qword ptr [gDouble_0058a010]
            fnstsw ax
            test ah, 1
            jne L0045f0bf
            fld dword ptr [esp + 0x2c]
            fadd st(0), st(1)
            fcomp qword ptr [gDouble_0058a018]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0045f0c1
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gUNK_00589fac]
            mov dword ptr [ebp], eax
            mov eax, dword ptr [ecx + 0x34]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ecx + 0x38]
            mov dword ptr [edx + 4], eax
            mov ecx, dword ptr [ecx + 0x3c]
            fnstsw ax
            mov dword ptr [edx + 8], ecx
            test ah, 0x41
            jne L0045f0c1
            _emit 0xd9
        _emit 0x02
            fchs
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [edx + 4]
            fchs
            fstp dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fchs
            fstp dword ptr [edx + 8]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x10
    L0045f0bf:
            fstp st(0)
    L0045f0c1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x10
            nop
            nop
            nop
            nop
            nop
    }
}
