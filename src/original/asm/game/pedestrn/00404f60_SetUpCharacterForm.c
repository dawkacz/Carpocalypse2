/* Original assembly of SetUpCharacterForm. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00404f60
C2_NAKED tPed_form* C2_HOOK_FASTCALL SetUpCharacterForm(const char* pName) {
    __asm {
            mov eax, 0x31ac
            call _chkstk
            mov dword ptr [esp + 0x3c], 0
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0xb0], esi
            call BonerOpenCharacterForm
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jne L00404f9a
            push esi
            push 0x86
            call FatalError
            add esp, 8
    L00404f9a:
            push 0x8c
            push 0x50
            call BrMemAllocate
            mov ebx, eax
            add esp, 8
            test ebx, ebx
            mov dword ptr [esp + 0x18], ebx
            jne L00404fc1
            push eax
            push 0x87
            call FatalError
            add esp, 8
    L00404fc1:
            mov esi, dword ptr [esp + 0x10]
            mov ecx, esi
            call GetAnInt
            mov ecx, esi
            mov dword ptr [esp + 0x24], eax
            call GetAnInt
            mov ecx, esi
            mov dword ptr [esp + 0x2c], eax
            call GetAnInt
            mov ecx, esi
            mov dword ptr [esp + 0x50], eax
            call GetAnInt
            lea edx, [esp + 0xe4]
            mov ecx, esi
            mov byte ptr [ebx + 0x2d], al
            call GetALineAndDontArgue
            xor ebp, ebp
            mov edi, offset gPed_remaps
    L00405005:
            mov esi, dword ptr [edi]
            test esi, esi
            je L00405043
            lea eax, [esp + 0xe4]
    L00405012:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00405036
            test cl, cl
            je L00405032
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00405036
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405012
    L00405032:
            xor eax, eax
            jmp L0040503b
    L00405036:
            sbb eax, eax
            sbb eax, -1
    L0040503b:
            test eax, eax
            je L004067a8
    L00405043:
            add edi, 4
            inc ebp
            cmp edi, offset gPed_personalities
            jl L00405005
            lea ecx, [esp + 0xe4]
            call ReadRemap
    L0040505b:
            mov ebp, dword ptr [esp + 0x10]
            mov dword ptr [ebx + 0x44], eax
            mov ecx, ebp
            xor edi, edi
            call PFfeof
            test eax, eax
            jne L0040511a
    L00405073:
            test edi, edi
            jne L0040511a
            lea edx, [esp + 0xe4]
            mov ecx, ebp
            call GetALineAndDontArgue
            mov esi, 0x58f3ec
            lea eax, [esp + 0xe4]
    L00405095:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004050b9
            test cl, cl
            je L004050b5
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004050b9
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405095
    L004050b5:
            xor eax, eax
            jmp L004050be
    L004050b9:
            sbb eax, eax
            sbb eax, -1
    L004050be:
            test eax, eax
            je L00405104
            mov esi, 0x58f3f8
            lea eax, [esp + 0xe4]
    L004050ce:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004050f2
            test cl, cl
            je L004050ee
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004050f2
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004050ce
    L004050ee:
            xor eax, eax
            jmp L004050f7
    L004050f2:
            sbb eax, eax
            sbb eax, -1
    L004050f7:
            xor ecx, ecx
            test eax, eax
            sete cl
            mov edi, ecx
            test edi, edi
            je L00405107
    L00405104:
            inc byte ptr [ebx + 0x29]
    L00405107:
            mov ebp, dword ptr [esp + 0x10]
            mov ecx, ebp
            call PFfeof
            test eax, eax
            je L00405073
    L0040511a:
            mov al, byte ptr [esp + 0x24]
            mov dl, byte ptr [esp + 0x2c]
            mov byte ptr [ebx + 0x2b], al
            mov eax, dword ptr [esp + 0x50]
            push 0x8d
            mov byte ptr [ebx + 0x2c], dl
            lea ecx, [eax*8]
            mov byte ptr [ebx + 0x2a], al
            push ecx
            call BrMemAllocate
            mov edx, dword ptr [esp + 0x2c]
            add esp, 8
            mov dword ptr [ebx + 0x30], eax
            lea eax, [edx*8]
            push 0x8e
            push eax
            call BrMemAllocate
            mov ecx, dword ptr [esp + 0x34]
            add esp, 8
            mov dword ptr [ebx + 0x38], eax
            lea edx, [ecx*8]
            push 0x8f
            push edx
            call BrMemAllocate
            mov dword ptr [ebx + 0x34], eax
            xor eax, eax
            mov al, byte ptr [ebx + 0x29]
            add esp, 8
            lea ecx, [eax + eax*2]
            push 0x90
            lea edx, [eax + ecx*4]
            shl edx, 2
            push edx
            call BrMemAllocate
            add esp, 8
            mov ecx, ebp
            mov dword ptr [ebx + 0x3c], eax
            call PFrewind
            mov esi, 5
    L004051aa:
            lea edx, [esp + 0xe4]
            mov ecx, ebp
            call GetALineAndDontArgue
            dec esi
            jne L004051aa
            lea edx, [esp + 0xe4]
            mov ecx, ebp
            call GetALineAndDontArgue
            lea esi, [esp + 0xe4]
            mov eax, 0x58f408
    L004051d5:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004051f9
            test cl, cl
            je L004051f5
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004051f9
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004051d5
    L004051f5:
            xor eax, eax
            jmp L004051fe
    L004051f9:
            sbb eax, eax
            sbb eax, -1
    L004051fe:
            test eax, eax
            je L00405214
            push 0x58f408
            push 0x8f
            call FatalError
            add esp, 8
    L00405214:
            mov eax, dword ptr [esp + 0x2c]
            xor esi, esi
            test eax, eax
            jle L00405244
    L0040521e:
            xor eax, eax
            push 0x91
            mov al, byte ptr [ebx + 0x29]
            shl eax, 2
            push eax
            call BrMemAllocate
            mov ecx, dword ptr [ebx + 0x34]
            add esp, 8
            mov dword ptr [ecx + esi*8 + 4], eax
            mov eax, dword ptr [esp + 0x2c]
            inc esi
            cmp esi, eax
            jl L0040521e
    L00405244:
            mov al, byte ptr [ebx + 0x29]
            mov dword ptr [esp + 0x54], 0
            test al, al
            jbe L00405b9b
            xor ebx, ebx
            mov dword ptr [esp + 0x40], ebx
            mov dword ptr [esp + 0x20], ebx
    L00405261:
            mov esi, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, ebx
            add edx, dword ptr [esi + 0x3c]
            call GetALineAndDontArgue
            mov edx, dword ptr [esi + 0x3c]
            xor edi, edi
            mov dword ptr [ebx + edx + 0x2c], edi
            mov eax, dword ptr [esi + 0x44]
            cmp eax, edi
            je L004052f6
            mov ecx, dword ptr [eax + 0x28]
            cmp ecx, edi
            mov dword ptr [esp + 0x1c], ecx
            jle L004052f6
            mov ecx, dword ptr [esi + 0x3c]
            mov eax, dword ptr [eax + 0x2c]
            mov dword ptr [esp + 0x28], eax
            mov ebp, eax
            lea edx, [ebx + ecx]
            mov dword ptr [esp + 0x14], edx
    L004052a1:
            mov esi, dword ptr [esp + 0x14]
            mov eax, ebp
    L004052a7:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004052cb
            test cl, cl
            je L004052c7
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004052cb
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004052a7
    L004052c7:
            xor eax, eax
            jmp L004052d0
    L004052cb:
            sbb eax, eax
            sbb eax, -1
    L004052d0:
            test eax, eax
            je L004052e2
            mov eax, dword ptr [esp + 0x1c]
            inc edi
            add ebp, 0x40
            cmp edi, eax
            jl L004052a1
            jmp L004052f2
    L004052e2:
            mov eax, dword ptr [esp + 0x28]
            shl edi, 6
            add edi, eax
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [eax + 0x2c], edi
    L004052f2:
            mov esi, dword ptr [esp + 0x18]
    L004052f6:
            mov ecx, dword ptr [esp + 0x10]
            call GetAScalar
            fmul qword ptr [gMatchDouble_00589378]
            fld dword ptr [esp + 0x4c]
            fxch st(1)
            fst dword ptr [esp + 0x48]
            fcomp dword ptr [gFloat_00589358]
            fadd dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 0x40
            fstp dword ptr [esp + 0x4c]
            jne L00405aa4
            mov edi, dword ptr [esp + 0x10]
            push 9
            mov edx, offset gPed_form_collision_type_names
            mov ecx, edi
            call GetALineAndInterpretCommand
            mov edx, offset gPed_form_bone_joint_type_names
            mov ecx, edi
            push 0xa
            mov dword ptr [esp + 0x20], eax
            call GetALineAndInterpretCommand
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x28], esi
            jle L0040536a
            mov ecx, edi
            call GetAnInt
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [ecx + 0x3c]
            mov byte ptr [ebx + edx + 0x28], al
            jmp L00405376
    L0040536a:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [eax + 0x3c]
            mov byte ptr [ebx + ecx + 0x28], 0xff
    L00405376:
            test esi, esi
            jle L004059d0
            cmp esi, 8
            jge L004059d0
            mov ecx, dword ptr [esp + 0x10]
            call GetAnInt
            mov ebp, eax
            mov edx, 0xdb
            mov ecx, ebp
            call AllocatePhysicsJoint
            mov edi, eax
            mov eax, dword ptr [esp + 0x28]
            xor ebx, ebx
            test ebp, ebp
            mov dword ptr [edi], eax
            mov dword ptr [edi + 0x50], ebp
            jle L00405648
            lea esi, [edi + 0x5c]
            mov dword ptr [esp + 0x58], ebp
    L004053ba:
            test ebx, ebx
            je L00405416
            mov ecx, dword ptr [esp + 0x10]
            xor ebx, ebx
            call GetAScalar
            fstp dword ptr [esp + 0x14]
            lea ebp, [esi - 0x14]
            mov ecx, esi
            push ebp
            lea edx, [ebp - 0xc]
            call DRVector3SafeCross
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_00589380]
            push ebp
            call _ftol
            lea edx, [esp + 0x1e8]
            push eax
            push edx
            call BrMatrix34Rotate
            add esp, 0xc
            lea eax, [esp + 0x1e4]
            lea ebp, [esi + 0xc]
            push eax
            push esi
            push ebp
            call BrMatrix34ApplyV
            add esp, 0xc
            jmp L00405550
    L00405416:
            mov ebx, dword ptr [esp + 0x10]
            push 2
            mov edx, offset gPed_form_joint_limit_type_names
            mov ecx, ebx
            call GetALineAndInterpretCommand
            mov edx, esi
            mov ecx, ebx
            mov dword ptr [esi - 8], eax
            call GetAVector3
            lea ebp, [esi + 0xc]
            mov ecx, ebx
            mov edx, ebp
            call GetAVector3
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x20]
            mov edx, dword ptr [ecx + 0x3c]
            mov ecx, dword ptr [eax + edx + 0x2c]
            test ecx, ecx
            je L004054b1
            mov edx, esi
            mov dword ptr [esp + 0x14], esi
            add ecx, 0x28
            mov dword ptr [esp + 0x30], 3
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x5c], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [esp + 0x60], eax
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0x64], edx
    L00405478:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            mov eax, dword ptr [esp + 0x14]
            fld dword ptr [esp + edx*4 + 0x5c]
            fst dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x18
            cmp dword ptr [ecx], ebx
            jl L0040549c
            fld dword ptr [esp + 0x44]
            fchs
            _emit 0xd9
        _emit 0x18
    L0040549c:
            add eax, 4
            add ecx, 4
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x30]
            dec eax
            mov dword ptr [esp + 0x30], eax
            jne L00405478
    L004054b1:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 0x3c]
            movsx eax, byte ptr [edx + ecx + 0x28]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            mov ecx, dword ptr [ecx + eax*4 + 0x2c]
            test ecx, ecx
            je L0040552d
            mov edx, ebp
            mov dword ptr [esp + 0x14], ebp
            add ecx, 0x28
            mov dword ptr [esp + 0x30], 3
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x34], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [esp + 0x38], eax
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0x3c], edx
    L004054f4:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            mov eax, dword ptr [esp + 0x14]
            fld dword ptr [esp + edx*4 + 0x34]
            fst dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x18
            cmp dword ptr [ecx], ebx
            jl L00405518
            fld dword ptr [esp + 0x44]
            fchs
            _emit 0xd9
        _emit 0x18
    L00405518:
            add eax, 4
            add ecx, 4
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x30]
            dec eax
            mov dword ptr [esp + 0x30], eax
            jne L004054f4
    L0040552d:
            mov eax, dword ptr [esi - 8]
            mov ecx, dword ptr [esp + 0x10]
            xor ebx, ebx
            cmp eax, 1
            sete bl
            call GetAScalar
            call _ftol
            mov ecx, eax
            call FastFloatCos
            fstp dword ptr [esi - 4]
    L00405550:
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L004055b1
            fdivr qword ptr [gMatchDouble_00589370]
            xor ecx, ecx
            _emit 0xd9
        _emit 0x06
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 4]
            fmul st(0), st(1)
            fstp dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fmul st(0), st(1)
            fstp dword ptr [esi + 8]
            fstp st(0)
            jmp L004055c1
    L004055b1:
            xor ecx, ecx
            mov dword ptr [esi], 0x3f800000
            mov dword ptr [esi + 4], ecx
            mov dword ptr [esi + 8], ecx
            fstp st(0)
    L004055c1:
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L00405623
            fdivr qword ptr [gMatchDouble_00589370]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fld dword ptr [esi + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x14]
            fmul st(0), st(1)
            fstp dword ptr [esi + 0x14]
            fstp st(0)
            jmp L00405632
    L00405623:
            mov dword ptr [ebp], 0x3f800000
            mov dword ptr [esi + 0x10], ecx
            fstp st(0)
            mov dword ptr [esi + 0x14], ecx
    L00405632:
            mov eax, dword ptr [esp + 0x58]
            add esi, 0x20
            dec eax
            mov dword ptr [esp + 0x58], eax
            jne L004053ba
            mov eax, dword ptr [esp + 0x28]
    L00405648:
            cmp eax, 1
            je L00405656
            cmp eax, 4
            jne L004059d2
    L00405656:
            mov ecx, dword ptr [esp + 0x10]
            lea esi, [edi + 0x38]
            mov edx, esi
            call GetAVector3
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [edi + 0x3c]
            mov edx, dword ptr [edi + 0x40]
            mov dword ptr [edi + 0x44], eax
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [edi + 0x48], ecx
            mov dword ptr [edi + 0x4c], edx
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 0x3c]
            mov ecx, dword ptr [edx + ecx + 0x2c]
            test ecx, ecx
            je L004056de
            mov eax, esi
            mov ebp, esi
            add ecx, 0x28
            mov dword ptr [esp + 0x28], 3
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x68], edx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x6c], edx
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x70], eax
    L004056ab:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            fld dword ptr [esp + edx*4 + 0x68]
            fst dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            cmp dword ptr [ecx], ebx
            jl L004056cd
            fld dword ptr [esp + 0x44]
            fchs
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
    L004056cd:
            mov eax, dword ptr [esp + 0x28]
            add ecx, 4
            add ebp, 4
            dec eax
            mov dword ptr [esp + 0x28], eax
            jne L004056ab
    L004056de:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [ecx + 0x3c]
            movsx eax, byte ptr [edx + ecx + 0x28]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            mov ecx, dword ptr [ecx + eax*4 + 0x2c]
            test ecx, ecx
            je L00405753
            lea ebp, [edi + 0x44]
            add ecx, 0x28
            mov edx, ebp
            mov dword ptr [esp + 0x28], 3
            mov eax, dword ptr [edx]
            mov dword ptr [esp + 0x74], eax
            mov eax, dword ptr [edx + 4]
            mov dword ptr [esp + 0x78], eax
            mov edx, dword ptr [edx + 8]
            mov dword ptr [esp + 0x7c], edx
    L00405720:
            mov eax, dword ptr [ecx]
            mov ebx, 3
            cdq
            idiv ebx
            fld dword ptr [esp + edx*4 + 0x74]
            fst dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            cmp dword ptr [ecx], ebx
            jl L00405742
            fld dword ptr [esp + 0x44]
            fchs
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
    L00405742:
            mov eax, dword ptr [esp + 0x28]
            add ecx, 4
            add ebp, 4
            dec eax
            mov dword ptr [esp + 0x28], eax
            jne L00405720
    L00405753:
            fld dword ptr [edi + 0x3c]
            _emit 0xd9
        _emit 0x06
            fabs
            fxch st(1)
            fld st(1)
            fxch st(1)
            fabs
            fstp dword ptr [esp + 0x30]
            fcomp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 0x41
            jne L00405840
            fld dword ptr [edi + 0x40]
            fabs
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00405840
            fstp st(0)
            fld dword ptr [edi + 0x40]
            fld dword ptr [edi + 0x3c]
            fmul dword ptr [g_Ped_y_unit_vector+0x8]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector+0x4]
            fld dword ptr [edi + 0x40]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [edi + 0x20]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [g_Ped_y_unit_vector+0x8]
            fld dword ptr [edi + 0x3c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x24]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector+0x4]
            fld dword ptr [edi + 0x3c]
            fxch st(2)
            fmul dword ptr [g_Ped_y_unit_vector]
            fld dword ptr [edi + 0x40]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x28]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector+0x8]
            fld dword ptr [edi + 0x40]
            fxch st(2)
            fmul dword ptr [g_Ped_z_unit_vector+0x4]
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x2c]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [g_Ped_z_unit_vector+0x8]
            fld dword ptr [edi + 0x3c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x30]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector+0x4]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector]
            fsubp st(1), st(0)
            fstp dword ptr [edi + 0x34]
            jmp L004059d2
    L00405840:
            fld dword ptr [esp + 0x30]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0040591e
            fld dword ptr [edi + 0x40]
            fabs
            fld dword ptr [esp + 0x30]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0040591e
            fld dword ptr [edi + 0x40]
            fld dword ptr [edi + 0x3c]
            fmul dword ptr [g_Ped_x_unit_vector+0x8]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector+0x4]
            fld dword ptr [edi + 0x40]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [edi + 0x20]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [g_Ped_x_unit_vector+0x8]
            fld dword ptr [edi + 0x3c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x24]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector+0x4]
            fld dword ptr [edi + 0x3c]
            fxch st(2)
            fmul dword ptr [g_Ped_x_unit_vector]
            fld dword ptr [edi + 0x40]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x28]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector+0x8]
            fld dword ptr [edi + 0x40]
            fxch st(2)
            fmul dword ptr [g_Ped_z_unit_vector+0x4]
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x2c]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [g_Ped_z_unit_vector+0x8]
            fld dword ptr [edi + 0x3c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x30]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector+0x4]
            fxch st(1)
            fmul dword ptr [g_Ped_z_unit_vector]
            fsubp st(1), st(0)
            fstp dword ptr [edi + 0x34]
            jmp L004059d2
    L0040591e:
            fld dword ptr [edi + 0x40]
            fld dword ptr [edi + 0x3c]
            fmul dword ptr [g_Ped_x_unit_vector+0x8]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector+0x4]
            fld dword ptr [edi + 0x40]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(2)
            fstp dword ptr [edi + 0x20]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [g_Ped_x_unit_vector+0x8]
            fld dword ptr [edi + 0x3c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x24]
            fxch st(1)
            fmul dword ptr [g_Ped_x_unit_vector+0x4]
            fld dword ptr [edi + 0x3c]
            fxch st(2)
            fmul dword ptr [g_Ped_x_unit_vector]
            fld dword ptr [edi + 0x40]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x28]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector+0x8]
            fld dword ptr [edi + 0x40]
            fxch st(2)
            fmul dword ptr [g_Ped_y_unit_vector+0x4]
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x2c]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fmul dword ptr [g_Ped_y_unit_vector+0x8]
            fld dword ptr [edi + 0x3c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [edi + 0x30]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector+0x4]
            fxch st(1)
            fmul dword ptr [g_Ped_y_unit_vector]
            fsubp st(1), st(0)
            fstp dword ptr [edi + 0x34]
            jmp L004059d2
    L004059d0:
            xor edi, edi
    L004059d2:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 0x3c]
            mov eax, dword ptr [esp + 0x2c]
            mov dword ptr [edx + ecx + 0x30], edi
            xor edi, edi
            test eax, eax
            jle L00405acd
            mov ebp, dword ptr [esp + 0x18]
            mov ebx, dword ptr [esp + 0x40]
    L004059f7:
            push 0x92
            push 0x4d8
            call BrMemAllocate
            mov ecx, dword ptr [ebp + 0x34]
            add esp, 8
            mov edx, dword ptr [ecx + edi*8 + 4]
            mov dword ptr [edx + ebx], eax
            mov eax, dword ptr [ebp + 0x34]
            mov edx, dword ptr [esp + 0x48]
            mov ecx, dword ptr [eax + edi*8 + 4]
            mov al, byte ptr [esp + 0x54]
            mov esi, dword ptr [ecx + ebx]
            mov byte ptr [esi + 0x190], al
            mov eax, dword ptr [esp + 0x1c]
            cmp eax, 8
            mov dword ptr [esi + 4], edx
            ja L00405a8e
            mov ecx, eax
            jmp dword ptr [ecx*4 + 0x4067b4]
            mov ecx, 0xf7
            call AllocateBoxCollisionShape
            mov dword ptr [esi + 0x20], eax
            jmp L00405a8e
            push 0xf7
            mov edx, 1
            mov ecx, 2
            call AllocateWireFrameCollisionShape
            mov dword ptr [esi + 0x20], eax
            mov edx, dword ptr [eax + 0x44]
            mov byte ptr [edx], 0
            mov eax, dword ptr [esi + 0x20]
            mov ecx, dword ptr [eax + 0x44]
            mov byte ptr [ecx + 1], 1
            jmp L00405a8e
            mov ecx, 0xf7
            call AllocateShapeSphere
            mov dword ptr [esi + 0x20], eax
            jmp L00405a8e
            mov dword ptr [esi + 0x20], 0
    L00405a8e:
            mov edx, dword ptr [ebp + 0x34]
            mov eax, dword ptr [esp + 0x2c]
            mov byte ptr [edx + edi*8], 0
            inc edi
            cmp edi, eax
            jl L004059f7
            jmp L00405acd
    L00405aa4:
            mov ecx, dword ptr [esp + 0x2c]
            xor eax, eax
            test ecx, ecx
            jle L00405acd
            mov edx, dword ptr [esp + 0x40]
    L00405ab2:
            mov edi, dword ptr [esi + 0x34]
            inc eax
            cmp eax, ecx
            mov edi, dword ptr [edi + eax*8 - 4]
            mov dword ptr [edi + edx], 0
            mov edi, dword ptr [esi + 0x34]
            mov byte ptr [edi + eax*8 - 8], 0
            jl L00405ab2
    L00405acd:
            mov ecx, dword ptr [esp + 0x10]
            lea edx, [esp + 0xe4]
            call GetALineAndDontArgue
            lea esi, [esp + 0xe4]
            mov eax, 0x58f3ec
    L00405ae9:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00405b11
            test cl, cl
            je L00405b0d
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00405b11
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405ae9
    L00405b0d:
            xor eax, eax
            jmp L00405b16
    L00405b11:
            sbb eax, eax
            sbb eax, -1
    L00405b16:
            test eax, eax
            je L00405b69
            lea esi, [esp + 0xe4]
            mov eax, 0x58f3f8
    L00405b26:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L00405b4e
            test cl, cl
            je L00405b4a
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L00405b4e
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405b26
    L00405b4a:
            xor eax, eax
            jmp L00405b53
    L00405b4e:
            sbb eax, eax
            sbb eax, -1
    L00405b53:
            test eax, eax
            je L00405b69
            push 0x58f3ec
            push 0x8f
            call FatalError
            add esp, 8
    L00405b69:
            mov ebp, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x54]
            mov ebx, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x40]
            xor ecx, ecx
            inc eax
            mov cl, byte ptr [ebp + 0x29]
            add ebx, 0x34
            add esi, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x40], esi
            jl L00405261
            jmp L00405b9f
    L00405b9b:
            mov ebp, dword ptr [esp + 0x18]
    L00405b9f:
            mov eax, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x10]
            xor esi, esi
            test eax, eax
            jle L00405bf1
    L00405bad:
            push 0x93
            push 0x4d8
            call BrMemAllocate
            mov edx, dword ptr [ebp + 0x38]
            mov ecx, dword ptr [esp + 0x54]
            add esp, 8
            mov dword ptr [edx + esi*8 + 4], eax
            mov eax, dword ptr [ebp + 0x38]
            mov edi, dword ptr [eax + esi*8 + 4]
            mov dword ptr [edi + 4], ecx
            mov ecx, 0xf7
            call AllocateBoxCollisionShape
            mov dword ptr [edi + 0x20], eax
            mov edx, dword ptr [ebp + 0x38]
            mov eax, dword ptr [esp + 0x24]
            mov byte ptr [edx + esi*8], 0
            inc esi
            cmp esi, eax
            jl L00405bad
    L00405bf1:
            mov eax, dword ptr [esp + 0x50]
            xor edi, edi
            test eax, eax
            jle L00405c62
    L00405bfb:
            xor eax, eax
            push 0x94
            mov al, byte ptr [ebp + 0x29]
            shl eax, 2
            push eax
            call BrMemAllocate
            mov ecx, dword ptr [ebp + 0x30]
            add esp, 8
            xor esi, esi
            mov dword ptr [ecx + edi*8 + 4], eax
            mov al, byte ptr [ebp + 0x29]
            test al, al
            jbe L00405c51
    L00405c21:
            push 0
            push 1
            call BrActorAllocate
            mov edx, dword ptr [ebp + 0x30]
            add esp, 8
            inc esi
            mov ecx, dword ptr [edx + edi*8 + 4]
            mov dword ptr [ecx + esi*4 - 4], eax
            mov edx, dword ptr [ebp + 0x30]
            mov eax, dword ptr [edx + edi*8 + 4]
            xor edx, edx
            mov ecx, dword ptr [eax + esi*4 - 4]
            mov byte ptr [ecx + 0x20], 4
            mov dl, byte ptr [ebp + 0x29]
            cmp esi, edx
            jl L00405c21
    L00405c51:
            mov eax, dword ptr [ebp + 0x30]
            inc edi
            mov byte ptr [eax + edi*8 - 8], 0
            mov eax, dword ptr [esp + 0x50]
            cmp edi, eax
            jl L00405bfb
    L00405c62:
            lea edx, [esp + 0xe4]
            mov ecx, ebx
            call GetALineAndDontArgue
            lea esi, [esp + 0xe4]
            mov eax, offset gMatchString_0058f434
    L00405c7c:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00405ca0
            test cl, cl
            je L00405c9c
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00405ca0
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405c7c
    L00405c9c:
            xor eax, eax
            jmp L00405ca5
    L00405ca0:
            sbb eax, eax
            sbb eax, -1
    L00405ca5:
            test eax, eax
            je L00405cbb
            push offset gMatchString_0058f434
            push 0x8f
            call FatalError
            add esp, 8
    L00405cbb:
            mov byte ptr [ebp + 0x28], 0
    L00405cbf:
            lea edx, [esp + 0xe4]
            mov ecx, ebx
            call GetALineAndDontArgue
            mov esi, offset gMatchString_0058f424
            lea eax, [esp + 0xe4]
    L00405cd9:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L00405cfd
            test cl, cl
            je L00405cf9
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L00405cfd
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405cd9
    L00405cf9:
            xor eax, eax
            jmp L00405d02
    L00405cfd:
            sbb eax, eax
            sbb eax, -1
    L00405d02:
            xor edi, edi
            xor ecx, ecx
            cmp eax, edi
            sete cl
            mov esi, ecx
            cmp esi, edi
            jne L00405ed0
            lea edx, [esp + 0xe4]
            push 0x58f41c
            push edx
            call strtok
            xor ecx, ecx
            add esp, 8
            mov cl, byte ptr [ebp + 0x28]
            lea edx, [ecx + ecx*2]
            lea ecx, [ecx + edx*4]
            lea edx, [esp + ecx*8 + 0x91c]
            push edx
            push 0x58f418
            push eax
            call sscanf
            add esp, 0xc
            mov ecx, ebx
            call GetAnInt
            mov ecx, eax
            mov eax, 0x3e8
            cdq
            idiv ecx
            xor ecx, ecx
            mov cl, byte ptr [ebp + 0x28]
            lea edx, [ecx + ecx*2]
            lea ecx, [ecx + edx*4]
            mov dword ptr [esp + ecx*8 + 0x920], eax
            xor eax, eax
            mov al, byte ptr [ebp + 0x28]
            mov ecx, ebx
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            lea edx, [esp + eax*8 + 0x950]
            call GetAString
            xor eax, eax
            mov al, byte ptr [ebp + 0x28]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            mov ecx, ebx
            lea edx, [esp + edx*8 + 0x978]
            call GetAVector3
            xor eax, eax
            mov al, byte ptr [ebp + 0x28]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea ecx, [esp + edx*8 + 0x978]
            call DRVector3NonZero
            test eax, eax
            je L00405e96
            xor eax, eax
            mov al, byte ptr [ebp + 0x28]
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            shl eax, 3
            fld dword ptr [esp + eax + 0x97c]
            fld dword ptr [esp + eax + 0x980]
            fld dword ptr [esp + eax + 0x978]
            fst dword ptr [esp + 0x1c]
            lea ecx, [esp + eax + 0x978]
            fxch st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L00405e68
            fdivr qword ptr [gMatchDouble_00589370]
            xor eax, eax
            xor edx, edx
            _emit 0xd9
        _emit 0x01
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x19
            mov al, byte ptr [ebp + 0x28]
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            fld dword ptr [esp + eax*8 + 0x97c]
            lea eax, [esp + eax*8 + 0x97c]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x18
            mov dl, byte ptr [ebp + 0x28]
            mov eax, edx
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            fld dword ptr [esp + edx*8 + 0x980]
            lea eax, [esp + edx*8 + 0x980]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x18
            fstp st(0)
            jmp L00405e94
    L00405e68:
            xor eax, eax
            mov dword ptr [ecx], 0x3f800000
            mov al, byte ptr [ebp + 0x28]
            fstp st(0)
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            xor eax, eax
            mov dword ptr [esp + edx*8 + 0x97c], edi
            mov al, byte ptr [ebp + 0x28]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            mov dword ptr [esp + edx*8 + 0x980], edi
    L00405e94:
            xor edi, edi
    L00405e96:
            xor eax, eax
            mov al, byte ptr [ebp + 0x28]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            mov ecx, ebx
            lea edx, [esp + edx*8 + 0x928]
            call GetAString
            mov ecx, ebx
            call GetAnInt
            xor ecx, ecx
            mov cl, byte ptr [ebp + 0x28]
            lea edx, [ecx + ecx*2]
            lea ecx, [ecx + edx*4]
            mov dword ptr [esp + ecx*8 + 0x924], eax
            mov al, byte ptr [ebp + 0x28]
            inc al
            mov byte ptr [ebp + 0x28], al
    L00405ed0:
            mov ecx, ebx
            call PFfeof
            test eax, eax
            jne L00405ee3
            cmp esi, edi
            je L00405cbf
    L00405ee3:
            cmp esi, edi
            jne L00405ef9
            push offset gMatchString_0058f424
            push 0x8f
            call FatalError
            add esp, 8
    L00405ef9:
            mov edx, dword ptr [gPed_67697c]
            mov eax, dword ptr [edx + 0x14]
            cmp eax, edi
            je L00405f0c
            mov edx, ebx
            mov ecx, ebp
            call eax
    L00405f0c:
            mov ecx, ebx
            call PFfclose
            xor eax, eax
            mov al, byte ptr [ebp + 0x28]
            push 0x95
            shl eax, 3
            push eax
            call BrMemAllocate
            mov dword ptr [ebp + 0x40], eax
            mov al, byte ptr [ebp + 0x28]
            add esp, 8
            mov dword ptr [esp + 0x14], edi
            test al, al
            jbe L004066f2
            lea eax, [esp + 0x924]
            mov dword ptr [esp + 0x40], eax
            jmp L00405f4c
    L00405f48:
            mov eax, dword ptr [esp + 0x40]
    L00405f4c:
            mov ecx, dword ptr [ebp + 0x40]
            mov esi, dword ptr [esp + 0x14]
            mov edx, dword ptr [eax - 8]
            mov edi, offset gPed_moves
            mov dword ptr [ecx + esi*8], edx
            mov ecx, dword ptr [eax]
            lea edx, [eax + 0x2c]
            add eax, 4
            mov dword ptr [esp + 0x48], edx
            mov dword ptr [esp + 0x44], ecx
            mov dword ptr [esp + 0x30], eax
            xor edx, edx
    L00405f74:
            mov esi, dword ptr [edi]
            test esi, esi
            je L00405fab
            mov eax, dword ptr [esp + 0x30]
    L00405f7e:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L00405fa2
            test cl, cl
            je L00405f9e
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00405fa2
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00405f7e
    L00405f9e:
            xor eax, eax
            jmp L00405fa7
    L00405fa2:
            sbb eax, eax
            sbb eax, -1
    L00405fa7:
            test eax, eax
            je L00405fb9
    L00405fab:
            add edi, 4
            inc edx
            cmp edi, offset gPedestrian_character_cloned_materials
            jl L00405f74
            jmp L00405fc5
    L00405fb9:
            mov eax, dword ptr [edx*4 + gPed_moves]
            jmp L004066bd
    L00405fc5:
            mov esi, dword ptr [esp + 0x30]
            mov ecx, esi
            call BonerOpenMoves
            mov ebx, eax
            test ebx, ebx
            mov dword ptr [esp + 0x28], ebx
            jne L00405fe8
            push esi
            push 0x86
            call FatalError
            add esp, 8
    L00405fe8:
            push 0x82
            push 0x50
            call BrMemAllocate
            mov esi, eax
            add esp, 8
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            jne L0040600f
            push eax
            push 0x87
            call FatalError
            add esp, 8
    L0040600f:
            mov ecx, ebx
            call ReadS32
            mov edi, eax
            mov ecx, ebx
            mov dword ptr [esp + 0x4c], edi
            call ReadS32
            test edi, edi
            mov word ptr [esi + 0x28], ax
            jle L00406062
            lea esi, [esp + 0x214]
    L00406032:
            push ebx
            push 0x21
            mov edx, 1
            mov ecx, esi
            call PFfread
            mov ecx, ebx
            call ReadS32
            lea edx, [eax*4]
            mov ecx, ebx
            push 1
            call PFfseek
            add esi, 0x24
            dec edi
            jne L00406032
            mov esi, dword ptr [esp + 0x10]
    L00406062:
            movsx eax, word ptr [esi + 0x28]
            push 0x9c
            mov dword ptr [esp + 0x38], 0
            lea ecx, [eax + eax*2]
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
            lea edx, [eax + ecx*4]
            shl edx, 2
            push edx
            call BrMemAllocate
            add esp, 8
            cmp word ptr [esi + 0x28], 0
            mov ebx, eax
            mov dword ptr [esi + 0x4c], eax
            mov dword ptr [esp + 0x54], 0
            mov dword ptr [esp + 0x24], ebx
            jle L004063cb
            mov esi, dword ptr [esp + 0x4c]
    L004060b5:
            xor eax, eax
            push 0x85
            mov al, byte ptr [ebp + 0x29]
            lea eax, [eax + eax*2]
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [ebx + 0x30], eax
            test esi, esi
            jle L004063a7
            lea ecx, [esp + 0x214]
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x50], ecx
    L004060e5:
            lea esi, [esp + 0x80]
            mov ebp, 4
    L004060f1:
            mov edi, 3
    L004060f6:
            mov ecx, dword ptr [esp + 0x28]
            call ReadF32
            _emit 0xd9
        _emit 0x1e
            add esi, 4
            dec edi
            jne L004060f6
            dec ebp
            jne L004060f1
            mov eax, dword ptr [esp + 0x18]
            xor edx, edx
            xor ebp, ebp
            mov dl, byte ptr [eax + 0x29]
            test edx, edx
            jle L00406389
            mov edi, dword ptr [eax + 0x3c]
    L00406120:
            mov eax, dword ptr [esp + 0x50]
            mov esi, edi
    L00406126:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L0040614a
            test cl, cl
            je L00406146
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L0040614a
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00406126
    L00406146:
            xor eax, eax
            jmp L0040614f
    L0040614a:
            sbb eax, eax
            sbb eax, -1
    L0040614f:
            test eax, eax
            je L00406164
            inc ebp
            add edi, 0x34
            cmp ebp, edx
            jl L00406120
            mov ebx, dword ptr [esp + 0x24]
            jmp L00406389
    L00406164:
            fld dword ptr [esp + 0x90]
            mov edx, dword ptr [esp + 0x9c]
            mov eax, dword ptr [esp + 0x84]
            fld st(0)
            mov dword ptr [esp + 0x90], edx
            mov dword ptr [esp + 0x20], eax
            fld dword ptr [esp + 0x90]
            fxch st(1)
            fchs
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x94]
            fxch st(2)
            fst dword ptr [esp + 0x9c]
            fld dword ptr [esp + 0xa8]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x8c]
            mov edx, dword ptr [esp + 0x98]
            mov dword ptr [esp + 0x74], ecx
            mov eax, dword ptr [esp + 0xa0]
            fld dword ptr [esp + 0x74]
            fxch st(4)
            fst dword ptr [esp + 0x7c]
            fxch st(4)
            fchs
            fstp dword ptr [esp + 0x98]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589364]
            fxch st(3)
            fchs
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589364]
            fxch st(1)
            fst dword ptr [esp + 0xa0]
            mov ecx, dword ptr [esp + 0x88]
            mov dword ptr [esp + 0x94], eax
            fxch st(4)
            fmul dword ptr [gMatchFloat_00589364]
            fxch st(3)
            fstp dword ptr [esp + 0x88]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589364]
            fld dword ptr [esp + 0xac]
            fxch st(2)
            fstp dword ptr [esp + 0x94]
            fxch st(3)
            fstp dword ptr [esp + 0x9c]
            fxch st(1)
            fstp dword ptr [esp + 0xa0]
            mov dword ptr [esp + 0x8c], edx
            mov edx, eax
            fstp dword ptr [esp + 0xa8]
            mov dword ptr [esp + 0x84], ecx
            lea eax, [esp + 0x80]
            fstp dword ptr [esp + 0xac]
            lea ecx, [esp + 0xb4]
            push eax
            push ecx
            mov dword ptr [esp + 0x98], edx
            fstp st(0)
            call BrMatrix34LPNormalise
            mov edx, dword ptr [esp + 0x20]
            lea ecx, [ebp + ebp*2]
            add esp, 8
            mov eax, dword ptr [edx + 0x3c]
            lea edx, [ebp + ecx*4]
            cmp byte ptr [eax + edx*4 + 0x28], 0xff
            jne L00406341
            mov ebx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x54]
            mov ecx, 9
            lea esi, [esp + 0xb4]
            mov edi, ebx
            test eax, eax
            rep movsd
            je L0040631e
            fld dword ptr [esp + 0xd8]
            fsub dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [ebx + 0x24]
            fld dword ptr [esp + 0xdc]
            fsub dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [ebx + 0x28]
            fld dword ptr [esp + 0xe0]
            fsub dword ptr [esp + 0x64]
            fstp dword ptr [ebx + 0x2c]
            fxch st(1)
            fadd dword ptr [ebx + 0x24]
            fxch st(2)
            fadd dword ptr [ebx + 0x28]
            fxch st(1)
            fadd dword ptr [ebx + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
    L0040631e:
            mov eax, dword ptr [esp + 0xd8]
            mov ecx, dword ptr [esp + 0xdc]
            mov edx, dword ptr [esp + 0xe0]
            mov dword ptr [esp + 0x5c], eax
            mov dword ptr [esp + 0x60], ecx
            mov dword ptr [esp + 0x64], edx
            jmp L00406345
    L00406341:
            mov ebx, dword ptr [esp + 0x24]
    L00406345:
            lea eax, [esp + 0xb4]
            lea ecx, [esp + 0x68]
            push eax
            push ecx
            mov byte ptr [esp + 0x76], 0
            call BrMatrix34ToEuler
            mov ecx, dword ptr [ebx + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x71]
            lea eax, [ebp + ebp*2]
            add esp, 8
            mov byte ptr [ecx + eax], dl
            mov ecx, dword ptr [ebx + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x6b]
            mov byte ptr [ecx + eax + 1], dl
            mov ecx, dword ptr [ebx + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x6d]
            mov byte ptr [ecx + eax + 2], dl
    L00406389:
            mov ecx, dword ptr [esp + 0x50]
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 0x24
            dec eax
            mov dword ptr [esp + 0x50], ecx
            mov dword ptr [esp + 0x1c], eax
            jne L004060e5
            mov esi, dword ptr [esp + 0x4c]
    L004063a7:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x54]
            mov ebp, dword ptr [esp + 0x18]
            inc eax
            movsx ecx, word ptr [edx + 0x28]
            add ebx, 0x34
            cmp eax, ecx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x24], ebx
            jl L004060b5
    L004063cb:
            mov edx, dword ptr [esp + 0x48]
            push 0x58
            push edx
            call strchr
            add esp, 8
            test eax, eax
            je L00406408
            mov eax, dword ptr [esp + 0x10]
            mov esi, 1
            fld dword ptr [esp + 0x34]
            mov ecx, dword ptr [eax + 0x4c]
            mov dword ptr [esp + 0x34], 0
            fchs
            fstp dword ptr [ecx + 0x24]
            mov cl, byte ptr [eax + 0x2b]
            or cl, 1
            xor ebx, ebx
            mov byte ptr [eax + 0x2b], cl
            jmp L00406440
    L00406408:
            mov edx, dword ptr [esp + 0x10]
            mov esi, 1
            cmp word ptr [edx + 0x28], si
            jle L00406434
            mov edi, edx
            xor ebx, ebx
            mov eax, dword ptr [edi + 0x4c]
            mov ecx, dword ptr [eax + 0x58]
            mov dword ptr [eax + 0x24], ecx
            mov edx, dword ptr [edi + 0x4c]
            fld dword ptr [edx + 0x24]
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            jmp L00406444
    L00406434:
            mov eax, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov ecx, dword ptr [eax + 0x4c]
            mov dword ptr [ecx + 0x24], ebx
    L00406440:
            mov edi, dword ptr [esp + 0x10]
    L00406444:
            mov edx, dword ptr [esp + 0x48]
            push 0x59
            push edx
            call strchr
            add esp, 8
            test eax, eax
            je L00406471
            fld dword ptr [esp + 0x38]
            mov eax, dword ptr [edi + 0x4c]
            mov dword ptr [esp + 0x38], 0
            fchs
            fstp dword ptr [eax + 0x28]
            or byte ptr [edi + 0x2b], 2
            jmp L00406493
    L00406471:
            cmp word ptr [edi + 0x28], si
            mov eax, dword ptr [edi + 0x4c]
            jle L00406490
            mov ecx, dword ptr [eax + 0x5c]
            mov dword ptr [eax + 0x28], ecx
            mov edx, dword ptr [edi + 0x4c]
            fld dword ptr [edx + 0x28]
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            jmp L00406493
    L00406490:
            mov dword ptr [eax + 0x28], ebx
    L00406493:
            mov ecx, dword ptr [esp + 0x48]
            push 0x5a
            push ecx
            call strchr
            add esp, 8
            test eax, eax
            je L004064c0
            fld dword ptr [esp + 0x3c]
            mov edx, dword ptr [edi + 0x4c]
            mov dword ptr [esp + 0x3c], 0
            fchs
            fstp dword ptr [edx + 0x2c]
            or byte ptr [edi + 0x2b], 4
            jmp L004064e2
    L004064c0:
            cmp word ptr [edi + 0x28], si
            mov eax, dword ptr [edi + 0x4c]
            jle L004064df
            mov ecx, dword ptr [eax + 0x60]
            mov dword ptr [eax + 0x2c], ecx
            mov edx, dword ptr [edi + 0x4c]
            fld dword ptr [edx + 0x2c]
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            jmp L004064e2
    L004064df:
            mov dword ptr [eax + 0x2c], ebx
    L004064e2:
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x1c]
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            jne L004065df
            test byte ptr [edi + 0x2b], 1
            jne L004065df
            fld dword ptr [esp + 0x1c]
            fsqrt
            fcom dword ptr [gMatchFloat_00589368]
            fnstsw ax
            test ah, 0x41
            jne L00406563
            fdivr qword ptr [gMatchDouble_00589370]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [edi + 0x34]
            fxch st(1)
            fstp dword ptr [edi + 0x38]
            fstp dword ptr [edi + 0x3c]
            jmp L00406572
    L00406563:
            fstp st(0)
            mov dword ptr [edi + 0x34], 0x3f800000
            mov dword ptr [edi + 0x38], ebx
            mov dword ptr [edi + 0x3c], ebx
    L00406572:
            mov ecx, dword ptr [esp + 0x40]
            mov byte ptr [edi + 0x2a], 0
            fld dword ptr [ecx + 0x58]
            fld dword ptr [ecx + 0x5c]
            fld dword ptr [ecx + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L004065cb
            mov ecx, dword ptr [edi + 0x34]
            mov edx, dword ptr [edi + 0x38]
            mov eax, dword ptr [edi + 0x3c]
            mov dword ptr [edi + 0x40], ecx
            mov dword ptr [edi + 0x44], edx
            mov dword ptr [edi + 0x48], eax
            jmp L0040664b
    L004065cb:
            mov edx, dword ptr [ecx + 0x54]
            mov dword ptr [edi + 0x40], edx
            mov eax, dword ptr [ecx + 0x58]
            mov dword ptr [edi + 0x44], eax
            mov ecx, dword ptr [ecx + 0x5c]
            mov dword ptr [edi + 0x48], ecx
            jmp L0040664b
    L004065df:
            mov ecx, dword ptr [esp + 0x40]
            mov byte ptr [edi + 0x2a], 1
            fld dword ptr [ecx + 0x58]
            fld dword ptr [ecx + 0x5c]
            fld dword ptr [ecx + 0x54]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L00406630
            mov dword ptr [edi + 0x40], ebx
            mov dword ptr [edi + 0x44], ebx
            mov dword ptr [edi + 0x48], 0x3f800000
            jmp L00406642
    L00406630:
            mov edx, dword ptr [ecx + 0x54]
            mov dword ptr [edi + 0x40], edx
            mov eax, dword ptr [ecx + 0x58]
            mov dword ptr [edi + 0x44], eax
            mov ecx, dword ptr [ecx + 0x5c]
            mov dword ptr [edi + 0x48], ecx
    L00406642:
            mov dword ptr [edi + 0x34], ebx
            mov dword ptr [edi + 0x38], ebx
            mov dword ptr [edi + 0x3c], ebx
    L0040664b:
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x28]
            mov dword ptr [eax + 0x30], edx
            call PFfclose
            mov edi, dword ptr [esp + 0x30]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, offset gPed_moves
            mov edx, ecx
            mov esi, edi
            mov edi, dword ptr [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            xor ecx, ecx
    L00406689:
            cmp dword ptr [eax], ebx
            je L0040669a
            add eax, 4
            inc ecx
            cmp eax, offset gPedestrian_character_cloned_materials
            jl L00406689
            jmp L004066ab
    L0040669a:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [ecx*4 + gPed_moves], eax
            mov dword ptr [esp + 0x58], eax
            jmp L004066b9
    L004066ab:
            push ebx
            push 0x8d
            call FatalError
            add esp, 8
    L004066b9:
            mov eax, dword ptr [esp + 0x58]
    L004066bd:
            mov edx, dword ptr [ebp + 0x40]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [edx + ecx*8 + 4], eax
            mov eax, dword ptr [ebp + 0x40]
            mov edx, dword ptr [eax + ecx*8 + 4]
            mov eax, dword ptr [esp + 0x40]
            inc ecx
            mov esi, dword ptr [eax - 4]
            add eax, 0x68
            mov dword ptr [esp + 0x40], eax
            xor eax, eax
            mov dword ptr [edx + 0x2c], esi
            mov al, byte ptr [ebp + 0x28]
            cmp ecx, eax
            mov dword ptr [esp + 0x14], ecx
            jl L00405f48
    L004066f2:
            xor ecx, ecx
            push 0x96
            mov cl, byte ptr [ebp + 0x2d]
            shl ecx, 2
            push ecx
            call BrMemAllocate
            mov dword ptr [ebp + 0x48], eax
            mov al, byte ptr [ebp + 0x2d]
            add esp, 8
            xor esi, esi
            test al, al
            jbe L0040673d
    L00406714:
            xor eax, eax
            push 0x97
            mov al, byte ptr [ebp + 0x29]
            lea edx, [eax + eax*2]
            shl edx, 4
            push edx
            call BrMemAllocate
            mov ecx, dword ptr [ebp + 0x48]
            xor edx, edx
            add esp, 8
            mov dword ptr [ecx + esi*4], eax
            mov dl, byte ptr [ebp + 0x2d]
            inc esi
            cmp esi, edx
            jl L00406714
    L0040673d:
            mov edi, dword ptr [esp + 0xb0]
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, offset gPed_forms
            and ecx, 3
            rep movsb
            xor ecx, ecx
    L00406768:
            cmp dword ptr [eax], 0
            je L0040677a
            add eax, 4
            inc ecx
            cmp eax, offset gPed_overall_movement_disabled
            jl L00406768
            jmp L0040678e
    L0040677a:
            mov dword ptr [ecx*4 + gPed_forms], ebp
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x31ac
            ret
    L0040678e:
            push 0
            push 0x8b
            call FatalError
            add esp, 8
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x31ac
            ret
    L004067a8:
            mov eax, dword ptr [ebp*4 + gPed_remaps]
            jmp L0040505b
            _emit 0x40
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x87
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x4f
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x87
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x78
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x8e
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x8e
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x8e
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x87
            _emit 0x5a
            _emit 0x40
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
