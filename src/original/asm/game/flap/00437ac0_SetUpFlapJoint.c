/* Original assembly of SetUpFlapJoint. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00437ac0
void C2_NAKED C2_HOOK_FASTCALL SetUpFlapJoint(tPhysics_joint* pJoint, tCar_crush_flap_data* pFlap_data, br_model* pModel, tPhysics_object* pObject, br_vector3* pPoint1, br_vector3* pPoint2, br_vector3* pPoint3) {
    __asm {
            sub esp, 0x40
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x5c]
            mov esi, ecx
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x10], edx
            test edi, edi
            mov dword ptr [esi], 4
            jne L00437aee
            mov edi, dword ptr [ecx + 8]
            xor eax, eax
            mov ax, word ptr [edx + 0xa]
            lea eax, [eax + eax*4]
            lea edi, [edi + eax*8]
    L00437aee:
            mov ebx, dword ptr [esp + 0x60]
            test ebx, ebx
            jne L00437b05
            mov ebx, dword ptr [ecx + 8]
            xor eax, eax
            mov ax, word ptr [edx + 0xe]
            lea eax, [eax + eax*4]
            lea ebx, [ebx + eax*8]
    L00437b05:
            mov eax, dword ptr [esp + 0x64]
            test eax, eax
            je L00437b13
            mov dword ptr [esp + 0x60], eax
            jmp L00437b26
    L00437b13:
            xor eax, eax
            mov ax, word ptr [edx + 0x10]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [ecx + 8]
            lea ecx, [eax + edx*8]
            mov dword ptr [esp + 0x60], ecx
    L00437b26:
            mov edx, dword ptr [edi]
            mov ebp, dword ptr [esp + 0x58]
            lea eax, [esi + 8]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esi + 0xc], ecx
            mov edx, dword ptr [edi + 8]
            mov dword ptr [esi + 0x10], edx
            mov ecx, dword ptr [ebp]
            add ecx, 0x2c
            lea edx, [esp + 0x14]
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [ebp + 0x228]
            add esp, 0xc
            lea ecx, [esi + 0x14]
            lea edx, [esp + 0x14]
            mov eax, dword ptr [eax]
            add eax, 0x2c
            push eax
            call DrMatrix34ApplyLPInverse
            _emit 0xd9
        _emit 0x03
            _emit 0xd8
        _emit 0x27
            lea ecx, [esi + 0x38]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ebx + 4]
            fsub dword ptr [edi + 4]
            _emit 0xd9
        _emit 0x01
            fstp dword ptr [esp + 0x5c]
            fstp dword ptr [esi + 0x3c]
            fld dword ptr [ebx + 8]
            fsub dword ptr [edi + 8]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fst dword ptr [esp + 0x54]
            fld st(1)
            fxch st(3)
            fmul dword ptr [esp + 0x5c]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fst dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x54]
            fxch st(1)
            faddp st(3), st(0)
            fstp dword ptr [esi + 0x40]
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437c02
            fdivr qword ptr [gDOUBLE_00589a60]
            xor ebx, ebx
            mov edx, 0x3f800000
            _emit 0xd9
        _emit 0x01
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [esi + 0x3c]
            fstp dword ptr [esi + 0x40]
            fstp st(0)
            jmp L00437c13
    L00437c02:
            mov edx, 0x3f800000
            xor ebx, ebx
            fstp st(0)
            mov dword ptr [ecx], edx
            mov dword ptr [esi + 0x3c], ebx
            mov dword ptr [esi + 0x40], ebx
    L00437c13:
            mov eax, dword ptr [ecx]
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [gCrushZero]
            mov dword ptr [esi + 0x44], eax
            mov eax, dword ptr [esi + 0x3c]
            mov dword ptr [esi + 0x48], eax
            mov eax, dword ptr [esi + 0x40]
            mov dword ptr [esi + 0x4c], eax
            fnstsw ax
            test ah, 0x40
            je L00437c4e
            fld dword ptr [esi + 0x40]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            je L00437c4e
            mov dword ptr [esi + 0x20], edx
            mov dword ptr [esi + 0x24], ebx
            mov dword ptr [esi + 0x28], ebx
            jmp L00437c5e
    L00437c4e:
            fld dword ptr [esi + 0x40]
            fchs
            fstp dword ptr [esi + 0x20]
            _emit 0xd9
        _emit 0x01
            fstp dword ptr [esi + 0x28]
            mov dword ptr [esi + 0x24], ebx
    L00437c5e:
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x20]
            fst dword ptr [esp + 0x5c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437ca8
            fdivr qword ptr [gDOUBLE_00589a60]
            mov dword ptr [esi + 0x24], ebx
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x20]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esi + 0x20]
            fstp dword ptr [esi + 0x28]
            fstp st(0)
            jmp L00437cb3
    L00437ca8:
            fstp st(0)
            mov dword ptr [esi + 0x20], edx
            mov dword ptr [esi + 0x24], ebx
            mov dword ptr [esi + 0x28], ebx
    L00437cb3:
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x20]
            fxch st(3)
            fmulp st(4), st(0)
            fld dword ptr [esi + 0x28]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esi + 0x40]
            fxch st(2)
            fstp dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x2c]
            fld st(0)
            fmulp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            fld dword ptr [esi + 0x24]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(3)
            fsubp st(4), st(0)
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x30]
            fst dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esi + 0x20]
            fxch st(1)
            faddp st(3), st(0)
            fmul dword ptr [esi + 0x3c]
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x5c]
            fst dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x5c]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [esi + 0x34]
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437d60
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x2c]
            fld st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x30]
            fstp dword ptr [esi + 0x34]
            fstp st(0)
            jmp L00437d6b
    L00437d60:
            fstp st(0)
            mov dword ptr [esi + 0x2c], edx
            mov dword ptr [esi + 0x30], ebx
            mov dword ptr [esi + 0x34], ebx
    L00437d6b:
            mov eax, dword ptr [esp + 0x60]
            mov dword ptr [esi + 0x50], 2
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x27
            fld dword ptr [esi + 0x40]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fstp dword ptr [esi + 0x5c]
            fld dword ptr [eax + 4]
            fsub dword ptr [edi + 4]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x3c]
            fxch st(2)
            fstp dword ptr [esi + 0x60]
            fld dword ptr [eax + 8]
            fsub dword ptr [edi + 8]
            fst dword ptr [esp + 0x54]
            fst dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x60]
            fxch st(4)
            fmulp st(4), st(0)
            fxch st(3)
            fstp dword ptr [esp + 0x5c]
            fxch st(3)
            fmul dword ptr [esp + 0x54]
            fld dword ptr [esi + 0x40]
            fxch st(5)
            fmulp st(2), st(0)
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x5c]
            fxch st(1)
            fadd dword ptr [esp + 0x5c]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x64]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(3)
            fstp dword ptr [esp + 0x54]
            fadd dword ptr [esp + 0x5c]
            fadd dword ptr [esp + 0x54]
            fld dword ptr [esi + 0x40]
            fmulp st(3), st(0)
            fmul dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x60]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fmul dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x5c]
            fxch st(2)
            faddp st(4), st(0)
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(3)
            fadd dword ptr [esp + 0x54]
            fxch st(3)
            fstp dword ptr [esp + 0x5c]
            fmulp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fld dword ptr [esi + 0x60]
            fsub dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x64]
            fsub dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x5c]
            fxch st(2)
            fst dword ptr [esp + 0x54]
            fxch st(1)
            fst dword ptr [esp + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x60]
            fxch st(1)
            fst dword ptr [esp + 0x64]
            fxch st(1)
            fmul dword ptr [esp + 0x60]
            fxch st(1)
            fmul dword ptr [esp + 0x64]
            fxch st(2)
            fst dword ptr [esp + 0x60]
            fmul dword ptr [esp + 0x60]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x54]
            fxch st(3)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x58]
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x60]
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fstp dword ptr [esi + 0x60]
            fstp dword ptr [esi + 0x64]
            fnstsw ax
            test ah, 0x41
            jne L00437ecf
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x64]
            fld st(1)
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            fstp dword ptr [esi + 0x64]
            fstp st(0)
            jmp L00437eda
    L00437ecf:
            fstp st(0)
            mov dword ptr [esi + 0x5c], edx
            mov dword ptr [esi + 0x60], ebx
            mov dword ptr [esi + 0x64], ebx
    L00437eda:
            fld dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x40]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x40]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [esi + 0x64]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(3)
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x68]
            fld st(0)
            fmulp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x60]
            fxch st(3)
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            fmulp st(3), st(0)
            mov eax, dword ptr [esi + 0x5c]
            lea edi, [esi + 0x7c]
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x6c]
            fst dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x5c]
            fld dword ptr [esi + 0x5c]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [esi + 0x3c]
            mov dword ptr [edi], eax
            mov eax, dword ptr [esi + 0x60]
            fsubp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x5c]
            fst dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x5c]
            fxch st(1)
            faddp st(2), st(0)
            mov dword ptr [esi + 0x80], eax
            mov eax, dword ptr [esi + 0x64]
            mov dword ptr [esi + 0x84], eax
            fstp dword ptr [esi + 0x70]
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437fa3
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x68]
            fld st(2)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esi + 0x68]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x70]
            fstp st(0)
            jmp L00437fae
    L00437fa3:
            fstp st(0)
            mov dword ptr [esi + 0x68], edx
            mov dword ptr [esi + 0x6c], ebx
            mov dword ptr [esi + 0x70], ebx
    L00437fae:
            mov edx, dword ptr [esp + 0x10]
            push ecx
            lea ecx, [esp + 0x24]
            mov ax, word ptr [edx + 6]
            sub ax, 0x3ffc
            push eax
            push ecx
            call BrMatrix34Rotate
            add esp, 0xc
            lea edx, [esp + 0x20]
            lea ebp, [esi + 0x88]
            push edx
            push edi
            push ebp
            call BrMatrix34ApplyV
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(1)
            fadd dword ptr [esi + 0x5c]
            fxch st(2)
            fadd dword ptr [esi + 0x60]
            fxch st(1)
            fadd dword ptr [esi + 0x64]
            fxch st(2)
            fst dword ptr [esp + 0x68]
            fxch st(1)
            fst dword ptr [esp + 0x60]
            fxch st(2)
            fst dword ptr [esp + 0x64]
            fxch st(1)
            fst dword ptr [esp + 0x6c]
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x6c]
            fxch st(2)
            fmul dword ptr [esp + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x6c]
            fmul dword ptr [esp + 0x6c]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x68]
            fld dword ptr [esp + 0x60]
            fxch st(2)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x64]
            fxch st(3)
            fsqrt
            add esp, 0xc
            fst dword ptr [esp + 0x60]
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            fnstsw ax
            fxch st(1)
            fstp dword ptr [esi + 0x64]
            test ah, 0x41
            jne L004380a8
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x64]
            fld st(1)
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            fstp dword ptr [esi + 0x64]
            fstp st(0)
            jmp L004380b7
    L004380a8:
            fstp st(0)
            mov dword ptr [esi + 0x5c], 0x3f800000
            mov dword ptr [esi + 0x60], ebx
            mov dword ptr [esi + 0x64], ebx
    L004380b7:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [esi + 0x8c]
            fld dword ptr [esi + 0x90]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(1)
            _emit 0xd8
        _emit 0x07
            fxch st(2)
            fadd dword ptr [esi + 0x80]
            fxch st(1)
            fadd dword ptr [esi + 0x84]
            fld st(2)
            fld st(2)
            fld st(2)
            fxch st(2)
            fst dword ptr [esp + 0x5c]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x5c]
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            faddp st(1), st(0)
            fld st(4)
            fld st(4)
            fxch st(3)
            faddp st(2), st(0)
            fld st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x5c]
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fstp dword ptr [esi + 0x80]
            fstp dword ptr [esi + 0x84]
            fnstsw ax
            test ah, 0x41
            jne L00438187
            fdivr qword ptr [gDOUBLE_00589a60]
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
        _emit 0x1f
            fxch st(1)
            fstp dword ptr [esi + 0x80]
            fstp dword ptr [esi + 0x84]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret 0x14
    L00438187:
            fstp st(0)
            fstp st(0)
            mov dword ptr [edi], 0x3f800000
            mov dword ptr [esi + 0x80], ebx
            mov dword ptr [esi + 0x84], ebx
            pop edi
            fstp st(0)
            pop esi
            pop ebp
            fstp st(0)
            pop ebx
            add esp, 0x40
            ret 0x14
    }
}
