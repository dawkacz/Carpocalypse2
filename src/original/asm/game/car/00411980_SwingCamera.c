/* Original assembly of SwingCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00411980
void C2_NAKED C2_HOOK_FASTCALL SwingCamera(br_matrix34* pM1, br_matrix34* pM2, br_vector3* pVn, br_vector3* pOmega, float pSpeed, float pSpeedo_speed, tU32 pTime_difference, tCar_spec* pCar) {
    __asm {
            sub esp, 0x10
            push ebx
            push ebp
            push esi
            push edi
            mov di, word ptr [gCamera_yaw]
            xor eax, eax
            cmp word ptr [gOld_yaw__car], di
            mov ebp, ecx
            _emit 0x8b
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            setne al
            cmp ecx, 0x1f4
            mov dword ptr [esp + 0x1c], eax
            jle L004119b7
            or ecx, 0xffffffff
            _emit 0x89
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L004119b7:
            test ecx, ecx
            jl L004119c5
            add ecx, dword ptr [esp + 0x34]
            _emit 0x89
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L004119c5:
            mov esi, dword ptr [esp + 0x24]
            fld dword ptr [ebp + 0x20]
            fld dword ptr [esi + 8]
            fld dword ptr [ebp + 0x1c]
            fld dword ptr [ebp + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [esi + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(2)
            faddp st(3), st(0)
            _emit 0xd9
        _emit 0x05
        _emit 0x38
        _emit 0x93
        _emit 0x67
        _emit 0x00
            fxch st(1)
            fmul dword ptr [gMatchData_0067933c]
            fxch st(3)
            fchs
            fxch st(2)
            fmul dword ptr [gMatchData_00679340]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fcomp dword ptr [gFLOAT_00589418]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fnstsw ax
            test ah, 1
            je L00411a2e
            mov eax, 1
            jmp L00411a30
    L00411a2e:
            xor eax, eax
    L00411a30:
            mov ebx, dword ptr [gCamera_sign]
            cmp eax, ebx
            je L00411be3
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411a9e
            test ecx, ecx
            jge L00411a9e
            xor ecx, ecx
            test ebx, ebx
            sete cl
            mov ebx, ecx
            cmp di, 0x7ff8
            mov dword ptr [gCamera_sign], ebx
            jbe L00411a78
            mov dx, di
            sub dx, 0x7ff8
            mov dword ptr [esp + 0x24], edx
            mov ax, word ptr [esp + 0x24]
            jmp L00411a7b
    L00411a78:
            mov ax, di
    L00411a7b:
            cmp ax, 0x1ffe
            jbe L00411bef
            cmp ax, 0x5ffa
            jae L00411bef
            neg di
            mov word ptr [gCamera_yaw], di
            jmp L00411bef
    L00411a9e:
            mov eax, dword ptr [gAction_replay_camera_mode]
            test eax, eax
            jne L00411aaf
            test ebx, ebx
            je L00411bbe
    L00411aaf:
            test ecx, ecx
            jge L00411abb
            xor ecx, ecx
            _emit 0x89
        _emit 0x0d
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L00411abb:
            cmp ecx, 0x1f4
            jge L00411ad8
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411bbe
    L00411ad8:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gFLOAT_00589418]
            _emit 0xc7
        _emit 0x05
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0xf4
        _emit 0x01
        _emit 0x00
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00411afb
            fld qword ptr [gSwing_forward_speed_threshold]
            jmp L00411b01
    L00411afb:
            fld qword ptr [gSwing_reverse_speed_threshold]
    L00411b01:
            fld dword ptr [esp + 0x30]
            fabs
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L00411bbe
            mov eax, dword ptr [gCar_flying]
            test eax, eax
            jne L00411bbe
            xor eax, eax
            test ebx, ebx
            sete al
            mov ebx, eax
            mov eax, dword ptr [gUNK_006792f8]
            test eax, eax
            mov dword ptr [gCamera_sign], ebx
            je L00411b43
            fld qword ptr [gSwing_fast_acceleration]
            jmp L00411b49
    L00411b43:
            fld qword ptr [gSwing_slow_acceleration]
    L00411b49:
            fmul qword ptr [gSwing_reverse_acceleration_time]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            cmp di, 0x7ff8
            mov word ptr [gUNK_006792f4], ax
            jbe L00411b7a
            mov cx, di
            sub cx, 0x7ff8
            mov dword ptr [esp + 0x24], ecx
            mov ax, word ptr [esp + 0x24]
            jmp L00411b7d
    L00411b7a:
            mov ax, di
    L00411b7d:
            mov dx, di
            add dx, 0x3ffc
            cmp dx, 0x7ff8
            jbe L00411b9f
            mov ax, 0x7ff8
            sub ax, di
            mov di, ax
            mov word ptr [gCamera_yaw], di
            jmp L00411bef
    L00411b9f:
            cmp ax, 0x1ffe
            jbe L00411bef
            cmp ax, 0x5ffa
            jae L00411bef
            mov cx, 0x7ff8
            sub cx, di
            mov di, cx
            mov word ptr [gCamera_yaw], di
            jmp L00411bef
    L00411bbe:
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [esi + 4]
            fchs
            fstp dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esi + 8]
            mov di, word ptr [gCamera_yaw]
            mov ebx, dword ptr [gCamera_sign]
            jmp L00411bef
    L00411be3:
            fstp st(0)
            _emit 0xc7
        _emit 0x05
        _emit 0x3c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0xff
        _emit 0xff
        _emit 0xff
        _emit 0xff
    L00411bef:
            mov edx, dword ptr [esi]
            _emit 0x89
        _emit 0x15
        _emit 0x38
        _emit 0x93
        _emit 0x67
        _emit 0x00
            mov eax, dword ptr [esi + 4]
            mov dword ptr [gMatchData_0067933c], eax
            mov ecx, dword ptr [esi + 8]
            test ebx, ebx
            mov dword ptr [gMatchData_00679340], ecx
            je L00411c14
            mov ax, di
            neg ax
            jmp L00411c1d
    L00411c14:
            mov word ptr [esp + 0x24], di
            mov eax, dword ptr [esp + 0x24]
    L00411c1d:
            mov ecx, dword ptr [gCar_flying]
            test ecx, ecx
            jne L00411c9a
            and eax, 0xffff
            mov dword ptr [esp + 0x24], eax
            fild dword ptr [esp + 0x24]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 8]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(4)
            fmul dword ptr [esp + 0x30]
            fxch st(4)
            _emit 0xd8
        _emit 0x0e
            fxch st(3)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fsubp st(3), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fxch st(1)
            fstp dword ptr [esi + 8]
            mov di, word ptr [gCamera_yaw]
            fstp st(0)
    L00411c9a:
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gView_direction]
            fxch st(1)
            fmul dword ptr [gView_direction+0x8]
            fld dword ptr [esi + 8]
            fxch st(2)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [gView_direction+0x8]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fcomp qword ptr [gHalf_00589428]
            fxch st(1)
            fmul dword ptr [gView_direction]
            fnstsw ax
            fsubp st(1), st(0)
            test ah, 1
            fstp dword ptr [esp + 0x30]
            je L00411cec
            test di, di
            jne L00411cec
            mov dword ptr [gUNK_006792f8], 1
    L00411cec:
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x34]
            fld dword ptr [ebp + 0x10]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fld dword ptr [ebp + 4]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [ebp + 0x1c]
            fxch st(1)
            _emit 0xd8
        _emit 0x08
            fxch st(1)
            faddp st(2), st(0)
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], 0
            faddp st(1), st(0)
            fild qword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fabs
            fst dword ptr [esp + 0x28]
            fsub dword ptr [gSwing_negative_min_angular_speed]
            fxch st(1)
            fmulp st(1), st(0)
            fmul dword ptr [gSwing_milliseconds_to_seconds]
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            mov bx, word ptr [gUNK_006792f4]
            xor ebp, ebp
            cmp bx, bp
            mov edi, eax
            jne L00411d8c
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411d8c
            fld dword ptr [esp + 0x30]
            fabs
            fst dword ptr [esp + 0x14]
            _emit 0xe8
        _emit 0x48
        _emit 0x46
        _emit 0x16
        _emit 0x00
            fmul qword ptr [gRadiansToAngle_00589448]
            call _ftol
            cmp ax, di
            jb L00411fa0
    L00411d8c:
            cmp dword ptr [gCar_flying], ebp
            jne L00411fa0
            cmp dword ptr [esp + 0x1c], ebp
            jne L00411fa0
            cmp bx, bp
            jne L00411dd4
            cmp dword ptr [gUNK_006792f8], ebp
            je L00411db7
            fld qword ptr [gSwing_fast_acceleration]
            jmp L00411dbd
    L00411db7:
            fld qword ptr [gSwing_slow_acceleration]
    L00411dbd:
            fmul qword ptr [gSwing_initial_acceleration_time]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            mov word ptr [gUNK_006792f4], ax
    L00411dd4:
            mov eax, dword ptr [gUNK_006792f4]
            mov ecx, dword ptr [esp + 0x34]
            and eax, 0xffff
            imul ecx, eax
            mov eax, 0x51eb851f
            mul ecx
            shr edx, 5
            cmp dx, di
            jae L00411df6
            mov edx, edi
    L00411df6:
            fld dword ptr [esp + 0x24]
            mov ecx, edx
            and ecx, 0xffff
            mov dword ptr [esp + 0x1c], ecx
            fild dword ptr [esp + 0x1c]
            fmul qword ptr [gBrAngleToRadiansScale]
            fxch st(1)
            fxch st(1)
            fcos
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L00411fa0
            fld dword ptr [esp + 0x24]
            fcomp qword ptr [gSwing_turn_dot_threshold]
            fnstsw ax
            test ah, 1
            je L00411e62
            fld dword ptr [esp + 0x28]
            fcomp qword ptr [gSwing_turn_speed_threshold]
            fnstsw ax
            test ah, 0x41
            jne L00411e62
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x30]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411e62
            neg edx
    L00411e62:
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 0x41
            jne L00411ec8
            and edx, 0xffff
            mov dword ptr [esp + 0x24], edx
            fild dword ptr [esp + 0x24]
            fld dword ptr [gView_direction+0x8]
            fld dword ptr [gView_direction]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fcos
            fxch st(1)
            fsin
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [gView_direction]
            fld dword ptr [gView_direction+0x8]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            fsubp st(1), st(0)
            fstp dword ptr [esi + 8]
            fxch st(1)
            jmp L00411f17
    L00411ec8:
            and edx, 0xffff
            mov dword ptr [esp + 0x24], edx
            fild dword ptr [esp + 0x24]
            fld dword ptr [gView_direction]
            fld dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            fld st(0)
            fcos
            fxch st(1)
            fsin
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(2)
            fsubp st(3), st(0)
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fld dword ptr [gView_direction+0x8]
            fld dword ptr [gView_direction]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fstp dword ptr [esi + 8]
    L00411f17:
            mov esi, dword ptr [gUNK_006792f8]
            fstp st(0)
            cmp esi, ebp
            fstp st(0)
            je L00411f2d
            fld qword ptr [gSwing_fast_acceleration]
            jmp L00411f33
    L00411f2d:
            fld qword ptr [gSwing_slow_acceleration]
    L00411f33:
            fild dword ptr [esp + 0x34]
            fmul st(0), st(1)
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            add word ptr [gUNK_006792f4], ax
            cmp esi, ebp
            fstp st(0)
            je L00411f59
            fld qword ptr [gSwing_fast_max_degrees]
            jmp L00411f5f
    L00411f59:
            fld qword ptr [gSwing_slow_max_degrees]
    L00411f5f:
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            cmp word ptr [gUNK_006792f4], ax
            jbe L00411fb3
            cmp esi, ebp
            je L00411f7f
            fld qword ptr [gSwing_fast_max_degrees]
            jmp L00411f85
    L00411f7f:
            fld qword ptr [gSwing_slow_max_degrees]
    L00411f85:
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            mov word ptr [gUNK_006792f4], ax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x18
    L00411fa0:
            mov word ptr [gUNK_006792f4], bp
            mov dword ptr [gCamera_mode], ebp
            mov dword ptr [gUNK_006792f8], ebp
    L00411fb3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x18
            nop
            nop
            nop
    }
}
