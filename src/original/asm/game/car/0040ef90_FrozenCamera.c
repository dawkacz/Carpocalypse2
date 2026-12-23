/* Original assembly of FrozenCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040ef90
void C2_NAKED C2_HOOK_FASTCALL FrozenCamera(tCar_spec* pCar, tU32 pTime) {
    __asm {
            sub esp, 0x28
            push ebx
            push esi
            push edi
            mov edi, ecx
            mov ecx, dword ptr [gCamera_key_flags]
            mov esi, edx
            mov eax, ecx
            and eax, 8
            je L0040efeb
            test cl, 0x10
            je L0040efeb
            call InitialiseExternalCamera
            mov eax, dword ptr [edi + 8]
            mov edx, dword ptr [edi + 0x4a4]
            add eax, 0x74
            push esi
            lea ecx, [edi + 0x70]
            push eax
            mov eax, dword ptr [edi + 0x7c]
            push ecx
            push edx
            mov edx, dword ptr [edi + 0x10]
            lea ecx, [edi + 0x4c]
            push eax
            push ecx
            add edx, 0x2c
            mov ecx, edi
            call GeneralisedPositionExternalCamera
            mov ecx, dword ptr [gCamera_key_flags]
            mov dword ptr [gAction_replay_manual_camera_target_type], 0
            jmp L0040f026
    L0040efeb:
            test eax, eax
            je L0040f003
            fld dword ptr [gManual_camera_yaw]
            fsub dword ptr [gManual_camera_turn_step]
            fstp dword ptr [gManual_camera_yaw]
            jmp L0040f026
    L0040f003:
            test cl, 0x10
            je L0040f01c
            fld dword ptr [gManual_camera_yaw]
            fsub dword ptr [gManual_camera_reverse_step]
            fstp dword ptr [gManual_camera_yaw]
            jmp L0040f026
    L0040f01c:
            mov dword ptr [gManual_camera_yaw], 0
    L0040f026:
            mov edx, dword ptr [gCamera]
            test cl, 1
            jne L0040f089
            mov eax, ecx
            mov dword ptr [gManual_camera_vertical], 0
            and eax, 2
            jne L0040f056
            test cl, 4
            jne L0040f056
            mov dword ptr [gManual_camera_dolly], 0
            jmp L0040f0ff
    L0040f056:
            test eax, eax
            je L0040f06c
            fld dword ptr [gManual_camera_dolly]
            fsub dword ptr [gManual_camera_reverse_step]
            fstp dword ptr [gManual_camera_dolly]
    L0040f06c:
            test cl, 4
            je L0040f0ff
            fld dword ptr [gManual_camera_dolly]
            fsub dword ptr [gManual_camera_turn_step]
            fstp dword ptr [gManual_camera_dolly]
            jmp L0040f0ff
    L0040f089:
            mov eax, ecx
            mov dword ptr [gManual_camera_dolly], 0
            and eax, 2
            jne L0040f0ab
            test cl, 4
            jne L0040f0ab
            mov dword ptr [gManual_camera_vertical], 0
            jmp L0040f0ff
    L0040f0ab:
            test eax, eax
            je L0040f0e8
            fld dword ptr [gManual_camera_vertical]
            fsub dword ptr [gManual_camera_reverse_step]
            fstp dword ptr [gManual_camera_vertical]
            mov eax, dword ptr [edi + 8]
            fld dword ptr [edx + 0x54]
            fld dword ptr [eax + 0xb4]
            fsub dword ptr [gManual_camera_min_height]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0040f0e8
            mov dword ptr [gManual_camera_vertical], 0
    L0040f0e8:
            test cl, 4
            je L0040f0ff
            fld dword ptr [gManual_camera_vertical]
            fsub dword ptr [gManual_camera_turn_step]
            fstp dword ptr [gManual_camera_vertical]
    L0040f0ff:
            fld dword ptr [gManual_camera_vertical]
            mov ecx, dword ptr [edx + 0x50]
            mov dword ptr [esp + 0x14], esi
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x28], ecx
            fild qword ptr [esp + 0x14]
            mov eax, dword ptr [edx + 0x54]
            mov dword ptr [esp + 0xc], 0x3e4ccccd
            mov dword ptr [esp + 0x2c], eax
            mov ecx, dword ptr [edx + 0x58]
            fstp dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x30], ecx
            fadd dword ptr [edx + 0x54]
            fstp dword ptr [edx + 0x54]
            mov eax, dword ptr [gAction_replay_manual_camera_target_type]
            cmp eax, 3
            ja L0040f21e
            jmp dword ptr [eax*4 + 0x40f484]
            mov eax, dword ptr [edi + 8]
            lea esi, [edi + 0x4c]
            fld dword ptr [eax + 0x38]
            fsub dword ptr [eax + 0x2c]
            fstp dword ptr [esp + 0xc]
            jmp L0040f222
            mov esi, offset gAction_replay_manual_camera_target_position
            jmp L0040f222
            mov eax, dword ptr [gAction_replay_manual_camera_target_car]
            mov esi, offset gAction_replay_manual_camera_target_position
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [eax + 8]
            add edx, 0x2c
            add eax, 0x14
            push edx
            push eax
            push esi
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0040f222
            mov eax, dword ptr [gAction_replay_manual_camera_target_pedestrian]
            mov esi, offset gAction_replay_manual_camera_target_position
            test byte ptr [eax + 8], 1
            je L0040f222
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [gAction_replay_manual_camera_target_character_actor]
            add edx, 0x2c
            lea ebx, [esp + 0x1c]
            mov ecx, dword ptr [ecx]
            push edx
            push ebx
            push esi
            fld dword ptr [ecx + 0x34]
            fadd dword ptr [ecx + 0x40]
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [eax]
            fld dword ptr [esp + 0x28]
            mov ecx, dword ptr [ecx]
            fld dword ptr [ecx + 0x38]
            fadd dword ptr [ecx + 0x44]
            fxch st(1)
            fmul qword ptr [gHalf_00589428]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [eax]
            fld dword ptr [esp + 0x2c]
            mov eax, dword ptr [edx]
            fld dword ptr [eax + 0x3c]
            fadd dword ptr [eax + 0x48]
            fxch st(1)
            fmul qword ptr [gHalf_00589428]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fxch st(1)
            fxch st(1)
            fmul qword ptr [gHalf_00589428]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x30]
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0040f222
    L0040f21e:
            mov esi, dword ptr [esp + 0x14]
    L0040f222:
            mov ecx, dword ptr [gCamera]
            fld dword ptr [ecx + 0x50]
            _emit 0xd8
        _emit 0x26
            fld dword ptr [gManual_camera_dolly]
            fcomp dword ptr [gFLOAT_00589418]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [ecx + 0x54]
            fsub dword ptr [esi + 4]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x40
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            faddp st(1), st(0)
            fsqrt
            jne L0040f35c
            mov eax, dword ptr [ecx + 0x44]
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x1c], eax
            fld dword ptr [ecx + 0x4c]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld st(1)
            fmul st(0), st(2)
            fld dword ptr [gManual_camera_dolly]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fld st(1)
            fcomp dword ptr [gFLOAT_00589430]
            fstp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L0040f2d3
            fdivr qword ptr [gOne_00589438]
            fld st(0)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [gFLOAT_00589418]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L0040f2e9
    L0040f2d3:
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_00589440]
            fld dword ptr [gFLOAT_00589418]
            fld dword ptr [gFLOAT_00589418]
    L0040f2e9:
            fld st(3)
            fsub dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L0040f304
            fld st(3)
            fsub dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
    L0040f304:
            fld dword ptr [esp + 0x10]
            fchs
            fld st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fstp dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            mov eax, dword ptr [gCamera]
            fxch st(1)
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gCamera]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [gCamera]
    L0040f35c:
            fld dword ptr [gManual_camera_yaw]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x40
            jne L0040f3f4
            fld dword ptr [ecx + 0x50]
            _emit 0xd8
        _emit 0x26
            fstp dword ptr [ecx + 0x50]
            mov eax, dword ptr [gCamera]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [esi + 4]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gCamera]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [esi + 8]
            fstp dword ptr [eax + 0x58]
            fld dword ptr [gManual_camera_yaw]
            fmul dword ptr [esp + 0x14]
            fdiv st(0), st(1)
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            mov ecx, dword ptr [gCamera]
            push eax
            add ecx, 0x2c
            push ecx
            fstp st(0)
            call BrMatrix34PostRotateY
            mov eax, dword ptr [gCamera]
            add esp, 8
            _emit 0xd9
        _emit 0x06
            fadd dword ptr [eax + 0x50]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [gCamera]
            fld dword ptr [esi + 4]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [gCamera]
            fld dword ptr [esi + 8]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [gCamera]
            jmp L0040f3f6
    L0040f3f4:
            fstp st(0)
    L0040f3f6:
            lea edx, [ecx + 0x50]
            mov ecx, esi
            call CollideCameraWithOtherCars
            mov edx, dword ptr [edi + 8]
            mov eax, dword ptr [gCamera]
            push edx
            push 1
            push 0
            lea edx, [eax + 0x50]
            lea ecx, [esp + 0x34]
            call CollideCamera2
            mov eax, dword ptr [gCamera_has_collided]
            test eax, eax
            je L0040f466
            fld dword ptr [esp + 0x28]
            mov ecx, dword ptr [gCamera]
            mov dword ptr [gManual_camera_yaw], 0
            mov dword ptr [gManual_camera_dolly], 0
            mov dword ptr [gManual_camera_vertical], 0
            fstp dword ptr [ecx + 0x50]
            fld dword ptr [esp + 0x2c]
            mov edx, dword ptr [gCamera]
            fstp dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x30]
            mov eax, dword ptr [gCamera]
            fstp dword ptr [eax + 0x58]
    L0040f466:
            mov ecx, dword ptr [gCamera]
            push 0x3f800000
            lea edx, [ecx + 0x2c]
            mov ecx, esi
            call PointCameraAtCar
            pop edi
            pop esi
            pop ebx
            add esp, 0x28
            ret
            mov edi, edi
            _emit 0x55
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x6a
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x74
            _emit 0xf1
            _emit 0x40
            _emit 0x00
            _emit 0x9a
            _emit 0xf1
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
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
