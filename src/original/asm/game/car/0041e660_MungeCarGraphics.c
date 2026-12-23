/* Original assembly of MungeCarGraphics. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041e660
void C2_NAKED C2_HOOK_FASTCALL MungeCarGraphics(tU32 pFrame_period) {
    __asm {
            mov eax, dword ptr [gNet_mode]
            sub esp, 0x38
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            je L0041e692
            mov eax, dword ptr [gCurrent_net_game]
            cmp dword ptr [eax + 0x74], 7
            jne L0041e692
            mov ecx, dword ptr [gThis_net_player_index]
            mov eax, dword ptr [gIt_or_fox]
            cmp ecx, eax
            jne L0041e692
            mov dword ptr [gProgram_state+0x1958], ebx
    L0041e692:
            cmp dword ptr [gRace_finished], ebx
            jne L0041e939
            call GetTotalTime
            mov ecx, eax
            mov eax, dword ptr [gProgram_state+0x1394]
            cmp eax, ebx
            je L0041e6b4
            _emit 0x89
        _emit 0x0d
        _emit 0x70
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L0041e6b4:
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x1ac]
            fld dword ptr [eax + 0x1a8]
            fmul dword ptr [gMatchFloat_005895fc]
            fxch st(2)
            fabs
            fxch st(1)
            fmul dword ptr [gMatchFloat_005895fc]
            fld st(1)
            fld dword ptr [eax + 0x1b0]
            fmul dword ptr [gMatchFloat_005895fc]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x7c]
            fxch st(6)
            fst dword ptr [esp + 0x20]
            fxch st(4)
            fst dword ptr [esp + 0x40]
            fxch st(4)
            fabs
            fst dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fcomp dword ptr [gMatchFloat_00589898]
            fxch st(2)
            fabs
            fxch st(1)
            fabs
            fxch st(2)
            fabs
            fxch st(4)
            fabs
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(4)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fxch st(3)
            fstp dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0041e92f
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gMatchFloat_00589898]
            fnstsw ax
            test ah, 0x41
            je L0041e92f
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchFloat_00589898]
            fnstsw ax
            test ah, 0x41
            jne L0041e791
            mov ecx, 0xc
            jmp L0041e934
    L0041e791:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFlyCarPitchRate]
            fnstsw ax
            test ah, 0x41
            je L0041e928
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gFlyCarPitchRate]
            fnstsw ax
            test ah, 0x41
            je L0041e928
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFlyCarPitchRate]
            fnstsw ax
            test ah, 0x41
            jne L0041e7d6
            mov ecx, 0xb
            jmp L0041e934
    L0041e7d6:
            mov edx, dword ptr [gProgram_state+0xbc]
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gFloat_00589788]
            fnstsw ax
            test ah, 1
            je L0041e7f6
            mov ecx, 0x2c
            jmp L0041e934
    L0041e7f6:
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0041e82f
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L0041e82f
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gMatchFloat_005898a0]
            fnstsw ax
            test ah, 1
            je L0041e82f
            mov ecx, 6
            jmp L0041e934
    L0041e82f:
            _emit 0x2b
        _emit 0x0d
        _emit 0x70
        _emit 0x93
        _emit 0x67
        _emit 0x00
            cmp ecx, 0x1f4
            jbe L0041e847
            mov ecx, 5
            jmp L0041e934
    L0041e847:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0041e871
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gFloat_00589848]
            fnstsw ax
            test ah, 0x41
            jne L0041e871
            mov ecx, 0x1a
            jmp L0041e934
    L0041e871:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0041e89b
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchFloat_005898a4]
            fnstsw ax
            test ah, 1
            je L0041e89b
            mov ecx, 0x19
            jmp L0041e934
    L0041e89b:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFloat_00589880]
            fnstsw ax
            test ah, 0x41
            je L0041e921
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gFloat_00589880]
            fnstsw ax
            test ah, 0x41
            je L0041e921
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFloat_00589880]
            fnstsw ax
            test ah, 0x41
            jne L0041e8d5
            mov ecx, 0xa
            jmp L0041e934
    L0041e8d5:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFloat_005897ec]
            fnstsw ax
            test ah, 0x41
            jne L0041e8ed
            mov ecx, 3
            jmp L0041e934
    L0041e8ed:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_005898a8]
            fnstsw ax
            test ah, 0x41
            jne L0041e905
            mov ecx, 2
            jmp L0041e934
    L0041e905:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_005898ac]
            fnstsw ax
            test ah, 0x41
            jne L0041e91d
            mov ecx, 1
            jmp L0041e934
    L0041e91d:
            xor ecx, ecx
            jmp L0041e934
    L0041e921:
            mov ecx, 7
            jmp L0041e934
    L0041e928:
            mov ecx, 8
            jmp L0041e934
    L0041e92f:
            mov ecx, 9
    L0041e934:
            call ChangeAmbientPratcam
    L0041e939:
            call PDGetTotalTime
            mov dword ptr [esp + 0x40], eax
    L0041e942:
            test ebx, ebx
            jne L0041e94d
            mov ebp, 1
            jmp L0041e956
    L0041e94d:
            mov ecx, ebx
            call GetCarCount
            mov ebp, eax
    L0041e956:
            xor edi, edi
            test ebp, ebp
            jle L0041e9a3
    L0041e95c:
            test ebx, ebx
            jne L0041e967
            mov esi, offset gProgram_state+0xac
            jmp L0041e972
    L0041e967:
            mov edx, edi
            mov ecx, ebx
            call GetCarSpec
            mov esi, eax
    L0041e972:
            test esi, esi
            je L0041e97c
            cmp dword ptr [esi + 0xc], 8
            je L0041e98e
    L0041e97c:
            mov eax, dword ptr [gYon_squared]
            lea ecx, [esi + 0x4c]
            push eax
            call PointOutOfSight
            test eax, eax
            jne L0041e997
    L0041e98e:
            mov ecx, dword ptr [esi + 0x10]
            mov byte ptr [ecx + 0x20], 0
            jmp L0041e99e
    L0041e997:
            mov edx, dword ptr [esi + 0x10]
            mov byte ptr [edx + 0x20], 1
    L0041e99e:
            inc edi
            cmp edi, ebp
            jl L0041e95c
    L0041e9a3:
            inc ebx
            cmp ebx, 1
            jle L0041e942
            mov eax, dword ptr [gCar_to_view]
            test eax, eax
            je L0041e9b8
            cmp dword ptr [eax + 0xc], 6
            je L0041e9bf
    L0041e9b8:
            mov eax, dword ptr [eax + 0x10]
            mov byte ptr [eax + 0x20], 0
    L0041e9bf:
            mov eax, dword ptr [gNum_active_cars]
            mov dword ptr [esp + 0x38], 0
            test eax, eax
            jle L0041f0fe
            xor ebp, ebp
    L0041e9d6:
            mov ecx, dword ptr [esp + 0x38]
            mov esi, dword ptr [ecx*4 + gActive_car_list]
            mov edx, dword ptr [esi + 0x10]
            cmp byte ptr [edx + 0x20], 1
            je L0041f0e7
            cmp esi, ebp
            je L0041f0e7
            cmp dword ptr [esi + 0xc], 5
            jle L0041f0e7
            mov dword ptr [esi + 0x1594], ebp
            call GetOilSpillCount
            mov ebx, eax
            xor edi, edi
            cmp ebx, ebp
            jle L0041ead1
    L0041ea17:
            lea eax, [esp + 0x14]
            lea edx, [esp + 0x44]
            push eax
            mov ecx, edi
            call GetOilSpillDetails
            mov edx, dword ptr [esp + 0x44]
            cmp edx, ebp
            je L0041eac8
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [edx + 0x50]
            mov eax, dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x18]
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gFloat_00589880]
            fst dword ptr [esp + 0x10]
            fadd dword ptr [ecx + 0x50]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0041eac8
            fld dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [edx + 0x50]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 1
            je L0041eac8
            fld dword ptr [esp + 0x10]
            fld dword ptr [edx + 0x58]
            fsub dword ptr [esp + 0x14]
            fxch st(1)
            fadd dword ptr [ecx + 0x58]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0041eac8
            fld dword ptr [ecx + 0x58]
            fld dword ptr [esp + 0x14]
            fadd dword ptr [edx + 0x58]
            fxch st(1)
            fsub dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 1
            je L0041eac8
            mov eax, dword ptr [esi + 0x1594]
            mov edx, 1
            mov ecx, edi
            shl edx, cl
            or eax, edx
            mov dword ptr [esi + 0x1594], eax
    L0041eac8:
            inc edi
            cmp edi, ebx
            jl L0041ea17
    L0041ead1:
            cmp dword ptr [esi + 0xc], 7
            jge L0041ebce
            cmp dword ptr [gPed_676914], ebp
            je L0041eaf0
            call ARReplayIsReallyPaused
            test eax, eax
            jne L0041ebce
    L0041eaf0:
            cmp dword ptr [gCountdown], ebp
            je L0041eb8d
            call GetTotalTime
            fild dword ptr [gCountdown]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], ebp
            fild qword ptr [esp + 0x30]
            fxch st(1)
            fmul dword ptr [gFloat_005897f8]
            push 0x3fcccccd
            push 0x3ecccccd
            fdivp st(1), st(0)
            fstp dword ptr [esp + 0x44]
            call FRandomBetween
            fmul dword ptr [esp + 0x3c]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call frac
            fmul qword ptr [gMatchDouble_005898b0]
            call _ftol
            mov ecx, eax
            call FastScalarSin
            fild dword ptr [gCountdown]
            fild dword ptr [esi + 0x2ec]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            fsubr qword ptr [gMatchDouble_005898b8]
            fld dword ptr [esp + 0x3c]
            fabs
            fxch st(1)
            fmul qword ptr [gDouble_00589618]
            fxch st(2)
            fmulp st(1), st(0)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x3c]
            fmulp st(1), st(0)
            fstp dword ptr [esi + 0x1340]
            jmp L0041ebce
    L0041eb8d:
            fld dword ptr [esi + 0x4a4]
            fmul qword ptr [gMatchDouble_005898c0]
            fld st(0)
            call _ftol
            mov ecx, dword ptr [esi + 0x2ec]
            mov dword ptr [esp + 0x3c], eax
            fild dword ptr [esp + 0x3c]
            sub ecx, 0x320
            mov dword ptr [esp + 0x3c], ecx
            fsubr st(0), st(1)
            fild dword ptr [esp + 0x3c]
            fmulp st(1), st(0)
            fsub qword ptr [gMatchDouble_005898c8]
            fstp dword ptr [esi + 0x1340]
            fstp st(0)
    L0041ebce:
            mov eax, dword ptr [esi + 0x404]
            xor edi, edi
            cmp eax, ebp
            jle L0041ebfc
            lea ebx, [esi + 0x408]
    L0041ebe0:
            mov edx, dword ptr [esi + 0x4a0]
            mov ecx, dword ptr [ebx]
            push edx
            call ControlBoundFunkGroove
            mov eax, dword ptr [esi + 0x404]
            inc edi
            add ebx, 4
            cmp edi, eax
            jl L0041ebe0
    L0041ebfc:
            xor ebx, ebx
            lea edi, [esi + 0x420]
    L0041ec04:
            mov eax, dword ptr [esi + 0x4ac]
            mov ecx, dword ptr [edi + 0x10]
            push eax
            call ControlBoundFunkGroove
            test bl, 1
            je L0041ec26
            fld dword ptr [esi + 0x4a8]
            push ecx
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L0041ec2d
    L0041ec26:
            mov ecx, dword ptr [esi + 0x4a8]
            push ecx
    L0041ec2d:
            mov ecx, dword ptr [edi]
            call ControlBoundFunkGroove
            inc ebx
            add edi, 4
            cmp ebx, 4
            jl L0041ec04
            xor ebx, ebx
            lea edi, [esi + 0x440]
    L0041ec45:
            mov edx, dword ptr [esi + 0x4b4]
            mov ecx, dword ptr [edi + 8]
            push edx
            call ControlBoundFunkGroove
            test bl, 1
            je L0041ec67
            fld dword ptr [esi + 0x4b0]
            push ecx
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L0041ec6e
    L0041ec67:
            mov eax, dword ptr [esi + 0x4b0]
            push eax
    L0041ec6e:
            mov ecx, dword ptr [edi]
            call ControlBoundFunkGroove
            inc ebx
            add edi, 4
            cmp ebx, 2
            jl L0041ec45
            cmp dword ptr [gPed_676914], ebp
            je L0041ec93
            call ARReplayIsReallyPaused
            test eax, eax
            jne L0041edf1
    L0041ec93:
            fld dword ptr [esi + 0x4a4]
            fdiv dword ptr [esi + 0x4bc]
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x28], ecx
            mov eax, dword ptr [gPed_676914]
            cmp eax, ebp
            fimul dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [esp + 0x10]
            je L0041ecd3
            call ARGetReplayDirection
            test eax, eax
            jge L0041ecd3
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
    L0041ecd3:
            mov edi, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi + 0x460]
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x464]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x468]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x46c]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            cmp dword ptr [esi + 0xc], 7
            fstp st(0)
            jl L0041edb9
            mov eax, dword ptr [esi + 0x135c]
            cmp eax, ebp
            mov dword ptr [esp + 0x3c], eax
            je L0041ed61
            fld dword ptr [esi + 0x1368]
            fmul dword ptr [esi + 0x1340]
            fild dword ptr [esp + 0x3c]
            mov edx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x24], ebp
            fxch st(1)
            fmul dword ptr [gMatchFloat_005898d0]
            mov dword ptr [esp + 0x20], edx
            fild qword ptr [esp + 0x20]
            fxch st(2)
            fmulp st(1), st(0)
            fdiv dword ptr [esi + 0x4b8]
            fxch st(1)
            fmulp st(1), st(0)
            jmp L0041ed94
    L0041ed61:
            test dword ptr [esi + 0x12d0], 0x100000
            je L0041ed77
            mov dword ptr [esp + 0x10], 0
            jmp L0041ed9a
    L0041ed77:
            fld dword ptr [esi + 0x4a4]
            fdiv dword ptr [esi + 0x4b8]
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x18], eax
            fimul dword ptr [esp + 0x18]
    L0041ed94:
            fchs
            fstp dword ptr [esp + 0x10]
    L0041ed9a:
            cmp dword ptr [gPed_676914], ebp
            je L0041edb5
            call ARGetReplayDirection
            test eax, eax
            jge L0041edb5
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
    L0041edb5:
            mov edi, dword ptr [esp + 0x10]
    L0041edb9:
            mov ecx, dword ptr [esi + 0x450]
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x454]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x458]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            mov ecx, dword ptr [esi + 0x45c]
            fstp st(0)
            push edi
            call ControlBoundFunkGroovePlus
            fstp st(0)
    L0041edf1:
            cmp dword ptr [gPed_676914], ebp
            jne L0041f0df
            cmp dword ptr [esi + 0xc], 8
            jne L0041f0e7
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [ecx + 4]
            fcomp dword ptr [gFloat_005897c4]
            fnstsw ax
            test ah, 1
            je L0041f0e7
            fld dword ptr [ecx + 8]
            fmul dword ptr [gFloat_005897d0]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0xc]
            fxch st(2)
            fsub qword ptr [gMatchDouble_005898d8]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fabs
            fxch st(1)
            fmul qword ptr [gDouble_00589638]
            fld st(1)
            fxch st(4)
            fmul dword ptr [gFloat_005897d0]
            fxch st(3)
            fmul dword ptr [gFloat_005897d0]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(3)
            fmulp st(6), st(0)
            mov edx, dword ptr [gLast_cunning_stunt]
            fabs
            fstp dword ptr [esp + 0x3c]
            fxch st(4)
            fstp st(2)
            fld st(1)
            fld dword ptr [esp + 0x3c]
            fxch st(1)
            fcomp dword ptr [gMatchFloat_005898f0]
            fxch st(3)
            fsub qword ptr [gMatchDouble_005898e0]
            fxch st(4)
            fsub qword ptr [gMatchDouble_005898e8]
            fxch st(4)
            fmul qword ptr [gDouble_00589638]
            fxch st(4)
            fmul qword ptr [gDouble_00589638]
            fxch st(4)
            fmulp st(3), st(0)
            fnstsw ax
            fabs
            fst dword ptr [esp + 0x3c]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            test ah, 0x41
            je L0041eedd
            fcomp dword ptr [gMatchFloat_005898f4]
            fnstsw ax
            test ah, 0x41
            je L0041eedf
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gMatchFloat_005898f8]
            fnstsw ax
            test ah, 0x41
            jne L0041ef75
            jmp L0041eedf
    L0041eedd:
            fstp st(0)
    L0041eedf:
            mov edi, dword ptr [esp + 0x40]
            mov eax, edi
            sub eax, edx
            cmp eax, 0x2710
            jbe L0041ef79
            mov edx, dword ptr [gWild_start]
            cmp edx, ebp
            fstp st(0)
            je L0041ef6a
            mov ecx, dword ptr [ecx + 0x258]
            cmp ecx, ebp
            je L0041ef1b
            fld dword ptr [ecx + 0x88]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            je L0041ef6a
    L0041ef1b:
            mov ecx, edi
            sub ecx, edx
            cmp ecx, 0x1f4
            jb L0041f0e7
            mov ecx, 0x12
            call DoFancyHeadup
            mov edx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [edx*4 + gCunning_stunt_bonus]
            call EarnCredits
            mov dword ptr [gLast_cunning_stunt], edi
            mov dword ptr [gOn_me_wheels_start], ebp
            mov dword ptr [gQuite_wild_start], ebp
            mov dword ptr [gQuite_wild_end], ebp
            mov dword ptr [gWoz_upside_down_at_all], ebp
            jmp L0041f0e7
    L0041ef6a:
            mov dword ptr [gWild_start], edi
            jmp L0041f0e7
    L0041ef75:
            mov edi, dword ptr [esp + 0x40]
    L0041ef79:
            fcomp dword ptr [gMatchFloat_005898fc]
            mov dword ptr [gWild_start], ebp
            fnstsw ax
            test ah, 0x41
            je L0041efa1
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [gMatchFloat_00589900]
            fnstsw ax
            test ah, 0x41
            je L0041efa1
            xor eax, eax
            jmp L0041efa6
    L0041efa1:
            mov eax, 1
    L0041efa6:
            cmp dword ptr [esi + 0x12e8], 3
            jle L0041f09a
            mov eax, dword ptr [gQuite_wild_start]
            cmp eax, ebp
            jne L0041efc3
            mov eax, edi
            mov dword ptr [gQuite_wild_start], eax
    L0041efc3:
            mov ecx, dword ptr [gQuite_wild_end]
            cmp ecx, ebp
            je L0041f080
            mov ebx, edi
            sub ebx, edx
            cmp ebx, 0x2710
            jbe L0041f080
            mov edx, eax
            sub edx, ecx
            cmp edx, 0x7d0
            jb L0041f080
            mov edx, dword ptr [gWoz_upside_down_at_all]
            cmp edx, ecx
            jb L0041f080
            cmp edx, eax
            ja L0041f080
            mov ecx, dword ptr [gOn_me_wheels_start]
            cmp ecx, ebp
            jne L0041f028
            mov edx, edi
            sub edx, eax
            cmp edx, 0x12c
            jae L0041f080
            cmp ecx, ebp
            jne L0041f028
            mov dword ptr [gOn_me_wheels_start], edi
            jmp L0041f0e7
    L0041f028:
            sub edi, ecx
            cmp edi, 0x1f4
            jbe L0041f0e7
            mov eax, dword ptr [esi + 8]
            mov eax, dword ptr [eax + 0x258]
            cmp eax, ebp
            je L0041f05a
            fld dword ptr [eax + 0x88]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            je L0041f0e7
    L0041f05a:
            mov ecx, 0x12
            call DoFancyHeadup
            mov ecx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [ecx*4 + gCunning_stunt_bonus]
            call EarnCredits
            call PDGetTotalTime
            mov dword ptr [gLast_cunning_stunt], eax
    L0041f080:
            mov dword ptr [gQuite_wild_start], ebp
            mov dword ptr [gQuite_wild_end], ebp
            mov dword ptr [gOn_me_wheels_start], ebp
            mov dword ptr [gWoz_upside_down_at_all], ebp
            jmp L0041f0e7
    L0041f09a:
            mov dword ptr [gOn_me_wheels_start], ebp
            mov ecx, dword ptr [esi + 0x12e8]
            cmp ecx, ebp
            jne L0041f0d7
            cmp eax, ebp
            je L0041f0d7
            cmp dword ptr [gQuite_wild_end], ebp
            jne L0041f0bc
            mov dword ptr [gQuite_wild_end], edi
    L0041f0bc:
            mov edx, dword ptr [esi + 0x10]
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gMatchFloat_00589904]
            fnstsw ax
            test ah, 1
            je L0041f0e7
            mov dword ptr [gWoz_upside_down_at_all], edi
            jmp L0041f0e7
    L0041f0d7:
            mov dword ptr [gQuite_wild_start], edi
            jmp L0041f0e7
    L0041f0df:
            mov ecx, dword ptr [esi + 8]
            call MungeSpecialVolume
    L0041f0e7:
            mov eax, dword ptr [esp + 0x38]
            mov ecx, dword ptr [gNum_active_cars]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x38], eax
            jl L0041e9d6
    L0041f0fe:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret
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
