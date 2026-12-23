/* Original assembly of GeneralisedPositionExternalCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00410c60
void C2_NAKED C2_HOOK_FASTCALL GeneralisedPositionExternalCamera(tCar_spec* pCar, br_matrix34* pMat, br_vector3* pPos, float pSpeed, float pSpeedo_speed, br_vector3* pDirection, br_vector3* pOmega, tU32 pTime_difference) {
    __asm {
            sub esp, 0x54
            mov eax, dword ptr [gCamera]
            mov dword ptr [esp + 0x10], ecx
            push ebx
            xor ebx, ebx
            lea ecx, [eax + 0x2c]
            mov eax, dword ptr [gCountdown]
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x24], ecx
            mov ebp, 1
            je L00410cad
            mov edx, dword ptr [esp + 0x68]
            mov dword ptr [esp + 0x1c], ebp
            fld dword ptr [edx + 4]
            fsub qword ptr [gMatchDouble_005894b8]
            fld dword ptr [gCamera_height]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            jne L00410cb1
    L00410cad:
            mov dword ptr [esp + 0x1c], ebx
    L00410cb1:
            lea eax, [ecx + 0x24]
            mov dword ptr [esp + 0x28], eax
            mov eax, dword ptr [eax]
            mov dword ptr [esp + 0x58], eax
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [esp + 0x5c], edx
            mov eax, dword ptr [ecx + 0x2c]
            mov dword ptr [esp + 0x60], eax
            mov eax, dword ptr [gProgram_state+0x4c]
            cmp eax, ebx
            jne L0041190b
            mov ecx, 0x63
            mov dword ptr [esp + 0x18], ebx
            call GetRuntimeVariable
            test eax, eax
            jne L00410d13
            cmp dword ptr [gRace_finished], ebx
            je L00410d13
            cmp dword ptr [gPed_676914], ebx
            jne L00410d13
            mov eax, dword ptr [gCar_to_view]
            cmp eax, offset gProgram_state+0xac
            je L00410d0f
            cmp dword ptr [eax + 0x1d4], ebx
            je L00410d13
    L00410d0f:
            mov ecx, ebp
            jmp L00410d15
    L00410d13:
            xor ecx, ecx
    L00410d15:
            cmp ecx, ebx
            je L00410d25
            cmp dword ptr [gCamera_has_collided], ebx
            jne L00410d25
            mov esi, ebp
            jmp L00410d27
    L00410d25:
            xor esi, esi
    L00410d27:
            fld dword ptr [gCamera_zoom]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L00410d3e
            mov edx, ebp
            jmp L00410d40
    L00410d3e:
            xor edx, edx
    L00410d40:
            _emit 0x3b
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            je L00410db4
            mov eax, dword ptr [gSave_camera]
            cmp ecx, ebx
            je L00410d7b
            cmp eax, ebp
            je L00410da5
            mov eax, dword ptr [gCamera_zoom]
            mov di, word ptr [gCamera_yaw]
            mov dword ptr [gSave_camera+0x4], eax
            mov word ptr [gSave_camera+0x8], di
            mov dword ptr [gSave_camera], ebp
            _emit 0x89
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jmp L00410dbb
    L00410d7b:
            cmp eax, ebx
            je L00410da5
            mov eax, dword ptr [gSave_camera+0x4]
            mov di, word ptr [gSave_camera+0x8]
            mov dword ptr [gCamera_zoom], eax
            mov word ptr [gCamera_yaw], di
            mov dword ptr [gSave_camera], ebx
            _emit 0x89
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jmp L00410dbb
    L00410da5:
            mov di, word ptr [gCamera_yaw]
            _emit 0x89
        _emit 0x0d
        _emit 0x0c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jmp L00410dbb
    L00410db4:
            mov di, word ptr [gCamera_yaw]
    L00410dbb:
            mov eax, dword ptr [gMap_view]
            mov ebp, dword ptr [gCamera_sign]
            cmp eax, 2
            je L00411010
            cmp dword ptr [gProgram_state+0x4c], ebx
            jne L00411010
            cmp dword ptr [gPed_676914], ebx
            je L00410def
            cmp dword ptr [gAction_replay_camera_mode], ebx
            jg L00411010
    L00410def:
            mov ebx, dword ptr [gCamera_key_flags]
            test bl, 4
            jne L00410e02
            test esi, esi
            je L00410e72
            test edx, edx
            jne L00410e72
    L00410e02:
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x38], eax
            lea eax, [ecx + ecx + 1]
            fild qword ptr [esp + 0x38]
            mov dword ptr [esp + 0x38], eax
            fild dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_005894c0]
            fxch st(1)
            fdivp st(1), st(0)
            fadd dword ptr [gCamera_zoom]
            fst dword ptr [gCamera_zoom]
            fcomp dword ptr [gMatchFloat_00589484]
            fnstsw ax
            test ah, 0x41
            jne L00410e51
            mov dword ptr [gCamera_zoom], 0x40000000
    L00410e51:
            test esi, esi
            je L00410e72
            fld dword ptr [gCamera_zoom]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 0x41
            jne L00410e72
            mov dword ptr [gCamera_zoom], 0x3f800000
    L00410e72:
            test bl, 2
            jne L00410e87
            test esi, esi
            je L00410f25
            test edx, edx
            je L00410f25
    L00410e87:
            mov edx, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], 0
            mov dword ptr [esp + 0x38], edx
            lea eax, [ecx + ecx + 1]
            fild qword ptr [esp + 0x38]
            mov dword ptr [esp + 0x38], eax
            mov edx, dword ptr [gAction_replay_camera_mode]
            fild dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [gMatchFloat_005894c0]
            fxch st(1)
            fdivp st(1), st(0)
            cmp edx, 5
            fsubr dword ptr [gCamera_zoom]
            fstp dword ptr [gCamera_zoom]
            jne L00410ed2
            fld qword ptr [gMatchDouble_005894c8]
            jmp L00410ed8
    L00410ed2:
            fld qword ptr [gMatchDouble_005894d0]
    L00410ed8:
            fld dword ptr [gCamera_zoom]
            fcompp
            fnstsw ax
            test ah, 1
            je L00410f25
            cmp dword ptr [gAction_replay_camera_mode], 5
            jne L00410ef8
            fld qword ptr [gMatchDouble_005894c8]
            jmp L00410efe
    L00410ef8:
            fld qword ptr [gMatchDouble_005894d0]
    L00410efe:
            fstp dword ptr [gCamera_zoom]
            test esi, esi
            je L00410f25
            fld dword ptr [gCamera_zoom]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00410f25
            mov dword ptr [gCamera_zoom], 0x3f800000
    L00410f25:
            test ecx, ecx
            je L00410f48
            fld dword ptr [gProgram_state+0x550]
            fcomp qword ptr [gMatchDouble_005894d8]
            fnstsw ax
            test ah, 1
            je L00410f48
            and ebx, 0xffffffef
            or ebx, 8
            mov dword ptr [gCamera_key_flags], ebx
    L00410f48:
            test ebp, ebp
            mov eax, ebx
            je L00410f53
            shr eax, 3
            jmp L00410f56
    L00410f53:
            shr eax, 4
    L00410f56:
            mov esi, dword ptr [gCamera_reset]
            and eax, 1
            test eax, eax
            je L00410f9a
            test esi, esi
            jne L00410f92
            mov ecx, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], esi
            mov dword ptr [esp + 0x38], ecx
            fild qword ptr [esp + 0x38]
            fmul dword ptr [gMatchFloat_005894e0]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            add di, ax
            mov word ptr [gCamera_yaw], di
    L00410f92:
            mov dword ptr [esp + 0x18], 1
    L00410f9a:
            test ebp, ebp
            mov eax, ebx
            je L00410fa5
            shr eax, 4
            jmp L00410fa8
    L00410fa5:
            shr eax, 3
    L00410fa8:
            and eax, 1
            test eax, eax
            je L00410ffc
            test esi, esi
            jne L00410fde
            mov edx, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x3c], esi
            mov dword ptr [esp + 0x38], edx
            fild qword ptr [esp + 0x38]
            fmul dword ptr [gMatchFloat_005894e0]
            fmul qword ptr [gMatchDouble_005894e8]
            call _ftol
            add di, ax
            mov word ptr [gCamera_yaw], di
    L00410fde:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L00411016
            xor di, di
            mov dword ptr [gCamera_reset], 1
            mov word ptr [gCamera_yaw], di
            jmp L00411016
    L00410ffc:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            jne L00411016
            mov dword ptr [gCamera_reset], 0
            jmp L00411016
    L00411010:
            mov ebx, dword ptr [gCamera_key_flags]
    L00411016:
            test bl, 0x18
            jne L0041102b
            mov eax, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x14], 0
            test eax, eax
            je L00411033
    L0041102b:
            mov dword ptr [esp + 0x14], 1
    L00411033:
            test bl, 6
            mov dword ptr [esp + 0x38], 0
            je L00411048
            mov dword ptr [esp + 0x38], 1
    L00411048:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L00411062
            xor di, di
            mov dword ptr [esp + 0x14], 1
            mov word ptr [gCamera_yaw], di
    L00411062:
            fld dword ptr [esp + 0x70]
            fabs
            fcomp qword ptr [gSwing_reverse_speed_threshold]
            mov edx, dword ptr [esp + 0x74]
            mov ecx, dword ptr [gCamera_mode]
            fnstsw ax
            test ah, 0x41
            jne L004110a1
            test ecx, ecx
            jle L004110a1
            mov eax, dword ptr [gAction_replay_camera_mode]
            or ecx, 0xffffffff
            test eax, eax
            mov dword ptr [gCamera_mode], ecx
            jne L00411932
            xor ebp, ebp
            mov dword ptr [gCamera_sign], ebp
    L004110a1:
            mov ebx, dword ptr [esp + 0x10]
    L004110a5:
            mov esi, dword ptr [esp + 0x20]
            test esi, esi
            je L004110f5
            mov eax, dword ptr [esi + 0x64]
            test eax, eax
            je L004110f5
            cmp ecx, -2
            je L004110f5
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004110d8
            call ARReplayForwards
            mov di, word ptr [gCamera_yaw]
            test eax, eax
            je L004110e5
            mov ebp, dword ptr [gCamera_sign]
    L004110d8:
            mov ecx, 1
            mov dword ptr [gCamera_mode], ecx
            jmp L004110f1
    L004110e5:
            mov ecx, dword ptr [gCamera_mode]
            mov ebp, dword ptr [gCamera_sign]
    L004110f1:
            mov edx, dword ptr [esp + 0x74]
    L004110f5:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L00411115
            mov eax, dword ptr [gCamera_reset]
            test eax, eax
            jne L00411115
            cmp ecx, -2
            je L00411115
            cmp dword ptr [gAction_replay_camera_mode], 4
            jne L0041111d
    L00411115:
            xor ecx, ecx
            mov dword ptr [gCamera_mode], ecx
    L0041111d:
            fld dword ptr [gCamera_zoom]
            fsqrt
            test ecx, ecx
            fsub dword ptr [gMatchFloat_005894f8]
            fstp dword ptr [esp + 0x18]
            je L00411154
            cmp ecx, -1
            je L00411154
            mov esi, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x68]
            xor edx, edx
            mov word ptr [gUNK_006792f4], dx
            mov dword ptr [gUNK_006792f8], edx
            jmp L00411433
    L00411154:
            cmp dword ptr [gAction_replay_camera_mode], 4
            jne L00411169
            fld dword ptr [ebx + 0x18]
            fchs
            fld dword ptr [ebx + 0x20]
            fchs
            jmp L0041116e
    L00411169:
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 8]
    L0041116e:
            test esi, esi
            je L004112f7
            fld dword ptr [esi + 0x7c]
            fcomp dword ptr [gMatchFloat_005894fc]
            fnstsw ax
            test ah, 0x41
            je L004112f7
            test ecx, ecx
            jne L004112f7
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            je L0041124e
            cmp di, 0x7ff8
            mov ax, di
            jbe L004111b5
            sub ax, 0x7ff8
            mov dword ptr [esp + 0x30], eax
            mov ax, word ptr [esp + 0x30]
    L004111b5:
            cmp ax, 0x1ffe
            jbe L00411204
            cmp ax, 0x5ffa
            jae L00411204
            _emit 0xa1
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L004112f7
            fld dword ptr [esi + 0x122c]
            fmul dword ptr [esi + 0x1254]
            fld qword ptr [gOne_00589438]
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            lea ecx, [ebp + ebp]
            mov edx, 1
            sub edx, ecx
            _emit 0xc7
        _emit 0x05
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
        _emit 0x00
            jmp L00411241
    L00411204:
            _emit 0xa1
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            test eax, eax
            jne L0041125b
            fld dword ptr [esi + 0x122c]
            fmul dword ptr [esi + 0x1254]
            fld qword ptr [gOne_00589438]
            fpatan
            fmul qword ptr [gMatchDouble_00589500]
            call _ftol
            lea ecx, [ebp + ebp]
            mov edx, 1
            sub edx, ecx
            _emit 0xc7
        _emit 0x05
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
    L00411241:
            imul eax, edx
            add di, ax
            mov word ptr [gCamera_yaw], di
    L0041124e:
            _emit 0xa1
        _emit 0x38
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            test eax, eax
            je L004112f7
    L0041125b:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L004112f7
            cmp dword ptr [gAction_replay_camera_mode], 4
            je L004112f7
            fld dword ptr [esi + 0x122c]
            fmul dword ptr [esi + 0x1254]
            fld qword ptr [gOne_00589438]
            fpatan
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x30], eax
            fild dword ptr [esp + 0x30]
            fld st(1)
            fxch st(1)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fmul st(0), st(5)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x2c]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            fmul st(0), st(5)
            fxch st(3)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x30]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            fstp st(3)
            fstp st(0)
    L004112f7:
            fld st(1)
            fld st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L0041133a
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [esp + 0x44], 0
            fld st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x48]
            fstp st(0)
            fstp st(0)
            jmp L00411358
    L0041133a:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x40], 0x3f800000
            mov dword ptr [esp + 0x44], 0
            mov dword ptr [esp + 0x48], 0
    L00411358:
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L0041136a
            cmp dword ptr [gAction_replay_camera_mode], 4
            jne L00411374
    L0041136a:
            mov dword ptr [gCamera_sign], 0
    L00411374:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L0041138f
            call ARReplayIsReallyPaused
            test eax, eax
            je L0041138f
            mov eax, dword ptr [esp + 0x20]
            push eax
            push 0
            jmp L00411399
    L0041138f:
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x7c]
            push edx
            push eax
    L00411399:
            mov ecx, dword ptr [esp + 0x78]
            mov edx, dword ptr [esp + 0x74]
            mov eax, dword ptr [esp + 0x80]
            mov esi, dword ptr [esp + 0x2c]
            push ecx
            push edx
            lea ecx, [esp + 0x50]
            push eax
            push ecx
            mov ecx, dword ptr [esp + 0x28]
            mov edx, esi
            call SwingCamera
            fld dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x48]
            fxch st(2)
            mov ebx, dword ptr [esp + 0x68]
            mov edx, dword ptr [esp + 0x28]
            _emit 0xd8
        _emit 0x2b
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [ebx + 4]
            fsub st(0), st(1)
            fxch st(2)
            fstp st(1)
            fxch st(1)
            fstp dword ptr [esi + 0x28]
            fld dword ptr [ebx + 8]
            fsub st(0), st(1)
            fstp dword ptr [esi + 0x2c]
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [esp + 0x40]
            mov di, word ptr [gCamera_yaw]
            mov ebp, dword ptr [gCamera_sign]
            mov dword ptr [gView_direction+0x4], ecx
            mov ecx, dword ptr [gCamera_mode]
            mov dword ptr [gView_direction+0x8], edx
            fstp st(0)
            mov dword ptr [gView_direction], eax
            xor edx, edx
    L00411433:
            cmp ecx, 1
            jne L00411748
            _emit 0xd9
        _emit 0x03
            fsub dword ptr [gCamera_pos_before_collide]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [gCamera_pos_before_collide+0x4]
            fld dword ptr [ebx + 8]
            fsub dword ptr [gCamera_pos_before_collide+0x8]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            cmp eax, edx
            mov eax, dword ptr [gCamera_pos_before_collide]
            mov dword ptr [esp + 0x58], eax
            mov eax, dword ptr [gCamera_pos_before_collide+0x8]
            fstp dword ptr [esp + 0x54]
            mov dword ptr [esp + 0x5c], ecx
            mov dword ptr [esp + 0x60], eax
            je L0041150e
            mov ax, word ptr [gOld_yaw__car]
            sub di, ax
            mov word ptr [gCamera_yaw], ax
            neg ebp
            sbb ebp, ebp
            and ebp, 0xfffffffe
            inc ebp
            imul edi, ebp
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x54]
            mov eax, edi
            and eax, 0xffff
            mov dword ptr [esp + 0x70], eax
            fild dword ptr [esp + 0x70]
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x68]
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fxch st(3)
            fmul dword ptr [esp + 0x70]
            fld dword ptr [esp + 0x70]
            fxch st(3)
            fmul dword ptr [esp + 0x68]
            fxch st(3)
            fmul dword ptr [esp + 0x4c]
            fxch st(4)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x70]
            mov ecx, dword ptr [esp + 0x70]
            fxch st(2)
            fsubp st(1), st(0)
            mov dword ptr [esp + 0x4c], ecx
            fstp dword ptr [esp + 0x54]
            fstp st(0)
    L0041150e:
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            fxch st(1)
            fmul dword ptr [esp + 0x54]
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00411555
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            jmp L0041156b
    L00411555:
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [esp + 0x48], 0
    L0041156b:
            mov ecx, dword ptr [gAction_replay_camera_mode]
            cmp ecx, edx
            jne L004115e7
            cmp dword ptr [esp + 0x14], edx
            jne L004115e7
            mov eax, dword ptr [esp + 0x10]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x20]
            fld dword ptr [eax + 0x1c]
            fxch st(4)
            fmul st(0), st(6)
            fld dword ptr [eax + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x48]
            faddp st(1), st(0)
            fxch st(4)
            fmul st(0), st(5)
            faddp st(4), st(0)
            fxch st(1)
            fmul dword ptr [gView_direction]
            fxch st(1)
            fmul dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul dword ptr [gView_direction+0x4]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004115e7
            mov eax, dword ptr [gView_direction+0x8]
            fstp st(0)
            fstp st(0)
            fld dword ptr [gView_direction]
            fld dword ptr [gView_direction+0x4]
            mov dword ptr [esp + 0x48], eax
            jmp L004115fe
    L004115e7:
            mov eax, dword ptr [esp + 0x48]
            fld st(1)
            mov dword ptr [gView_direction+0x8], eax
            fstp dword ptr [gView_direction]
            fst dword ptr [gView_direction+0x4]
    L004115fe:
            fld dword ptr [esp + 0x18]
            fchs
            fxch st(2)
            fmul st(0), st(2)
            fld dword ptr [esp + 0x48]
            fxch st(2)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x4c]
            fxch st(3)
            fmul st(0), st(4)
            fld dword ptr [esp + 0x54]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fxch st(3)
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(3)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esp + 0x48]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fmul dword ptr [esp + 0x54]
            fxch st(1)
            faddp st(2), st(0)
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x30], eax
            cmp ecx, edx
            fild qword ptr [esp + 0x30]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x70]
            fxch st(1)
            fmul dword ptr [gSwing_milliseconds_to_seconds]
            fxch st(1)
            fst dword ptr [esp + 0x70]
            _emit 0xd8
        _emit 0x25
        _emit 0x90
        _emit 0x94
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fmulp st(1), st(0)
            fdiv dword ptr [esp + 0x70]
            fstp dword ptr [esp + 0x70]
            fstp st(0)
            je L00411728
            fld dword ptr [esp + 0x70]
            fcomp dword ptr [gFLOAT_00589440]
            fnstsw ax
            test ah, 1
            je L00411728
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411728
            fld dword ptr [esp + 0x70]
            fsub dword ptr [gFLOAT_00589440]
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(2)
            fadd dword ptr [esp + 0x44]
            fxch st(1)
            fadd dword ptr [esp + 0x48]
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x48]
            fstp st(0)
    L00411728:
            _emit 0xd9
        _emit 0x03
            fadd dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ebx + 4]
            fadd dword ptr [esp + 0x44]
            fstp dword ptr [esi + 0x28]
            fld dword ptr [esp + 0x48]
            fadd dword ptr [ebx + 8]
            fstp dword ptr [esi + 0x2c]
    L00411748:
            fld dword ptr [gCamera_zoom]
            mov eax, dword ptr [esp + 0x7c]
            mov dword ptr [esp + 0x34], edx
            fmul dword ptr [gCamera_zoom]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [gCamera_frozen]
            fild qword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [gMatchFloat_00589514]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589518]
            fxch st(1)
            fstp dword ptr [esp + 0x68]
            cmp eax, edx
            fstp dword ptr [esp + 0x70]
            jne L00411833
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004117a1
            call ARReplayIsReallyPaused
            test eax, eax
            jne L00411833
    L004117a1:
            cmp dword ptr [esp + 0x7c], 0x1388
            jb L004117b6
            mov ecx, dword ptr [ebx + 4]
            mov dword ptr [gCamera_height], ecx
            jmp L00411833
    L004117b6:
            mov eax, dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x70]
            test eax, eax
            je L00411802
            fcomp dword ptr [gMatchFloat_0058951c]
            fnstsw ax
            test ah, 0x41
            jne L004117d7
            mov dword ptr [esp + 0x70], 0x3e4ccccd
    L004117d7:
            fld dword ptr [esp + 0x70]
            fmul dword ptr [gMatchFloat_00589520]
            fsubr dword ptr [gCamera_height]
            fst dword ptr [gCamera_height]
            fcomp dword ptr [ebx + 4]
            fnstsw ax
            test ah, 1
            je L00411833
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [gCamera_height], edx
            jmp L00411833
    L00411802:
            fmul dword ptr [gMatchFloat_00589520]
            fld dword ptr [ebx + 4]
            fld dword ptr [esp + 0x70]
            fmul dword ptr [gMatchFloat_00589524]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fsubr dword ptr [gFLOAT_00589440]
            fxch st(1)
            fadd dword ptr [gCamera_height]
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [gCamera_height]
    L00411833:
            mov eax, dword ptr [esp + 0x74]
            fld dword ptr [eax + 4]
            fmul dword ptr [esp + 0x18]
            fcom dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411875
            fld dword ptr [esp + 0x68]
            fld dword ptr [ebx + 4]
            fsubrp st(2), st(0)
            fmul dword ptr [gMatchFloat_00589494]
            fld dword ptr [gCamera_height]
            fxch st(1)
            fsubp st(2), st(0)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00411875
            fstp dword ptr [gCamera_height]
            jmp L00411877
    L00411875:
            fstp st(0)
    L00411877:
            fld dword ptr [esp + 0x68]
            mov edi, dword ptr [esp + 0x28]
            mov ecx, ebx
            fadd dword ptr [gCamera_height]
            _emit 0xd9
        _emit 0x07
            fxch st(1)
            mov edx, edi
            fstp dword ptr [esi + 0x28]
            fstp dword ptr [gCamera_pos_before_collide]
            mov eax, dword ptr [esi + 0x28]
            mov dword ptr [gCamera_pos_before_collide+0x4], eax
            mov eax, dword ptr [esi + 0x2c]
            mov dword ptr [gCamera_pos_before_collide+0x8], eax
            call CollideCameraWithOtherCars
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L004118b8
            mov ecx, dword ptr [eax + 8]
            jmp L004118ba
    L004118b8:
            xor ecx, ecx
    L004118ba:
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L004118ce
            mov eax, dword ptr [esp + 0x38]
            test eax, eax
            jne L004118ce
            xor eax, eax
            jmp L004118d3
    L004118ce:
            mov eax, 1
    L004118d3:
            push ecx
            lea ecx, [esp + 0x5c]
            push eax
            push ecx
            mov edx, edi
            mov ecx, ebx
            call CollideCamera2
            mov eax, dword ptr [gCamera_has_collided]
            test eax, eax
            je L004118fd
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L004118fd
            mov edx, dword ptr [ebx + 4]
            mov dword ptr [gCamera_height], edx
    L004118fd:
            push 0x3f800000
            mov edx, esi
            mov ecx, ebx
            call PointCameraAtCar
    L0041190b:
            mov ax, word ptr [gCamera_yaw]
            fld dword ptr [gCamera_zoom]
            mov word ptr [gOld_yaw__car], ax
            call _ftol
            pop edi
            pop esi
            pop ebp
            mov word ptr [gOld_zoom], ax
            pop ebx
            add esp, 0x54
            ret 0x18
    L00411932:
            mov ebx, dword ptr [esp + 0x10]
            fld dword ptr [edx + 8]
            fld dword ptr [ebx + 0x20]
            fld dword ptr [ebx + 0x1c]
            fld dword ptr [ebx + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [edx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411970
            mov ebp, 1
            mov dword ptr [gCamera_sign], ebp
            jmp L004110a5
    L00411970:
            xor ebp, ebp
            mov dword ptr [gCamera_sign], ebp
            jmp L004110a5
            nop
            nop
            nop
    }
}
