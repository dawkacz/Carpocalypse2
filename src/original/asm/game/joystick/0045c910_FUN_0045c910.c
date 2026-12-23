/* Original assembly of FUN_0045c910. joystick.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045c910
void C2_NAKED C2_HOOK_FASTCALL FUN_0045c910(tCar_spec* pCar, const br_vector3* pPosition, br_vector3* pForce, float pMagnitude) {
    __asm {
            fld dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fcomp dword ptr [gForce_feedback_upper_limit]
            sub esp, 0xc
            push esi
            push edi
            fnstsw ax
            mov esi, edx
            test ah, 0x41
            jne L0045c934
            fstp st(0)
            fld dword ptr [gForce_feedback_upper_limit]
    L0045c934:
            fcom dword ptr [Force_feedback_lower_limit]
            fnstsw ax
            test ah, 1
            je L0045c949
            fstp st(0)
            fld dword ptr [Force_feedback_lower_limit]
    L0045c949:
            fld dword ptr [gForce_feedback_upper_limit]
            fdivr qword ptr [gJoystick_collision_force_scale]
            fxch st(1)
            fmulp st(1), st(0)
            call _ftol
            _emit 0xd9
        _emit 0x06
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov edi, eax
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gJoystick_collision_force_min_length]
            fnstsw ax
            test ah, 0x41
            jne L0045c9b1
            fdivr qword ptr [gJoystick_collision_force_one]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmulp st(5), st(0)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            fstp st(0)
            jmp L0045c9cf
    L0045c9b1:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gJoystick_collision_force_one_f]
            mov dword ptr [esp + 0xc], 0
            mov dword ptr [esp + 0x10], 0
    L0045c9cf:
            fld dword ptr [gJoystick_collision_force_zero_f]
            fxch st(1)
            fadd st(0), st(1)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gJoystick_collision_force_one_f]
            fxch st(1)
            fcomp dword ptr [gJoystick_collision_force_zero_f]
            fsubr st(0), st(1)
            fnstsw ax
            fstp dword ptr [esp + 0x1c]
            test ah, 0x41
            fstp st(0)
            jne L0045c9fe
            xor esi, esi
            jmp L0045ca03
    L0045c9fe:
            mov esi, 1
    L0045ca03:
            fld dword ptr [esp + 0x1c]
            call _CIacos
            fmul qword ptr [gJoystick_collision_force_radians_to_degrees]
            call _ftol
            cmp eax, 0x2d
            jge L0045ca25
            mov ecx, 0x5a
            sub ecx, eax
            mov eax, ecx
    L0045ca25:
            cmp eax, 0x87
            jle L0045ca35
            mov edx, 0x10e
            sub edx, eax
            mov eax, edx
    L0045ca35:
            test esi, esi
            je L0045ca42
            mov ecx, 0x168
            sub ecx, eax
            mov eax, ecx
    L0045ca42:
            lea eax, [eax + eax*4]
            mov ecx, edi
            lea edx, [eax + eax*4]
            shl edx, 2
            call SetJoystickFFBCollisionForce
            pop edi
            pop esi
            add esp, 0xc
            ret 8
    }
}
