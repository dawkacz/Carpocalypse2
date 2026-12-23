/* Original assembly of FlyCar. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041f4f0
void C2_NAKED C2_HOOK_FAKE_THISCALL FlyCar(tCar_spec* c, undefined4 pArg2, br_scalar dt) {
    __asm {
            sub esp, 0x40
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            xor ecx, ecx
            mov eax, dword ptr [edi + 8]
            mov esi, dword ptr [eax]
            add esi, 0x2c
            call PDKeyDown
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            jne L0041f525
            mov ecx, 1
            call PDKeyDown
            test eax, eax
            je L0041f525
            mov ebp, 1
            jmp L0041f527
    L0041f525:
            xor ebp, ebp
    L0041f527:
            mov edx, dword ptr [gProgram_state+0x137c]
            mov ecx, dword ptr [gFlyCarMode]
            test edx, 0x40000
            mov ebx, ecx
            jne L0041f66c
            mov eax, dword ptr [gProgram_state+0x1388]
            test eax, eax
            jg L0041f66c
            test edx, 0x80000
            jne L0041f660
            mov eax, dword ptr [gProgram_state+0x138c]
            test eax, eax
            jg L0041f660
            test edx, 0x200000
            je L0041f593
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041f593
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            mov ecx, 1
            jmp L0041f683
    L0041f593:
            test edx, 0x400000
            je L0041f5bf
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041f5bf
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarReversePitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            mov ecx, 1
            jmp L0041f683
    L0041f5bf:
            test edx, 0x10000
            je L0041f5e4
            test ebp, ebp
            je L0041f5e4
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarReversePitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            xor ecx, ecx
            jmp L0041f683
    L0041f5e4:
            test edx, 0x20000
            je L0041f606
            test ebp, ebp
            je L0041f606
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            xor ecx, ecx
            jmp L0041f683
    L0041f606:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fcomp dword ptr [gFlyCarAngularVelocity]
            fnstsw ax
            test ah, 0x41
            jne L0041f640
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarReversePitchRate]
            fcomp dword ptr [gFlyCarAngularVelocity]
            fnstsw ax
            test ah, 1
            je L0041f640
            mov dword ptr [gFlyCarAngularVelocity], 0
            jmp L0041f697
    L0041f640:
            fld dword ptr [gFlyCarAngularVelocity]
            fabs
            fdivr dword ptr [gFlyCarAngularVelocity]
            fmul dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarPitchRate]
            fsubr dword ptr [gFlyCarAngularVelocity]
            jmp L0041f691
    L0041f660:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarAccelerationRate2]
            jmp L0041f676
    L0041f66c:
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFlyCarAccelerationRate]
    L0041f676:
            fld dword ptr [gFlyCarAngularVelocity]
            fxch st(1)
            mov ecx, 2
    L0041f683:
            fmul qword ptr [gDouble_00589688]
            mov dword ptr [gFlyCarMode], ecx
            fsubp st(1), st(0)
    L0041f691:
            fstp dword ptr [gFlyCarAngularVelocity]
    L0041f697:
            cmp ecx, ebx
            je L0041f6a5
            mov dword ptr [gFlyCarAngularVelocity], 0
    L0041f6a5:
            test edx, 0x100000
            je L0041f6b7
            mov dword ptr [gFlyCarAngularVelocity], 0
    L0041f6b7:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041f6ce
            mov ecx, dword ptr [edi + 8]
            xor ebx, ebx
            mov eax, 2
            mov dword ptr [ecx + 0x78], ebx
            jmp L0041f6df
    L0041f6ce:
            mov edx, dword ptr [edi + 8]
            mov eax, 1
            xor ebx, ebx
            mov dword ptr [edx + 0x7c], 0
    L0041f6df:
            mov ecx, dword ptr [gProgram_state+0x137c]
            test ecx, 0x10000
            jne L0041f6f5
            cmp dword ptr [gProgram_state+0x1380], ebx
            jle L0041f70c
    L0041f6f5:
            cmp ebp, ebx
            jne L0041f70c
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [ecx + eax*4 + 0x74]
            lea eax, [ecx + eax*4 + 0x74]
            _emit 0xd9
        _emit 0x18
            jmp L0041f73a
    L0041f70c:
            test ecx, 0x20000
            jne L0041f71c
            cmp dword ptr [gProgram_state+0x1384], ebx
            jle L0041f733
    L0041f71c:
            cmp ebp, ebx
            jne L0041f733
            mov edx, dword ptr [edi + 8]
            fld dword ptr [edx + eax*4 + 0x74]
            fsub dword ptr [esp + 0x54]
            lea eax, [edx + eax*4 + 0x74]
            _emit 0xd9
        _emit 0x18
            jmp L0041f73a
    L0041f733:
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [ecx + eax*4 + 0x74], ebx
    L0041f73a:
            mov eax, dword ptr [gProgram_state+0x137c]
            mov ebp, dword ptr [esp + 0x14]
            test eax, 0x200000
            je L0041f75d
            cmp ebp, ebx
            jne L0041f75d
            mov eax, dword ptr [edi + 8]
            fld dword ptr [esp + 0x54]
            fadd dword ptr [eax + 0x74]
            fstp dword ptr [eax + 0x74]
            jmp L0041f77d
    L0041f75d:
            test eax, 0x400000
            je L0041f777
            cmp ebp, ebx
            jne L0041f777
            mov eax, dword ptr [edi + 8]
            fld dword ptr [eax + 0x74]
            fsub dword ptr [esp + 0x54]
            fstp dword ptr [eax + 0x74]
            jmp L0041f77d
    L0041f777:
            mov edx, dword ptr [edi + 8]
            mov dword ptr [edx + 0x74], ebx
    L0041f77d:
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x74]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041f7ac
            fld dword ptr [ecx + 0x74]
            fmul dword ptr [esp + 0x54]
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateX
            add esp, 8
    L0041f7ac:
            mov eax, dword ptr [edi + 8]
            fld dword ptr [eax + 0x78]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041f845
            fld dword ptr [esi + 0x28]
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            mov ecx, dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x2c]
            fxch st(2)
            mov dword ptr [esp + 0x38], ecx
            fsub dword ptr [esp + 0x38]
            fxch st(4)
            fstp dword ptr [esp + 0x3c]
            fsub dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fsub dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esi + 0x24]
            fstp dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x2c]
            mov edx, dword ptr [edi + 8]
            fld dword ptr [edx + 0x78]
            fmul dword ptr [esp + 0x54]
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PostRotateY
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fadd dword ptr [esi + 0x24]
            fxch st(1)
            fadd dword ptr [esi + 0x28]
            fxch st(2)
            fadd dword ptr [esi + 0x2c]
            fxch st(1)
            fstp dword ptr [esi + 0x24]
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            add esp, 8
            fstp dword ptr [esi + 0x2c]
    L0041f845:
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [ecx + 0x7c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041f874
            fld dword ptr [ecx + 0x7c]
            fmul dword ptr [esp + 0x54]
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateZ
            add esp, 8
    L0041f874:
            mov eax, dword ptr [gFlyCarMode]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [gFlyCarAngularVelocity]
            lea edx, [eax + eax*2]
            fchs
            fld dword ptr [esi + edx*4]
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [ecx + 0x68]
            mov eax, dword ptr [gFlyCarMode]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [gFlyCarAngularVelocity]
            lea edx, [eax + eax*2]
            fchs
            fld dword ptr [esi + edx*4 + 4]
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [ecx + 0x6c]
            mov eax, dword ptr [gFlyCarMode]
            mov ecx, dword ptr [edi + 8]
            fld dword ptr [gFlyCarAngularVelocity]
            lea edx, [eax + eax*2]
            fchs
            fld dword ptr [esi + edx*4 + 8]
            fxch st(1)
            fmulp st(1), st(0)
            fstp dword ptr [ecx + 0x70]
            mov eax, dword ptr [edi + 8]
            fld dword ptr [eax + 0x70]
            fld dword ptr [eax + 0x6c]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fld dword ptr [eax + 0x68]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fxch st(2)
            fadd dword ptr [esi + 0x28]
            fxch st(2)
            fadd dword ptr [esi + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fld st(2)
            fxch st(2)
            fadd dword ptr [esi + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fxch st(2)
            fstp dword ptr [esi + 0x28]
            fstp dword ptr [esi + 0x24]
            fstp dword ptr [esi + 0x2c]
            mov eax, dword ptr [gProgram_state+0x137c]
            and eax, 0x800000
            je L0041fb55
            cmp ebp, ebx
            jne L0041fb55
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x18]
            fpatan
            mov eax, dword ptr [esi + 0x24]
            mov ecx, dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x34], ecx
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            mov edx, 0x3ffc
            sub edx, eax
            push edx
            push esi
            call BrMatrix34RotateY
            mov eax, dword ptr [esp + 0x34]
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x3c]
            add esp, 8
            mov dword ptr [esi + 0x24], eax
            lea eax, [esp + 0x2c]
            push ebx
            push 0xc1200000
            push ebx
            push eax
            mov dword ptr [esi + 0x28], ecx
            mov dword ptr [esi + 0x2c], edx
            call BrVector3SetFloat
            mov ecx, dword ptr [esi + 0x24]
            mov edx, dword ptr [esi + 0x28]
            mov eax, dword ptr [esi + 0x2c]
            add esp, 0x10
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x24], edx
            lea ecx, [esp + 0x1c]
            mov dword ptr [esp + 0x28], eax
            push ebx
            lea edx, [esp + 0x1c]
            push ecx
            mov ecx, dword ptr [gTrack_actor]
            lea eax, [esp + 0x40]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x34]
            call ActorFindFace
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gFlyCarAccelerationRate]
            lea edx, [esp + 0x1c]
            push ebx
            lea eax, [esp + 0x14]
            push edx
            mov edx, dword ptr [gTrack_actor]
            lea ecx, [esp + 0x4c]
            fstp dword ptr [esp + 0x2c]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x34]
            call ActorFindFace
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 0x41
            je L0041fa9a
            push ebx
            push 0xbf004189
            lea eax, [esp + 0x34]
            push ebx
            push eax
            call BrVector3SetFloat
            fld dword ptr [esp + 0x34]
            fsub dword ptr [gFlyCarAccelerationRate2]
            add esp, 0x10
            fstp dword ptr [esp + 0x24]
    L0041fa2d:
            fld dword ptr [esp + 0x24]
            fsub dword ptr [gFloat_005896f4]
            lea ecx, [esp + 0x1c]
            push 0
            lea edx, [esp + 0x14]
            push ecx
            mov ecx, dword ptr [gTrack_actor]
            lea eax, [esp + 0x4c]
            fstp dword ptr [esp + 0x2c]
            push edx
            push eax
            push ecx
            lea edx, [esp + 0x40]
            lea ecx, [esp + 0x34]
            call ActorFindFace
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 0x41
            jne L0041fa77
            inc ebx
            cmp ebx, 0x14
            jl L0041fa2d
    L0041fa77:
            fld dword ptr [esp + 0x10]
            inc ebx
            mov dword ptr [esp + 0x54], ebx
            fild dword ptr [esp + 0x54]
            fxch st(1)
            fmul dword ptr [gFlyCarCollisionStep]
            fxch st(1)
            fmul dword ptr [gFlyCarCollisionStep2]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x10]
    L0041fa9a:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 1
            je L0041facb
            fld dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x44]
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x38], edx
            fchs
            fstp dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
    L0041facb:
            fld dword ptr [esp + 0x18]
            fabs
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 0x41
            je L0041fb95
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(3)
            fmul dword ptr [gFlyCarAccelerationRate2]
            fxch st(3)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fsubr dword ptr [esi + 0x28]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            _emit 0xe8
        _emit 0xa2
        _emit 0x68
        _emit 0x15
        _emit 0x00
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateX
            fld dword ptr [esi + 4]
            fld dword ptr [esp + 0x40]
            _emit 0xd8
        _emit 0x0e
            fld dword ptr [esi + 8]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            add esp, 8
            jmp L0041fb7b
    L0041fb55:
            cmp eax, ebx
            fstp st(0)
            je L0041fb95
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x5d
        _emit 0x68
        _emit 0x15
        _emit 0x00
            fmul qword ptr [gFlyCarRadiansToAngle]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateX
            fld dword ptr [esi + 4]
            add esp, 8
    L0041fb7b:
            _emit 0xe8
        _emit 0x40
        _emit 0x68
        _emit 0x15
        _emit 0x00
            fmul qword ptr [gFlyCarRadiansToAngleNeg]
            call _ftol
            push eax
            push esi
            call BrMatrix34PreRotateZ
            add esp, 8
    L0041fb95:
            fld dword ptr [esi + 0x18]
            fchs
            fstp dword ptr [edi + 0x70]
            fld dword ptr [esi + 0x1c]
            mov edx, dword ptr [edi + 8]
            push esi
            fchs
            fstp dword ptr [edi + 0x74]
            fld dword ptr [esi + 0x20]
            add edx, 0x14
            lea eax, [edi + 0x4c]
            fchs
            fstp dword ptr [edi + 0x78]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [edi + 8]
            add esp, 0xc
            xor edx, edx
            call UpdateChildTransforms
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x40
            ret 4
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
