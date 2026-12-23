/* Original assembly of CollideCamera2. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004122b0
int C2_NAKED C2_HOOK_FASTCALL CollideCamera2(br_vector3* car_pos, br_vector3* cam_pos, br_vector3* old_camera_pos, int manual_move, tPhysics_object *collision_info) {
    __asm {
            sub esp, 0x310
            mov eax, dword ptr [gCamera]
            push ebx
            mov ebx, ecx
            push ebp
            mov ecx, dword ptr [eax + 0x5c]
            push esi
            push edi
            xor edi, edi
            fld dword ptr [ecx + 8]
            fmul dword ptr [gMatchFloat_00589578]
            mov esi, edx
            mov dword ptr [esp + 0x98], ebx
            mov dword ptr [gCamera_has_collided], edi
            mov dword ptr [esp + 0x58], edi
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x30]
            fchs
            fstp dword ptr [esp + 0x48]
    L004122f0:
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            fld dword ptr [esi + 8]
            fsub dword ptr [ebx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fld st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(2), st(0)
            lea edx, [esp + 0x6c]
            lea eax, [esp + 0x94]
            push edx
            lea ecx, [esp + 0x2c]
            fmul dword ptr [gMatchFloat_0058957c]
            fxch st(1)
            fsqrt
            push eax
            mov eax, dword ptr [gTrack_actor]
            lea edx, [esp + 0x54]
            push ecx
            push edx
            push eax
            lea edx, [esp + 0x30]
            mov ecx, ebx
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058957c]
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058957c]
            fld dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x40]
            fxch st(2)
            fstp dword ptr [esp + 0x30]
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            call ActorFindFace
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L004123e9
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            mov dword ptr [gCamera_has_collided], 1
            _emit 0xd8
        _emit 0x03
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [ebx + 4]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [ebx + 8]
            fxch st(2)
            fstp dword ptr [esp + 0x5c]
            fstp dword ptr [esp + 0x60]
            fstp dword ptr [esp + 0x64]
            jmp L004123fd
    L004123e9:
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x5c], ecx
            mov dword ptr [esp + 0x60], edx
            mov dword ptr [esp + 0x64], eax
    L004123fd:
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412458
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            jmp L0041246e
    L00412458:
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x18], 0
    L0041246e:
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x20]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fadd dword ptr [esp + 0x5c]
            mov eax, dword ptr [gNum_active_non_cars]
            mov ebp, 0
            test eax, eax
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            _emit 0xd8
        _emit 0x03
            fxch st(4)
            fadd dword ptr [ebx + 4]
            fxch st(2)
            fadd dword ptr [ebx + 8]
            fxch st(1)
            fadd dword ptr [esp + 0x60]
            fxch st(3)
            fadd dword ptr [esp + 0x64]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fxch st(3)
            fstp dword ptr [esp + 0x9c]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0xa0]
            fstp dword ptr [esp + 0xa4]
            jle L00412655
            mov edi, offset gActive_non_car_list
    L004124ee:
            mov eax, dword ptr [edi]
            test dword ptr [eax + 0x100], 0x80000
            je L00412640
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x70]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0x14]
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x88]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0xa0]
            call DrMatrix34ApplyLPInverse
            lea eax, [esp + 0x7c]
            lea ecx, [esp + 0x68]
            push eax
            mov eax, dword ptr [edi]
            push ecx
            lea edx, [esp + 0x64]
            mov ecx, dword ptr [eax + 8]
            push edx
            mov edx, dword ptr [ecx + 0x20]
            lea ecx, [esp + 0x7c]
            push edx
            lea edx, [esp + 0x98]
            call ShapeRayCast
            test eax, eax
            je L00412640
            mov eax, dword ptr [edi]
            mov dword ptr [gCamera_has_collided], 1
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x70]
            add edx, 0x2c
            push edx
            mov edx, ebx
            call DrMatrix34ApplyLPInverse
            mov eax, dword ptr [edi]
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx]
            lea ecx, [esp + 0x88]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0xa0]
            call DrMatrix34ApplyLPInverse
            lea eax, [esp + 0x7c]
            lea ecx, [esp + 0x68]
            push eax
            mov eax, dword ptr [edi]
            push ecx
            lea edx, [esp + 0x64]
            mov ecx, dword ptr [eax + 8]
            push edx
            mov edx, dword ptr [ecx + 0x20]
            lea ecx, [esp + 0x7c]
            push edx
            lea edx, [esp + 0x98]
            call ShapeRayCast
            test eax, eax
            je L00412640
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [esp + 0x68]
            fnstsw ax
            test ah, 0x41
            jne L00412640
            mov eax, dword ptr [esp + 0x68]
            mov ecx, dword ptr [esp + 0x7c]
            mov edx, dword ptr [esp + 0x80]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [esp + 0x84]
            mov dword ptr [esp + 0x4c], ecx
            mov ecx, dword ptr [edi]
            mov dword ptr [esp + 0x50], edx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x6c], 0
            mov edx, dword ptr [ecx + 8]
            lea ecx, [esp + 0x5c]
            mov eax, dword ptr [edx]
            lea edx, [esp + 0x38]
            add eax, 0x2c
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x48]
            mov edx, dword ptr [esp + 0x4c]
            add esp, 0xc
            mov dword ptr [esp + 0x5c], eax
            mov dword ptr [esp + 0x60], ecx
            mov dword ptr [esp + 0x64], edx
    L00412640:
            mov eax, dword ptr [gNum_active_non_cars]
            inc ebp
            add edi, 4
            cmp ebp, eax
            jl L004124ee
            mov edi, dword ptr [esp + 0x58]
    L00412655:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L0041286e
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L004126bb
            fld dword ptr [esp + 0x4c]
            fchs
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fchs
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fchs
            fstp dword ptr [esp + 0x54]
            jmp L004126bd
    L004126bb:
            fchs
    L004126bd:
            test edi, edi
            jne L0041286c
            fld st(0)
            fmul qword ptr [gMatchDouble_00589580]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fsubp st(2), st(0)
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x44]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L0041286e
            fld dword ptr [esp + 0x50]
            fcomp qword ptr [gSwing_turn_dot_threshold]
            fld dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 1
            je L0041270f
            fsub dword ptr [gMatchFloat_00589578]
            jmp L00412715
    L0041270f:
            fsub dword ptr [gMatchFloat_00589588]
    L00412715:
            fld dword ptr [esp + 0x4c]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x50]
            fxch st(3)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fabs
            fxch st(2)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x34]
            fdivr dword ptr [esp + 0x44]
            fxch st(1)
            fmulp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            fst dword ptr [esp + 0x58]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x34]
            fxch st(4)
            _emit 0xd9
        _emit 0x1e
            fxch st(4)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fstp dword ptr [esi + 8]
            _emit 0xd8
        _emit 0x23
            fxch st(2)
            fsub dword ptr [ebx + 4]
            fxch st(1)
            fsub dword ptr [ebx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x34]
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L0041280e
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            jmp L00412824
    L0041280e:
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x24], 0
    L00412824:
            fld dword ptr [esp + 0x2c]
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x2c]
            fmul st(0), st(1)
            fxch st(2)
            _emit 0xd8
        _emit 0x03
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            mov edi, 1
            fadd dword ptr [ebx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            mov dword ptr [esp + 0x58], edi
            fstp dword ptr [esi + 8]
            fstp st(0)
            jmp L004122f0
    L0041286c:
            fstp st(0)
    L0041286e:
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            je L00412d84
            mov ecx, dword ptr [esp + 0x6c]
            mov dword ptr [gCamera_has_collided], 1
            test ecx, ecx
            je L004128cf
            mov eax, dword ptr [ecx + 0x14]
            test eax, eax
            je L004128cf
            cmp byte ptr [eax], 0x26
            jne L004128cf
            add ecx, 0x2c
            lea eax, [esp + 0x4c]
            push ecx
            lea ecx, [esp + 0x14]
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x24]
            add esp, 0xc
            mov dword ptr [esp + 0x4c], edx
            mov dword ptr [esp + 0x50], eax
            mov dword ptr [esp + 0x54], ecx
    L004128cf:
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdivr dword ptr [esp + 0x30]
            fchs
            fxch st(1)
            fsub st(0), st(1)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L0041294b
            fld dword ptr [gFLOAT_00589440]
            fdiv dword ptr [esp + 0x2c]
            fxch st(1)
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fsub qword ptr [gMatchDouble_005894c8]
            fxch st(1)
            fld st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L00412945
            fstp st(0)
            fld dword ptr [esp + 0x34]
    L00412945:
            fstp dword ptr [esp + 0x28]
            jmp L0041294d
    L0041294b:
            fstp st(0)
    L0041294d:
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gSwing_turn_speed_threshold]
            fnstsw ax
            test ah, 0x41
            jne L00412966
            mov dword ptr [esp + 0x28], 0x3f4ccccd
    L00412966:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x03
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fsqrt
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fadd dword ptr [ebx + 4]
            fstp dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [ebx + 8]
            fstp dword ptr [esi + 8]
            fcomp dword ptr [gMin_camera_car_distance]
            fnstsw ax
            test ah, 1
            je L00412d84
            test edi, edi
            jne L00412d84
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x50]
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x25
        _emit 0x90
        _emit 0x94
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [gProgram_state+0xbc]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L00412a57
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fchs
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fchs
            fstp dword ptr [esp + 0x18]
    L00412a57:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [gMin_camera_car_distance]
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            faddp st(4), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [gMin_camera_car_distance]
            fsubr dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589590]
            fsubp st(1), st(0)
            fst dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            jne L00412d66
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x40
            jne L00412d66
            fld dword ptr [esp + 0x2c]
            fsqrt
            lea eax, [esp + 0x94]
            lea ecx, [esp + 0x28]
            push eax
            lea edx, [esp + 0x50]
            push ecx
            push edx
            lea edx, [esp + 0x1c]
            mov ecx, esi
            fld dword ptr [esp + 0x54]
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            fdivp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            call FindFace
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00412b93
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
    L00412b93:
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412bdc
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [esp + 0x3c], 0
            fld st(0)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x40]
            jmp L00412bf6
    L00412bdc:
            fstp st(0)
            mov dword ptr [esp + 0x38], 0x3f800000
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x40], 0
    L00412bf6:
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x1c]
            fxch st(1)
            fadd dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fxch st(5)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fstp dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x2c]
            fcomp dword ptr [gMatchFloat_00589594]
            fnstsw ax
            test ah, 1
            je L00412d66
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00412d66
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00412cc9
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            jmp L00412ce3
    L00412cc9:
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x3f800000
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x18], 0
    L00412ce3:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_00589598]
            fnstsw ax
            test ah, 1
            je L00412d64
            fld dword ptr [gMatchFloat_00589594]
            fsub dword ptr [esp + 0x2c]
            fdivrp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x1c]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            jmp L00412d66
    L00412d64:
            fstp st(0)
    L00412d66:
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x03
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fadd dword ptr [ebx + 4]
            fstp dword ptr [esi + 4]
            fadd dword ptr [ebx + 8]
            fstp dword ptr [esi + 8]
    L00412d84:
            lea eax, [esp + 0x2f0]
            lea ecx, [esp + 0x2f0]
            push eax
            mov dword ptr [esp + 0xd0], ecx
            call BrMatrix34Identity
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x34]
            fxch st(5)
            fsub dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x34]
            add esp, 4
            mov ecx, eax
            lea edx, [esp + 0x110]
            mov dword ptr [esp + 0x14], ecx
            push 0
            fstp dword ptr [esp + 0xd4]
            fxch st(3)
            fsub dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            _emit 0xd8
        _emit 0x06
            fxch st(3)
            fadd dword ptr [esi + 4]
            fxch st(4)
            fadd dword ptr [esi + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xd8]
            push 6
            lea ecx, [esp + 0xd4]
            fstp dword ptr [esp + 0xe0]
            fxch st(1)
            fstp dword ptr [esp + 0xe4]
            fxch st(1)
            fstp dword ptr [esp + 0xe8]
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x20], eax
            fstp dword ptr [esp + 0xec]
            call FindFacesInBox
            mov ebp, eax
            test ebp, ebp
            jle L00412ef0
            lea edx, [esp + 0xb4]
            lea ecx, [esp + 0x144]
            mov edi, ebp
            mov ebx, 0x1000
    L00412e4e:
            mov eax, dword ptr [ecx - 0x34]
            test dword ptr [eax + 0x20], ebx
            je L00412e9b
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00412e9b
            _emit 0xd9
        _emit 0x01
            fchs
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ecx + 4]
            fchs
            fstp dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fchs
            fstp dword ptr [ecx + 8]
    L00412e9b:
            fld dword ptr [esi + 4]
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [ecx - 0x30]
            fxch st(1)
            fsub dword ptr [ecx - 0x2c]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fxch st(2)
            fsub dword ptr [ecx - 0x28]
            fld dword ptr [ecx + 8]
            fxch st(5)
            fstp dword ptr [esp + 0x10]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            add ecx, 0x50
            add edx, 4
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            dec edi
            faddp st(1), st(0)
            fstp dword ptr [edx - 4]
            jne L00412e4e
    L00412ef0:
            xor ebx, ebx
            lea edi, [esp + 0xa8]
            mov dword ptr [esp + 0x2c], ebx
    L00412efd:
            fld dword ptr [gMatchFloat_0058959c]
            xor ecx, ecx
            test ebp, ebp
            jle L00412f36
            lea edx, [esp + 0xb4]
    L00412f10:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00412f2e
            _emit 0xd8
        _emit 0x12
            fnstsw ax
            test ah, 0x41
            jne L00412f2e
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            mov dword ptr [edi], ecx
    L00412f2e:
            inc ecx
            add edx, 4
            cmp ecx, ebp
            jl L00412f10
    L00412f36:
            fcomp dword ptr [gMatchFloat_0058959c]
            fnstsw ax
            test ah, 0x40
            jne L00412f59
            mov ecx, dword ptr [edi]
            inc ebx
            add edi, 4
            cmp ebx, 3
            mov dword ptr [esp + ecx*4 + 0xb4], 0xc2c80000
            jl L00412efd
    L00412f59:
            test ebx, ebx
            mov dword ptr [esp + 0x2c], ebx
            mov dword ptr [esp + 0x34], ebx
            jle L004133e8
            mov eax, dword ptr [esp + 0xa8]
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fxch st(1)
            lea eax, [eax + eax*4]
            shl eax, 4
            fsub dword ptr [esp + eax + 0x114]
            fxch st(1)
            fsub dword ptr [esp + eax + 0x118]
            fld dword ptr [esi + 8]
            fsub dword ptr [esp + eax + 0x11c]
            fld dword ptr [esp + eax + 0x144]
            fld dword ptr [esp + eax + 0x148]
            fxch st(4)
            fstp dword ptr [esp + 0x10]
            lea ebx, [esp + eax + 0x144]
            lea ebp, [esp + eax + 0x148]
            fld dword ptr [esp + eax + 0x14c]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            lea ecx, [esp + eax + 0x14c]
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(3), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fcomp st(1)
            mov dword ptr [esp + 0x48], ecx
            fnstsw ax
            test ah, 0x41
            jne L00413039
            fsubr dword ptr [esp + 0x30]
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x06
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esi + 4]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
    L00413039:
            cmp dword ptr [esp + 0x2c], 1
            fstp st(0)
            jle L004133e8
            mov eax, dword ptr [esp + 0xac]
            mov edi, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x03
            lea eax, [eax + eax*4]
            shl eax, 4
            mov dword ptr [esp + 0x44], eax
            fld dword ptr [esp + eax + 0x144]
            fld dword ptr [esp + eax + 0x148]
            _emit 0xd9
        _emit 0x07
            lea ecx, [esp + eax + 0x144]
            lea edx, [esp + eax + 0x148]
            fld dword ptr [esp + eax + 0x14c]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            lea edi, [esp + eax + 0x14c]
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_005895a0]
            fnstsw ax
            test ah, 0x41
            jne L0041311c
            cmp dword ptr [esp + 0x2c], 2
            jle L0041311c
            mov eax, dword ptr [esp + 0xb0]
            mov edx, dword ptr [esp + 0x48]
            fstp st(0)
            _emit 0xd9
        _emit 0x02
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x34], 2
            shl eax, 4
            mov dword ptr [esp + 0x44], eax
            fld dword ptr [esp + eax + 0x14c]
            fld dword ptr [esp + eax + 0x148]
            _emit 0xd9
        _emit 0x03
            lea edi, [esp + eax + 0x14c]
            lea edx, [esp + eax + 0x148]
            fld dword ptr [esp + eax + 0x144]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            lea ecx, [esp + eax + 0x144]
            faddp st(1), st(0)
    L0041311c:
            fcomp dword ptr [gMatchFloat_005895a0]
            fnstsw ax
            test ah, 0x41
            je L00413233
            fld dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x44]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + eax + 0x118]
            fxch st(1)
            fsub dword ptr [esp + eax + 0x11c]
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fsub dword ptr [esp + eax + 0x114]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(3)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fcomp dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00413233
            mov eax, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x03
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            _emit 0xd9
        _emit 0x03
            fxch st(1)
            faddp st(2), st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x30]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            _emit 0xd9
        _emit 0x1a
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fstp st(2)
            _emit 0xd9
        _emit 0x17
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fstp st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
    L00413233:
            cmp dword ptr [esp + 0x34], 2
            jle L004133e8
            fld dword ptr [esi + 8]
            mov eax, dword ptr [esp + 0x44]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + eax + 0x118]
            fxch st(1)
            fsub dword ptr [esp + eax + 0x11c]
            _emit 0xd9
        _emit 0x06
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fsub dword ptr [esp + eax + 0x114]
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x30]
            fxch st(3)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fcomp dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004133e8
            fld dword ptr [esp + 0x2c]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            jne L004133e8
            mov eax, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x00
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd8
        _emit 0x0f
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x0a
            fsubp st(1), st(0)
            mov eax, dword ptr [esp + 0xb0]
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fmulp st(4), st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            lea eax, [eax + eax*4]
            _emit 0xd8
        _emit 0x09
            shl eax, 4
            lea ecx, [esp + eax + 0x148]
            lea edx, [esp + eax + 0x14c]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esp + eax + 0x144]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            lea edi, [esp + eax + 0x144]
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L0041336b
            fld dword ptr [esp + 0x38]
            fchs
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fchs
            fstp dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fchs
            fstp dword ptr [esp + 0x40]
    L0041336b:
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x02
            _emit 0xd9
        _emit 0x07
            fld dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(3)
            fcomp dword ptr [gMatchFloat_00589494]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fnstsw ax
            faddp st(1), st(0)
            test ah, 0x41
            jne L004133e6
            fld dword ptr [esp + 0x30]
            fsub dword ptr [esp + 0x2c]
            fdivrp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [esi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
            jmp L004133e8
    L004133e6:
            fstp st(0)
    L004133e8:
            mov edi, dword ptr [esp + 0x32c]
            test edi, edi
            je L0041355b
            cmp dword ptr [gAction_replay_camera_mode], 3
            je L0041355b
    L00413404:
            fld dword ptr [esi + 4]
            mov eax, dword ptr [esp + 0x98]
            _emit 0xd9
        _emit 0x06
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [esi + 8]
            fsub dword ptr [eax + 8]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00413462
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            fstp st(0)
            jmp L00413480
    L00413462:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L00413480:
            fld dword ptr [esp + 0x30]
            fmul st(0), st(1)
            mov eax, dword ptr [edi]
            mov edx, esi
            add eax, 0x2c
            lea ecx, [esp + 0x70]
            fstp dword ptr [esp + 0x1c]
            push eax
            fstp st(0)
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [esi + 4]
            fsub dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x18]
            fld dword ptr [esi + 8]
            fsub dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x1c]
            call DrMatrix34ApplyLPInverse
            mov ecx, dword ptr [edi]
            lea edx, [esp + 0x10]
            add ecx, 0x2c
            push ecx
            lea ecx, [esp + 0x8c]
            call DrMatrix34ApplyLPInverse
            lea edx, [esp + 0x7c]
            lea eax, [esp + 0x28]
            push edx
            mov edx, dword ptr [edi + 0x20]
            lea ecx, [esp + 0x60]
            push eax
            push ecx
            push edx
            lea edx, [esp + 0x98]
            lea ecx, [esp + 0x80]
            call ShapeRayCast
            mov ebx, eax
            test ebx, ebx
            je L0041355b
            jle L0041352d
            mov eax, dword ptr [edi]
            lea ecx, [esp + 0x5c]
            add eax, 0x2c
            push eax
            push ecx
            push esi
            call BrMatrix34ApplyP
            add esp, 0xc
    L0041352d:
            fld dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xd8
        _emit 0x06
            fxch st(1)
            fadd dword ptr [esi + 4]
            fxch st(2)
            fadd dword ptr [esi + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 4]
            test ebx, ebx
            fstp dword ptr [esi + 8]
            jl L00413404
    L0041355b:
            mov eax, dword ptr [esp + 0x58]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x310
            ret 0xc
            nop
            nop
            nop
            nop
    }
}
