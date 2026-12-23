/* Original assembly of FUN_004321d0. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004321d0
void C2_NAKED C2_HOOK_FASTCALL FUN_004321d0(tCar_spec* pCar, br_actor* pActor, const br_vector3* pImpact_direction, br_scalar pImpact_distance, tU32 pVertex_index, tU32 pRandom_seed) {
    __asm {
            mov eax, 0x1068
            call _chkstk
            mov dword ptr [esp + 0x64], ecx
            push ebx
            push ebp
            mov ebp, edx
            push esi
            push edi
            mov dword ptr [esp + 0x5c], ebp
            mov eax, dword ptr [ebp + 0x60]
            test eax, eax
            je L00432b5e
            mov edi, dword ptr [eax]
            test edi, edi
            mov dword ptr [esp + 0x60], edi
            je L00432b5e
            mov ecx, dword ptr [edi + 0x28]
            test ecx, ecx
            je L00432b5e
            mov ecx, dword ptr [ecx + 4]
            test ecx, ecx
            mov dword ptr [esp + 0x70], ecx
            je L00432b5e
            mov eax, dword ptr [eax + 8]
            test eax, eax
            je L00432b5e
            mov esi, dword ptr [eax + 0x30]
            test esi, esi
            je L00432b5e
            mov al, byte ptr [esi + 0x14]
            test al, al
            je L00432b5e
            cmp word ptr [edi + 0x10], 0x400
            jbe L0043224e
            mov ecx, offset gMatchFloat_0058fb50
            call PDFatalError
    L0043224e:
            mov ebx, dword ptr [edi + 8]
            xor eax, eax
            mov ax, word ptr [esi + 0xa]
            lea eax, [eax + eax*4]
            lea edi, [ebx + eax*8]
            xor eax, eax
            mov ax, word ptr [esi + 0xe]
            lea ecx, [eax + eax*4]
            xor eax, eax
            fld dword ptr [ebx + ecx*8]
            _emit 0xd8
        _emit 0x27
            fstp dword ptr [esp + 0x24]
            mov ax, word ptr [esi + 0xe]
            lea edx, [eax + eax*4]
            xor eax, eax
            fld dword ptr [ebx + edx*8 + 4]
            fsub dword ptr [edi + 4]
            fstp dword ptr [esp + 0x28]
            mov ax, word ptr [esi + 0xe]
            lea eax, [eax + eax*4]
            fld dword ptr [ebx + eax*8 + 8]
            fsub dword ptr [edi + 8]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L004322e8
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            fstp st(0)
            jmp L00432304
    L004322e8:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x24], 0x3f800000
            mov dword ptr [esp + 0x28], 0
            mov dword ptr [esp + 0x2c], 0
    L00432304:
            xor eax, eax
            xor ecx, ecx
            mov ax, word ptr [esi + 0x10]
            lea edx, [eax + eax*4]
            xor eax, eax
            fld dword ptr [ebx + edx*8]
            _emit 0xd8
        _emit 0x27
            fstp dword ptr [esp + 0x10]
            mov cx, word ptr [esi + 0x10]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            lea ecx, [ecx + ecx*4]
            fld dword ptr [ebx + ecx*8 + 4]
            fsub dword ptr [edi + 4]
            fstp dword ptr [esp + 0x14]
            mov ax, word ptr [esi + 0x10]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            lea edx, [eax + eax*4]
            fld dword ptr [ebx + edx*8 + 8]
            fsub dword ptr [edi + 8]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00432393
            fdivr qword ptr [gDOUBLE_00589a60]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fstp st(0)
            jmp L004323af
    L00432393:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x3f800000
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x18], 0
    L004323af:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x14]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x10]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fld st(1)
            fmul st(0), st(2)
            fxch st(5)
            fmul dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(4)
            fsubp st(1), st(0)
            fld st(0)
            fmul st(0), st(1)
            fxch st(4)
            fsubp st(3), st(0)
            fxch st(3)
            faddp st(4), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(4), st(0)
            fxch st(3)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00432448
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
            fstp dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x4c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00432468
    L00432448:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x44], 0x3f800000
            mov dword ptr [esp + 0x48], 0
            mov dword ptr [esp + 0x4c], 0
    L00432468:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(3)
            fsub dword ptr [esp + 0x18]
            fxch st(1)
            fstp st(2)
            fld st(1)
            fld st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L00432513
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
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x40]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L00432533
    L00432513:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x38], 0x3f800000
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
    L00432533:
            mov ecx, dword ptr [ebp + 0xc]
            lea eax, [ebp + 0x2c]
            push eax
            xor eax, eax
            mov edx, dword ptr [ecx + 0x60]
            mov ax, word ptr [esi + 0x12]
            lea ecx, [esp + 0x14]
            mov edx, dword ptr [edx]
            lea eax, [eax + eax*4]
            mov edx, dword ptr [edx + 8]
            lea edx, [edx + eax*8]
            call DrMatrix34ApplyLPInverse
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x27
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fsub dword ptr [edi + 4]
            fld dword ptr [esp + 0x3c]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fxch st(2)
            fsub dword ptr [edi + 8]
            fxch st(3)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            je L004325c0
            fstp st(0)
            mov dword ptr [esp + 0x6c], 0
            jmp L004325f7
    L004325c0:
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            mov dword ptr [esp + 0x6c], eax
    L004325f7:
            mov eax, dword ptr [esp + 0x107c]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x50]
            fcomp dword ptr [gFLOAT_00589ad8]
            fnstsw ax
            test ah, 0x41
            jne L00432b5e
            mov eax, dword ptr [esp + 0x1084]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esp + 0x38]
            fxch st(1)
            and eax, 0xffff
            lea eax, [eax + eax*4]
            fsub dword ptr [ebx + eax*8]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            lea ebp, [ebx + eax*8]
            fld dword ptr [edi + 4]
            fsub dword ptr [ebp + 4]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [edi + 8]
            fsub dword ptr [ebp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x50]
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00432b5e
            fld dword ptr [esp + 0x1080]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00432b5e
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [esp + 0x1080]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld st(1)
            fmulp st(2), st(0)
            fsubp st(1), st(0)
            mov ecx, dword ptr [esp + 0x1088]
            push ecx
            fsqrt
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0x24]
            call srand
            fld dword ptr [gChance_of_inverse_buckle]
            add esp, 4
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L00432716
            fld dword ptr [esp + 0x20]
            fchs
            fstp dword ptr [esp + 0x20]
    L00432716:
            fld dword ptr [esi + 0x18]
            fadd dword ptr [esp + 0x20]
            fst dword ptr [esp + 0x34]
            fabs
            fsub dword ptr [esi + 0x1c]
            fld dword ptr [esp + 0x34]
            fld st(1)
            fcomp dword ptr [gCrushZero]
            fstp dword ptr [esi + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L0043275f
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gCrushZero]
            mov byte ptr [esi + 0x14], 0
            fnstsw ax
            test ah, 0x41
            jne L00432b6b
            fld dword ptr [esp + 0x20]
            fsub st(0), st(1)
            fstp dword ptr [esp + 0x20]
    L0043275f:
            fstp st(0)
    L00432761:
            push 0x3f333333
            push 0x3e99999a
            call SRandomBetween
            fmul dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x58], 0x3ffc
            mov dword ptr [esp + 0x34], 0xc004
            mov dword ptr [esp + 0x54], 0
            cmp word ptr [edx + 0x10], 0
            fstp dword ptr [esp + 0x68]
            jbe L00432a03
    L0043279f:
            mov edx, dword ptr [esp + 0x54]
            mov eax, dword ptr [esp + 0x107c]
            and edx, 0xffff
            fld dword ptr [eax + 8]
            lea ecx, [edx + edx*4]
            fld dword ptr [ebx + ecx*8]
            _emit 0xd8
        _emit 0x65
        _emit 0x00
            fld dword ptr [eax + 4]
            lea ecx, [ebx + ecx*8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 4]
            fsub dword ptr [ebp + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 8]
            fsub dword ptr [ebp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00432920
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [esp + 0x68]
            fst dword ptr [esp + 0x64]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L004328c4
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x21
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [edi + 4]
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [edi + 8]
            fsub dword ptr [ecx + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            fmul st(0), st(1)
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L004328ba
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [esp + 0x64]
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L004328ae
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x20]
            fdiv st(0), st(1)
            fstp dword ptr [esp + edx*4 + 0x78]
            fstp st(0)
            jmp L004328d4
    L004328ae:
            fstp st(0)
            mov dword ptr [esp + edx*4 + 0x78], 0
            jmp L004328d4
    L004328ba:
            mov dword ptr [esp + edx*4 + 0x78], 0
            jmp L004328d4
    L004328c4:
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x68]
            fstp dword ptr [esp + edx*4 + 0x78]
    L004328d4:
            fld dword ptr [esp + edx*4 + 0x78]
            fld dword ptr [esp + edx*4 + 0x78]
            fld dword ptr [esp + edx*4 + 0x78]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            _emit 0xd9
        _emit 0x01
            fadd dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [esp + 0x14]
            fadd dword ptr [ecx + 4]
            fstp dword ptr [ecx + 4]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [ecx + 8]
            fstp dword ptr [ecx + 8]
            jmp L00432928
    L00432920:
            mov dword ptr [esp + edx*4 + 0x78], 0
    L00432928:
            mov eax, dword ptr [esp + 0x70]
            lea edx, [edx + edx*4]
            test byte ptr [eax + edx*2 + 6], 2
            je L004329ec
            _emit 0xd9
        _emit 0x01
            _emit 0xd8
        _emit 0x27
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 4]
            fsub dword ptr [edi + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fld dword ptr [ecx + 8]
            fsub dword ptr [edi + 8]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L004329ea
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fpatan
            fmul qword ptr [gDOUBLE_00589ad0]
            call _ftol
            mov edx, dword ptr [esp + 0x34]
            mov ecx, eax
            sub ecx, edx
            cmp cx, 0x7ff8
            jae L004329d7
            mov dword ptr [esp + 0x34], eax
    L004329d7:
            mov edx, dword ptr [esp + 0x58]
            sub edx, eax
            cmp dx, 0x7ff8
            jae L004329ec
            mov dword ptr [esp + 0x58], eax
            jmp L004329ec
    L004329ea:
            fstp st(0)
    L004329ec:
            mov eax, dword ptr [esp + 0x54]
            mov ecx, dword ptr [esp + 0x60]
            inc eax
            cmp ax, word ptr [ecx + 0x10]
            mov dword ptr [esp + 0x54], eax
            jb L0043279f
    L00432a03:
            mov edx, dword ptr [esp + 0x6c]
            mov ebp, dword ptr [esp + 0x34]
            mov ax, word ptr [esi + 4]
            mov ebx, dword ptr [esp + 0x58]
            mov ecx, edx
            sub edx, ebp
            sub ecx, ebx
            mov ebx, eax
            lea edx, [edx + eax + 0x3ffc]
            add ecx, eax
            mov ebp, edx
            sub ebx, ecx
            sub ebp, ecx
            mov word ptr [esi + 2], cx
            cmp bx, bp
            mov word ptr [esi + 6], dx
            mov word ptr [esi + 8], bp
            mov byte ptr [esp + 0x33], 0
            jbe L00432a7f
            mov ebx, eax
            sub ebx, edx
            cmp bx, 0x7ff8
            jae L00432a64
            mov ebx, dword ptr [esp + 0x5c]
            sub edx, eax
            mov ecx, ebx
            call PipeSingleFlap
            mov dx, word ptr [esi + 6]
            mov al, 1
            mov word ptr [esi + 4], dx
            jmp L00432a87
    L00432a64:
            mov ebx, dword ptr [esp + 0x5c]
            mov edx, ecx
            sub edx, eax
            mov ecx, ebx
            call PipeSingleFlap
            mov ax, word ptr [esi + 2]
            mov word ptr [esi + 4], ax
            mov al, 1
            jmp L00432a87
    L00432a7f:
            mov al, byte ptr [esp + 0x33]
            mov ebx, dword ptr [esp + 0x5c]
    L00432a87:
            test al, al
            je L00432af0
            fld dword ptr [edi + 8]
            fchs
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 4]
            fchs
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            _emit 0xd9
        _emit 0x07
            fchs
            push ecx
            lea edi, [ebx + 0x2c]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edi
            call BrMatrix34Translate
            mov dx, word ptr [esi + 4]
            add esp, 0x10
            lea ecx, [esp + 0x24]
            push ecx
            push edx
            push edi
            call BrMatrix34PostRotate
            mov ecx, dword ptr [ebx + 0xc]
            xor eax, eax
            mov ax, word ptr [esi + 0xc]
            add esp, 0xc
            mov edx, dword ptr [ecx + 0x60]
            lea eax, [eax + eax*4]
            mov ecx, dword ptr [edx]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + eax*8 + 8]
            push ecx
            lea eax, [edx + eax*8]
            mov edx, dword ptr [eax + 4]
            mov eax, dword ptr [eax]
            push edx
            push eax
            push edi
            call BrMatrix34PostTranslate
            add esp, 0x10
    L00432af0:
            mov al, byte ptr [esi]
            mov byte ptr [esi + 0x15], 1
            test al, al
            jne L00432b4c
            mov ecx, dword ptr [gCount_toggled_doors]
            cmp ecx, 0x10
            je L00432b4c
            xor eax, eax
            test ecx, ecx
            jle L00432b1c
            mov edx, offset gToggled_doors
    L00432b10:
            cmp dword ptr [edx], ebx
            je L00432b4c
            inc eax
            add edx, 0x10
            cmp eax, ecx
            jl L00432b10
    L00432b1c:
            mov edx, dword ptr [esp + 0x74]
            mov eax, ecx
            shl eax, 4
            inc ecx
            mov dword ptr [eax + gToggled_doors], ebx
            mov dword ptr [eax + gToggled_doors+0x4], edx
            mov dword ptr [eax + gToggled_doors+0x8], 1
            mov dword ptr [eax + gToggled_doors+0xc], 0
            mov dword ptr [gCount_toggled_doors], ecx
    L00432b4c:
            mov ecx, dword ptr [esp + 0x60]
            lea eax, [esp + 0x78]
            push eax
            lea edx, [esp + 0x48]
            call FUN_004c6e40
    L00432b5e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1068
            ret 0x10
    L00432b6b:
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x20]
            jmp L00432761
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
