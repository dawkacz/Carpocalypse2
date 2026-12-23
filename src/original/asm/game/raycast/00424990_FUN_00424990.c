/* Original assembly of FUN_00424990. raycast.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00424990
int C2_NAKED C2_HOOK_FASTCALL FUN_00424990(float* p1, float* p2, float* p3, float* p4, float* p5, float* p6, tCollision_contact* p7, undefined4 p8, tPhysics_object* p9, tPhysics_object* p10) {
    __asm {
            sub esp, 0x64
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x74]
            push esi
            mov esi, edx
            mov ebx, ecx
            fld dword ptr [ebp + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 8]
            fld dword ptr [ebp + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [ebp + 8]
            fmulp st(4), st(0)
            fxch st(3)
            fsubp st(4), st(0)
            fld dword ptr [ebp + 8]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 4]
            fxch st(4)
            _emit 0xd8
        _emit 0x0e
            mov ecx, dword ptr [esp + 0x80]
            mov edx, dword ptr [esp + 0x7c]
            push edi
            fld dword ptr [ecx + 4]
            fxch st(3)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esi + 4]
            fxch st(4)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fld dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esi + 4]
            fld dword ptr [ecx + 8]
            fxch st(4)
            fmulp st(3), st(0)
            fld dword ptr [ecx + 8]
            fxch st(5)
            fmulp st(4), st(0)
            fxch st(3)
            fsubp st(2), st(0)
            fxch st(3)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fstp dword ptr [esp + 0x44]
            fxch st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x0e
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            mov edi, dword ptr [esp + 0x78]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edi + 4]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            fld dword ptr [edi + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 4]
            fmul dword ptr [esp + 0x48]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 8]
            fmul dword ptr [esp + 0x4c]
            faddp st(2), st(0)
            fld dword ptr [esp + 0x44]
            _emit 0xd8
        _emit 0x0a
            faddp st(2), st(0)
            fld dword ptr [ebx + 4]
            fld dword ptr [edi + 8]
            fmul dword ptr [esp + 0x4c]
            fxch st(5)
            fmul dword ptr [esp + 0x48]
            faddp st(5), st(0)
            fld dword ptr [esp + 0x44]
            _emit 0xd8
        _emit 0x0f
            faddp st(5), st(0)
            fxch st(3)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            faddp st(1), st(0)
            fld dword ptr [ebx + 8]
            fld dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x0a
            faddp st(2), st(0)
            fxch st(1)
            faddp st(4), st(0)
            fld dword ptr [esi + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            faddp st(3), st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 0x44]
            _emit 0xd8
        _emit 0x0b
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            faddp st(1), st(0)
            fld dword ptr [edi + 8]
            fld dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x0e
            faddp st(2), st(0)
            fxch st(1)
            faddp st(3), st(0)
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x84]
            fsub dword ptr [ebx + 8]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x50], eax
            mov eax, dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x54], eax
            mov eax, dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x58], eax
            fld dword ptr [esp + 0x58]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fld st(1)
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L00424b5a
            fxch st(1)
            fchs
            fxch st(1)
            fld dword ptr [esp + 0x84]
            fchs
            fstp dword ptr [esp + 0x84]
            fchs
    L00424b5a:
            fld st(0)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x84]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul dword ptr [gFLOAT_005899dc]
            fxch st(1)
            fstp dword ptr [esp + 0x7c]
            fst dword ptr [esp + 0x80]
            fabs
            fmul dword ptr [gFLOAT_005899e0]
            fcomp dword ptr [esp + 0x7c]
            fnstsw ax
            test ah, 0x41
            je L00424c2b
            fld dword ptr [esp + 0x84]
            fabs
            fcomp qword ptr [gDouble_005899e8]
            fnstsw ax
            test ah, 0x41
            jne L00424c45
            fld st(0)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x7c]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fdiv dword ptr [esp + 0x84]
            fxch st(1)
            fdivp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_005899f0]
            fxch st(1)
            fchs
            fxch st(1)
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x7c]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00424c0d
            fld dword ptr [esp + 0x7c]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00424c0d
            mov eax, dword ptr [gSensible_place_collect_active]
            test eax, eax
            je L00424c20
    L00424c0d:
            fld dword ptr [esp + 0x84]
            fdiv st(0), st(1)
            fchs
            fsub dword ptr [esp + 0x7c]
            fstp dword ptr [esp + 0x7c]
    L00424c20:
            fstp st(0)
            fld dword ptr [esp + 0x7c]
            jmp L00424da1
    L00424c2b:
            fstp st(0)
            fld dword ptr [esp + 0x7c]
            fsub dword ptr [esp + 0x80]
            fcom dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L00424c72
    L00424c45:
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            push ecx
            fstp st(0)
            push edx
            push ebp
            fstp st(0)
            push edi
            jmp L00425610
    L00424c72:
            fsqrt
            fld dword ptr [esp + 0x84]
            fxch st(1)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x80]
            fchs
            fsub dword ptr [esp + 0x80]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x7c]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            jne L00424cd7
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            push ecx
            push edx
            push ebp
            push edi
            jmp L00425610
    L00424cd7:
            fld dword ptr [esp + 0x7c]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00424d76
            fld dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x7c]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x7c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp qword ptr [gDouble_005899e8]
            fnstsw ax
            test ah, 1
            je L00424d76
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            push ecx
            push edx
            push ebp
            push edi
            jmp L00425610
    L00424d76:
            fld dword ptr [esp + 0x7c]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L00424e7a
            fld dword ptr [esp + 0x80]
            fsub dword ptr [esp + 0x84]
            fdiv dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x7c]
    L00424da1:
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00424e51
            fld dword ptr [esp + 0x7c]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00424e51
            fld dword ptr [esp + 0x7c]
            fld dword ptr [esp + 0x7c]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x7c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp qword ptr [gDouble_005899e8]
            fnstsw ax
            test ah, 1
            je L00424e7a
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            push ecx
            push edx
            push ebp
            push edi
            jmp L00425610
    L00424e51:
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            push ecx
            push edx
            push ebp
            push edi
            jmp L00425610
    L00424e7a:
            mov edi, dword ptr [esp + 0x88]
            fld dword ptr [esp + 0x7c]
            _emit 0xd8
        _emit 0x1f
            fnstsw ax
            test ah, 1
            jne L00424e9a
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x64
            ret 0x20
    L00424e9a:
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L00424efb
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x28]
            jmp L00424f15
    L00424efb:
            fstp st(0)
            mov dword ptr [esp + 0x20], 0x3f800000
            mov dword ptr [esp + 0x24], 0
            mov dword ptr [esp + 0x28], 0
    L00424f15:
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [esp + 0x7c]
            _emit 0xd8
        _emit 0x09
            fxch st(2)
            fmul dword ptr [esp + 0x7c]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(3)
            fadd dword ptr [ebp + 4]
            fxch st(2)
            fadd dword ptr [ebp + 8]
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 0x7c]
            _emit 0xd8
        _emit 0x0a
            mov eax, dword ptr [esp + 0x78]
            _emit 0xd8
        _emit 0x00
            fstp dword ptr [esp + 0x68]
            fld dword ptr [edx + 4]
            fmul dword ptr [esp + 0x7c]
            fadd dword ptr [eax + 4]
            fstp dword ptr [esp + 0x6c]
            fld dword ptr [edx + 8]
            fmul dword ptr [esp + 0x7c]
            fadd dword ptr [eax + 8]
            fstp dword ptr [esp + 0x70]
            fxch st(5)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fst dword ptr [esp + 0x5c]
            fxch st(3)
            fstp dword ptr [esp + 0x60]
            fld dword ptr [esi + 8]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            _emit 0xd9
        _emit 0x06
            fxch st(5)
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            faddp st(1), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x88]
            fxch st(3)
            fst dword ptr [esp + 0x84]
            fxch st(3)
            fmul dword ptr [esp + 0x88]
            fxch st(3)
            fmul dword ptr [esp + 0x84]
            fld st(4)
            fxch st(3)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(4), st(0)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x88]
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fmul dword ptr [esp + 0x88]
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fxch st(3)
            fst dword ptr [esp + 0x88]
            fchs
            fxch st(1)
            fstp st(4)
            fxch st(2)
            fstp dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esp + 0x88]
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x88]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fld dword ptr [ebx + 4]
            fld dword ptr [esp + 0x64]
            fxch st(3)
            fadd st(0), st(6)
            fstp dword ptr [esp + 0x50]
            fxch st(3)
            fsub dword ptr [esp + 0x68]
            fxch st(3)
            fsub dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fld dword ptr [ebx + 8]
            fxch st(2)
            fadd st(0), st(5)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fsub dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fadd dword ptr [esp + 0x58]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x60]
            fxch st(4)
            fst dword ptr [esp + 0x2c]
            fxch st(3)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(3)
            fmul dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x64]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(4)
            fmul dword ptr [esp + 0x54]
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            fmul dword ptr [esp + 0x58]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x88]
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x88]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L004255ec
            fld dword ptr [esp + 0x88]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L004255ec
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x84]
            fcompp
            mov dword ptr [esp + 0x84], 0
            fnstsw ax
            test ah, 1
            je L00425126
            mov dword ptr [esp + 0x84], 1
    L00425126:
            mov eax, dword ptr [esp + 0x84]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + eax*4]
            fxch st(1)
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x80]
            fcompp
            fnstsw ax
            test ah, 1
            mov eax, 2
            jne L00425157
            mov eax, dword ptr [esp + 0x84]
    L00425157:
            shl eax, 2
            fld dword ptr [esp + eax + 0x5c]
            fmul dword ptr [esp + 0x88]
            fadd dword ptr [esp + eax + 0x68]
            fsub dword ptr [ebx + eax]
            fdiv dword ptr [esi + eax]
            fst dword ptr [esp + 0x84]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L004255ec
            fld dword ptr [esp + 0x84]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L004255ec
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x50], ecx
            fld dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x54], edx
            mov dword ptr [esp + 0x58], eax
            fld dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fld dword ptr [esp + 0x58]
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L00425204
            fld dword ptr [esp + 0x20]
            fchs
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fchs
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x28]
    L00425204:
            mov eax, dword ptr [esp + 0x94]
            test eax, eax
            je L004254ca
            add eax, 0x8c
            lea edx, [esp + 0x20]
            lea ecx, [edi + 0x2c]
            push eax
            push edx
            push ecx
            mov dword ptr [esp + 0x1c], eax
            call BrMatrix34ApplyV
            mov eax, dword ptr [esp + 0xa0]
            add esp, 0xc
            lea edx, [esp + 0x20]
            mov ecx, dword ptr [eax]
            lea eax, [esp + 0x2c]
            add ecx, 0x2c
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [gFLOAT_0058996c]
            fsub dword ptr [esp + 0x88]
            fld dword ptr [edi + 0x2c]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [edi + 0x30]
            fxch st(4)
            fstp dword ptr [esp + 0xa0]
            fxch st(1)
            fmul dword ptr [esp + 0xa0]
            fld dword ptr [edi + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0xa0]
            fld dword ptr [esp + 0x40]
            fxch st(4)
            fmul dword ptr [esp + 0x88]
            add esp, 0xc
            fst dword ptr [esp + 0x8c]
            fstp dword ptr [edi + 0x2c]
            fxch st(4)
            fmul dword ptr [esp + 0x7c]
            fxch st(3)
            fmul dword ptr [esp + 0x94]
            fxch st(2)
            fmul dword ptr [esp + 0x7c]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fadd dword ptr [esp + 0x8c]
            fxch st(4)
            fst dword ptr [esp + 0x30]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [esp + 0x14]
            fxch st(1)
            fld st(2)
            fxch st(1)
            fst dword ptr [esp + 0x94]
            fxch st(2)
            fst dword ptr [esp + 0x8c]
            fxch st(1)
            fst dword ptr [esp + 0x80]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x80]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x80]
            fmul dword ptr [esp + 0x80]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            faddp st(3), st(0)
            fld st(3)
            fld dword ptr [esp + 0x94]
            fxch st(4)
            fsqrt
            fld dword ptr [esp + 0x8c]
            fxch st(3)
            fstp dword ptr [edi + 0x30]
            fxch st(4)
            fstp dword ptr [edi + 0x30]
            fxch st(2)
            fstp dword ptr [edi + 0x34]
            fxch st(1)
            fstp dword ptr [edi + 0x2c]
            fstp dword ptr [edi + 0x34]
            fcom dword ptr [gFLOAT_005899a8]
            fnstsw ax
            test ah, 0x41
            jne L004253a0
            fdivr qword ptr [gDouble_005899b0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul dword ptr [esp + 0x94]
            fxch st(2)
            fmul dword ptr [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [edi + 0x2c]
            fxch st(1)
            fstp dword ptr [edi + 0x30]
            fstp dword ptr [edi + 0x34]
            fstp st(0)
            jmp L004253b3
    L004253a0:
            fstp st(0)
            xor eax, eax
            mov dword ptr [edi + 0x2c], 0x3f800000
            fstp st(0)
            mov dword ptr [edi + 0x30], eax
            mov dword ptr [edi + 0x34], eax
    L004253b3:
            fld dword ptr [esp + 0x84]
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            _emit 0xd8
        _emit 0x03
            fld dword ptr [esi + 8]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fstp dword ptr [edi + 0x20]
            fxch st(1)
            fadd dword ptr [ebx + 4]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [edi + 0x24]
            mov eax, dword ptr [esp + 0x78]
            mov edx, dword ptr [esp + 0x10]
            fadd dword ptr [ebx + 8]
            fld dword ptr [esp + 0x88]
            fxch st(1)
            fstp dword ptr [edi + 0x28]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 0x88]
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            _emit 0xd8
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fadd dword ptr [eax + 4]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fadd dword ptr [eax + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            lea ecx, [esp + 0x2c]
            push edx
            fstp dword ptr [esp + 0x34]
            lea edx, [esp + 0x54]
            push ecx
            fstp dword ptr [esp + 0x3c]
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x60]
            mov eax, dword ptr [esp + 0x9c]
            lea ecx, [esp + 0x74]
            fld dword ptr [esp + 0x64]
            fxch st(2)
            fsub dword ptr [eax + 0xb0]
            fxch st(1)
            fsub dword ptr [eax + 0xb4]
            fxch st(2)
            fsub dword ptr [eax + 0xb8]
            fxch st(1)
            fstp dword ptr [esp + 0x74]
            add eax, 0x8c
            add esp, 0xc
            lea edx, [edi + 0x14]
            push eax
            push ecx
            push edx
            fxch st(1)
            fstp dword ptr [esp + 0x78]
            fstp dword ptr [esp + 0x7c]
            call BrMatrix34TApplyV
            mov eax, dword ptr [esp + 0x88]
            add esp, 0xc
            mov dword ptr [edi], eax
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x64
            ret 0x20
    L004254ca:
            mov eax, dword ptr [esp + 0x90]
            lea ecx, [esp + 0x20]
            add eax, 0x8c
            lea edx, [edi + 0x2c]
            push eax
            push ecx
            push edx
            mov dword ptr [esp + 0xa0], eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x94]
            fxch st(3)
            fstp dword ptr [edi + 0x38]
            fxch st(1)
            fstp dword ptr [edi + 0x3c]
            mov eax, dword ptr [esp + 0x84]
            add esp, 0xc
            fstp dword ptr [edi + 0x40]
            fld dword ptr [ebp + 4]
            fld dword ptr [ebp + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 0x88]
            fxch st(2)
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            _emit 0xd8
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fadd dword ptr [eax + 4]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fadd dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x94]
            lea ecx, [esp + 0x68]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fsub dword ptr [eax + 0x24]
            fxch st(2)
            fsub dword ptr [eax + 0x28]
            fxch st(1)
            fsub dword ptr [eax + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x68]
            push eax
            lea edx, [edi + 0x14]
            fstp dword ptr [esp + 0x70]
            push ecx
            push edx
            fstp dword ptr [esp + 0x7c]
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x90]
            _emit 0xd8
        _emit 0x0e
            fstp dword ptr [edi + 0x20]
            fld dword ptr [esi + 4]
            fmul dword ptr [esp + 0x90]
            add esp, 0xc
            fstp dword ptr [edi + 0x24]
            fld dword ptr [esi + 8]
            fmul dword ptr [esp + 0x84]
            fld dword ptr [edi + 0x24]
            fxch st(1)
            fstp dword ptr [edi + 0x28]
            _emit 0xd9
        _emit 0x03
            fadd dword ptr [edi + 0x20]
            fld dword ptr [edi + 0x28]
            fxch st(1)
            mov eax, dword ptr [esp + 0x7c]
            fstp dword ptr [edi + 0x20]
            fxch st(1)
            fadd dword ptr [ebx + 4]
            fstp dword ptr [edi + 0x24]
            fadd dword ptr [ebx + 8]
            mov dword ptr [edi], eax
            mov eax, 1
            fstp dword ptr [edi + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x64
            ret 0x20
    L004255ec:
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            mov eax, dword ptr [esp + 0x94]
            push eax
            push edi
            push ecx
            mov ecx, dword ptr [esp + 0x8c]
            push edx
            push ebp
            push ecx
    L00425610:
            push esi
            push ebx
            lea edx, [esp + 0x6c]
            lea ecx, [esp + 0x60]
            call FUN_00425630
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x64
            ret 0x20
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
