/* Original assembly of PositionCarMountedCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040f590
void C2_NAKED C2_HOOK_FASTCALL PositionCarMountedCamera(tCar_spec* pCar, tU32 pTime) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [gCamera]
            push ebx
            mov bl, byte ptr [gCamera_key_flags]
            push esi
            mov esi, ecx
            push edi
            lea edi, [eax + 0x2c]
            mov ecx, dword ptr [esi + 0x10]
            add ecx, 0x2c
            test bl, 2
            je L0040f5d5
            test bl, 1
            jne L0040f5d5
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            jne L0040f5d5
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x17
        _emit 0xb7
        _emit 0x51
        _emit 0xb9
            jmp L0040f5fc
    L0040f5d5:
            test bl, 4
            je L0040f5fc
            test bl, 1
            jne L0040f5fc
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            je L0040f5fc
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x17
        _emit 0xb7
        _emit 0x51
        _emit 0x39
    L0040f5fc:
            mov dword ptr [esp + 0xc], edx
            mov dword ptr [esp + 0x10], 0
            fild qword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x0d
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            _emit 0xd8
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            _emit 0xd9
        _emit 0x15
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L0040f641
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            _emit 0xc7
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x80
        _emit 0x3f
            jmp L0040f668
    L0040f641:
            _emit 0xd9
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L0040f668
            _emit 0xc7
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            _emit 0xc7
        _emit 0x05
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
    L0040f668:
            fld dword ptr [gFLOAT_00589440]
            _emit 0xd8
        _emit 0x25
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fld dword ptr [esi + 0x18d8]
            fld dword ptr [esi + 0x18e4]
            fld dword ptr [esi + 0x18dc]
            fld dword ptr [esi + 0x18e8]
            fld dword ptr [esi + 0x18e0]
            fld dword ptr [esi + 0x18ec]
            fxch st(5)
            fmul st(0), st(6)
            fxch st(4)
            _emit 0xd8
        _emit 0x0d
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            push ecx
            push edi
            faddp st(4), st(0)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x0d
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x0d
        _emit 0x24
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            call BrMatrix34Copy
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            add esp, 8
            push ecx
            push edx
            push eax
            push edi
            call BrMatrix34PreTranslate
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            add esp, 0x10
            fnstsw ax
            test ah, 1
            je L0040f71b
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fsub qword ptr [gSwing_forward_speed_threshold]
            _emit 0xd9
        _emit 0x1d
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L0040f71b:
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L0040f740
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fsub qword ptr [gMatchDouble_00589468]
            _emit 0xd9
        _emit 0x1d
        _emit 0x00
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L0040f740:
            push 0
            push 0
            push 0
            lea edx, [edi + 0x24]
            lea ecx, [esi + 0x4c]
            call CollideCamera2
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
            ret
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
