/* Original assembly of CalculateCameraStuff. mainloop.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004940e0
void C2_NAKED C2_HOOK_FASTCALL CalculateCameraStuff(tU32 pCamera_period) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [gPlayer_car_master_actor]
            mov edx, ecx
            add eax, 0x50
            mov ecx, offset gProgram_state+0xac
            mov dword ptr [gOur_pos], eax
            call PositionExternalCamera
            mov ecx, dword ptr [gUniverse_actor]
            mov edx, dword ptr [gCamera]
            push ecx
            push edx
            push offset gCamera_to_world
            call BrActorToActorMatrix34
            mov eax, dword ptr [gUniverse_actor]
            mov ecx, dword ptr [gRearview_camera]
            add esp, 0xc
            push eax
            push ecx
            push offset gRearview_camera_to_world
            call BrActorToActorMatrix34
            mov edx, dword ptr [gCamera_to_world+0x10]
            mov eax, dword ptr [gCamera_to_world+0x1c]
            add esp, 0xc
            push edx
            push eax
            call FastScalarArcTan2
            fld dword ptr [gCamera_to_world+0x28]
            fld dword ptr [gCamera_to_world+0x24]
            fsub dword ptr [gPrev_camera_position]
            fxch st(1)
            fsub dword ptr [gPrev_camera_position+0x4]
            fld dword ptr [gCamera_to_world+0x2c]
            fsub dword ptr [gPrev_camera_position+0x8]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(2)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fld dword ptr [gYon_multiplier]
            fxch st(4)
            fstp dword ptr [gCamera_to_horiz_angle]
            mov ecx, dword ptr [gCamera]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [gYon_multiplier]
            fxch st(1)
            faddp st(2), st(0)
            mov edx, dword ptr [ecx + 0x5c]
            mov eax, dword ptr [edx + 0xc]
            mov dword ptr [esp + 4], eax
            fmul dword ptr [esp + 4]
            fxch st(1)
            fcomp qword ptr [gMatchDouble_0058a338]
            fmul dword ptr [esp + 4]
            fnstsw ax
            test ah, 0x41
            fstp dword ptr [gYon_squared]
            jne L004941db
            call ResetPedNearness
    L004941db:
            mov ecx, dword ptr [gCamera_to_world+0x24]
            mov edx, dword ptr [gCamera_to_world+0x28]
            mov eax, dword ptr [gCamera_to_world+0x2c]
            mov dword ptr [gPrev_camera_position], ecx
            mov dword ptr [gPrev_camera_position+0x4], edx
            mov dword ptr [gPrev_camera_position+0x8], eax
            add esp, 8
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
            nop
            nop
            nop
            nop
            nop
    }
}
