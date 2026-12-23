/* Original assembly of InitialiseExternalCamera. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00413580
void C2_NAKED C2_HOOK_FASTCALL InitialiseExternalCamera(void) {
    __asm {
            mov eax, dword ptr [gProgram_state+0x28]
            mov ecx, dword ptr [gCar_to_view]
            sub esp, 8
            test eax, eax
            jne L00413597
            mov ecx, offset gProgram_state+0xac
    L00413597:
            mov eax, dword ptr [ecx + 0x50]
            fld dword ptr [gFLOAT_00589418]
            mov dword ptr [gCamera_height], eax
            mov edx, dword ptr [ecx + 0x70]
            fstp dword ptr [gView_direction+0x4]
            mov dword ptr [gView_direction], edx
            fld dword ptr [ecx + 0x78]
            fld dword ptr [gView_direction]
            fmul dword ptr [gView_direction]
            fld st(1)
            fmul st(0), st(2)
            mov dword ptr [gMatchData_006792fc], 0x3f800000
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gFLOAT_00589430]
            fnstsw ax
            test ah, 0x41
            jne L00413610
            fdivr qword ptr [gOne_00589438]
            mov dword ptr [gView_direction+0x4], 0
            fld st(0)
            fmul dword ptr [gView_direction]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [gView_direction]
            fstp dword ptr [gView_direction+0x8]
            fstp st(0)
            jmp L00413632
    L00413610:
            fstp st(0)
            fstp st(0)
            mov dword ptr [gView_direction], 0x3f800000
            mov dword ptr [gView_direction+0x4], 0
            mov dword ptr [gView_direction+0x8], 0
    L00413632:
            mov eax, dword ptr [ecx + 0x10]
            fld dword ptr [eax + 0x48]
            fld dword ptr [eax + 0x4c]
            fld dword ptr [eax + 0x44]
            fxch st(2)
            fmul dword ptr [gView_direction+0x4]
            fxch st(1)
            fmul dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul dword ptr [gView_direction]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fchs
            fcomp dword ptr [gFLOAT_00589418]
            fnstsw ax
            test ah, 1
            je L00413674
            mov eax, 1
            jmp L00413676
    L00413674:
            xor eax, eax
    L00413676:
            mov dword ptr [gCamera_sign], eax
            test eax, eax
            mov ax, word ptr [gCamera_yaw]
            je L0041368a
            neg ax
            jmp L00413693
    L0041368a:
            mov word ptr [esp + 4], ax
            mov eax, dword ptr [esp + 4]
    L00413693:
            and eax, 0xffff
            mov ecx, dword ptr [gCountdown]
            mov dword ptr [esp + 4], eax
            mov dword ptr [gCamera_frozen], 0
            fild dword ptr [esp + 4]
            fld dword ptr [gView_direction+0x8]
            fld dword ptr [gView_direction+0x8]
            fxch st(2)
            fmul qword ptr [gBrAngleToRadiansScale]
            test ecx, ecx
            mov dword ptr [gCamera_mode], 0xfffffffe
            mov dword ptr [gMin_camera_car_distance], 0x3f19999a
            fld st(0)
            fld st(1)
            fxch st(1)
            fcos
            fxch st(1)
            fsin
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 4]
            fmul dword ptr [gView_direction]
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(4)
            fmul dword ptr [esp + 4]
            fxch st(4)
            fmul dword ptr [gView_direction]
            fxch st(1)
            faddp st(3), st(0)
            fxch st(2)
            fstp dword ptr [esp + 4]
            mov edx, dword ptr [esp + 4]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [gView_direction+0x8]
            mov dword ptr [gView_direction], edx
            fstp st(0)
            je L0041376c
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00413755
            mov eax, dword ptr [gCurrent_net_game]
            mov edx, dword ptr [eax + 0x5c]
            test edx, edx
            je L0041376c
    L00413755:
            cmp ecx, 4
            jle L0041376c
            fld dword ptr [gCamera_height]
            fsub dword ptr [gManual_camera_min_height]
            fstp dword ptr [gCamera_height]
    L0041376c:
            add esp, 8
            ret
    }
}
