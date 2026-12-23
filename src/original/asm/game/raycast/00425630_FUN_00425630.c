/* Original assembly of FUN_00425630. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00425630
int C2_NAKED C2_HOOK_FASTCALL FUN_00425630(const br_vector3* param_1, const br_vector3* param_2, register const br_vector3* param_3, register const br_vector3* param_4, const br_vector3* param_5, const br_vector3* param_6, const br_vector3* param_7, const br_vector3* param_8, register tCollision_contact* param_9, undefined4 param_10, const tPhysics_object* param_11, const tPhysics_object* param_12) {
    __asm {
            sub esp, 0x30
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x58]
            push edi
            _emit 0xd9
        _emit 0x06
            fcomp qword ptr [gDouble_005899b0]
            fnstsw ax
            test ah, 0x41
            jne L00425b93
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x02
            fxch st(1)
            fadd dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fadd dword ptr [ecx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x5c]
            fcomp qword ptr [gDouble_005899e8]
            fnstsw ax
            test ah, 0x41
            jne L00425b93
            mov edx, dword ptr [esp + 0x4c]
            mov eax, dword ptr [esp + 0x54]
            mov edi, dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x00
            fld dword ptr [edx + 4]
            fadd dword ptr [eax + 4]
            fld dword ptr [edx + 8]
            fadd dword ptr [eax + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsub dword ptr [edi + 4]
            fxch st(2)
            fsub dword ptr [edi + 8]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x5c]
            fabs
            fcomp qword ptr [gDouble_005899f8]
            fnstsw ax
            test ah, 1
            je L00425b93
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fdiv dword ptr [esp + 0x5c]
            fxch st(1)
            mov ebx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x58]
            mov ebp, dword ptr [esp + 0x50]
            fdiv dword ptr [esp + 0x5c]
            fxch st(2)
            fdiv dword ptr [esp + 0x5c]
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            fld dword ptr [ebx + 8]
            fxch st(5)
            fstp dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x00
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fxch st(3)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fst dword ptr [esp + 0x28]
            fld dword ptr [eax + 4]
            fadd dword ptr [ebp + 4]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [eax + 8]
            fadd dword ptr [ebp + 8]
            fstp dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fsubp st(1), st(0)
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            _emit 0xd8
        _emit 0x0b
            fld dword ptr [ebx + 4]
            fxch st(4)
            _emit 0xd8
        _emit 0x0b
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fsubp st(4), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(3), st(0)
            fmul st(0), st(3)
            faddp st(2), st(0)
            fxch st(1)
            fld st(0)
            fabs
            fcomp qword ptr [gDouble_005899e8]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fnstsw ax
            test ah, 0x41
            jne L00425b8b
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdiv st(0), st(1)
            fchs
            fstp dword ptr [esp + 0x5c]
            fstp st(0)
            fld dword ptr [esp + 0x5c]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00425b93
            fld dword ptr [esp + 0x5c]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00425b93
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [ebx + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fld dword ptr [ebx + 8]
            fxch st(4)
            fmul dword ptr [esp + 0x28]
            fadd dword ptr [esp + 0x1c]
            fld st(0)
            fxch st(3)
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fadd dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fld dword ptr [ebx + 4]
            fxch st(4)
            fst dword ptr [esp + 0x4c]
            fxch st(5)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fst dword ptr [esp + 0x48]
            fxch st(4)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [ebx + 8]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            faddp st(1), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x0b
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(2)
            faddp st(1), st(0)
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fstp st(0)
            fld dword ptr [esp + 0x4c]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00425b93
            fld dword ptr [esp + 0x4c]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00425b93
            mov dword ptr [esi], 0x3f800000
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fsub dword ptr [edi + 4]
            fxch st(1)
            fsub dword ptr [edi + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x27
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00425939
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L00425939:
            fld dword ptr [edx + 4]
            mov eax, dword ptr [esp + 0x54]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x00
            fxch st(1)
            fadd dword ptr [eax + 4]
            fld dword ptr [edx + 8]
            fadd dword ptr [eax + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsub dword ptr [edi + 4]
            fxch st(2)
            fsub dword ptr [edi + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L004259a8
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L004259a8:
            mov eax, dword ptr [esp + 0x68]
            test eax, eax
            je L00425a7d
            fstp st(0)
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fld dword ptr [esp + 0x5c]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x02
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fadd dword ptr [edx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fadd dword ptr [edx + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            lea ebp, [eax + 0x8c]
            lea eax, [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            push ebp
            lea ecx, [esp + 0x20]
            fstp dword ptr [esp + 0x34]
            push eax
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x70]
            add esp, 0xc
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fsub dword ptr [edx + 0xb0]
            fxch st(1)
            fsub dword ptr [edx + 0xb4]
            fxch st(2)
            fsub dword ptr [edx + 0xb8]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            lea eax, [edx + 0x8c]
            lea ecx, [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            push eax
            lea edx, [esi + 0x14]
            fstp dword ptr [esp + 0x40]
            push ecx
            push edx
            call BrMatrix34TApplyV
            add esp, 0xc
            lea eax, [esp + 0x10]
            lea ecx, [esi + 0x2c]
            push ebp
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [ebx + 4]
            fld dword ptr [esp + 0x58]
            jmp L00425b43
    L00425a7d:
            fabs
            fcomp qword ptr [gDouble_00589a00]
            fnstsw ax
            test ah, 1
            je L00425a92
            mov dword ptr [esi], 0x3f8ccccd
    L00425a92:
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fld dword ptr [esp + 0x5c]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x02
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fadd dword ptr [edx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fadd dword ptr [edx + 8]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x64]
            lea eax, [esp + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            lea ebp, [edx + 0x8c]
            lea ecx, [esi + 0x14]
            fxch st(2)
            fsub dword ptr [ebp + 0x24]
            fxch st(1)
            fsub dword ptr [ebp + 0x28]
            fxch st(2)
            fsub dword ptr [ebp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            push ebp
            push eax
            fstp dword ptr [esp + 0x44]
            push ecx
            call BrMatrix34TApplyV
            add esp, 0xc
            lea edx, [esp + 0x10]
            lea eax, [esi + 0x2c]
            push ebp
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x58]
            fxch st(3)
            fstp dword ptr [esi + 0x38]
            fxch st(1)
            fstp dword ptr [esi + 0x3c]
            fstp dword ptr [esi + 0x40]
            fld dword ptr [ebx + 4]
            fxch st(1)
    L00425b43:
            _emit 0xd8
        _emit 0x0b
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fld dword ptr [ebx + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x07
            fld st(1)
            fxch st(3)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esi + 0x20]
            fxch st(2)
            fadd dword ptr [edi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esi + 0x24]
            fxch st(1)
            fadd dword ptr [edi + 8]
            add esp, 0xc
            mov eax, 1
            fstp dword ptr [esi + 0x28]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 0x28
    L00425b8b:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00425b93:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x30
            ret 0x28
            nop
    }
}
