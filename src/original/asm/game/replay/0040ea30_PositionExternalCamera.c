/* Original assembly of PositionExternalCamera. replay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040ea30
void C2_NAKED C2_HOOK_FASTCALL PositionExternalCamera(tCar_spec* pCar_spec, tU32 pTime) {
    __asm {
            sub esp, 0x104
            mov eax, dword ptr [gCamera]
            push ebp
            push esi
            push edi
            mov edi, dword ptr [eax + 0x5c]
            mov dword ptr [esp + 0xc], ecx
            mov ebp, edx
            mov dword ptr [esp + 0xc], edi
            lea esi, [edi + 8]
            mov ecx, esi
            call TestForNan
            test eax, eax
            je L0040ea61
            _emit 0xdb
        _emit 0x05
        _emit 0x1c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            _emit 0xd9
        _emit 0x1e
    L0040ea61:
            _emit 0xd9
        _emit 0x06
            call _ftol
            mov esi, dword ptr [gAction_replay_camera_mode]
            _emit 0xa3
        _emit 0x1c
        _emit 0x93
        _emit 0x67
        _emit 0x00
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L0040ea8a
            mov cl, byte ptr [esi + gCamera_type_allowed_replay]
            test cl, cl
            je L0040eabd
            test eax, eax
            jne L0040ea94
    L0040ea8a:
            mov al, byte ptr [esi + gCamera_type_allowed_gameplay]
            test al, al
            je L0040eabd
    L0040ea94:
            cmp esi, 9
            jge L0040eabd
            cmp esi, 6
            jne L0040eaa7
            call OKToViewDrones
            test eax, eax
            je L0040eabd
    L0040eaa7:
            cmp esi, 5
            jne L0040eb6d
            mov eax, dword ptr [gPed_count]
            test eax, eax
            jne L0040eb6d
    L0040eabd:
            mov ecx, 8
            call KeyIsDown
            mov ecx, dword ptr [gAction_replay_camera_mode]
            test eax, eax
            je L0040eae8
            dec ecx
            cmp ecx, 9
            mov dword ptr [gAction_replay_camera_mode], ecx
            jge L0040eae1
            test ecx, ecx
            jge L0040eafc
    L0040eae1:
            mov ecx, 8
            jmp L0040eaf6
    L0040eae8:
            inc ecx
            cmp ecx, 9
            mov dword ptr [gAction_replay_camera_mode], ecx
            jl L0040eafc
            xor ecx, ecx
    L0040eaf6:
            mov dword ptr [gAction_replay_camera_mode], ecx
    L0040eafc:
            mov eax, dword ptr [gPed_676914]
            mov esi, ecx
            test eax, eax
            je L0040eb15
            mov dl, byte ptr [esi + gCamera_type_allowed_replay]
            test dl, dl
            je L0040eb46
            test eax, eax
            jne L0040eb1f
    L0040eb15:
            mov al, byte ptr [esi + gCamera_type_allowed_gameplay]
            test al, al
            je L0040eb46
    L0040eb1f:
            cmp esi, 9
            jge L0040eb46
            cmp esi, 6
            jne L0040eb38
            call OKToViewDrones
            test eax, eax
            je L0040eb46
            mov ecx, dword ptr [gAction_replay_camera_mode]
    L0040eb38:
            cmp esi, 5
            jne L0040eb51
            mov eax, dword ptr [gPed_count]
            test eax, eax
            jne L0040eb51
    L0040eb46:
            call ChangeCameraType
            mov ecx, dword ptr [gAction_replay_camera_mode]
    L0040eb51:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L0040eb62
            mov dword ptr [gAR_camera_type], ecx
            jmp L0040eb68
    L0040eb62:
            mov dword ptr [gCamera_type], ecx
    L0040eb68:
            call SetCameraType
    L0040eb6d:
            mov eax, dword ptr [gNet_mode]
            xor ecx, ecx
            cmp eax, ecx
            je L0040ed42
            mov edx, dword ptr [gCurrent_net_game]
            mov eax, dword ptr [edx + 0x74]
            cmp eax, 4
            je L0040eb92
            cmp eax, ecx
            jne L0040ed42
    L0040eb92:
            cmp dword ptr [gRace_finished], ecx
            jne L0040ebab
            _emit 0x89
        _emit 0x0d
        _emit 0x98
        _emit 0x92
        _emit 0x67
        _emit 0x00
            mov dword ptr [gOpponent_viewing_mode], ecx
            jmp L0040ed42
    L0040ebab:
            _emit 0x39
        _emit 0x0d
        _emit 0x98
        _emit 0x92
        _emit 0x67
        _emit 0x00
            jne L0040ebc2
            call GetRaceTime
            _emit 0xa3
        _emit 0x98
        _emit 0x92
        _emit 0x67
        _emit 0x00
            jmp L0040ed42
    L0040ebc2:
            call GetRaceTime
            _emit 0x8b
        _emit 0x0d
        _emit 0x98
        _emit 0x92
        _emit 0x67
        _emit 0x00
            add ecx, 0x2710
            cmp ecx, eax
            ja L0040ed42
            mov eax, dword ptr [gOpponent_viewing_mode]
            mov esi, 0xfffffffe
            test eax, eax
            jne L0040ebfe
            mov dword ptr [gOpponent_viewing_mode], 1
            mov dword ptr [gNet_player_to_view_index], esi
            call ViewNetPlayer
    L0040ebfe:
            mov edx, dword ptr [gNet_player_to_view_index]
            mov eax, dword ptr [gNumber_of_net_players]
            cmp edx, eax
            jl L0040ec18
            mov dword ptr [gNet_player_to_view_index], esi
            call ViewNetPlayer
    L0040ec18:
            mov eax, dword ptr [gNet_player_to_view_index]
            test eax, eax
            jge L0040ec39
            call GetRaceLeader
            cmp eax, dword ptr [gCar_to_view]
            je L0040ec39
            mov dword ptr [gNet_player_to_view_index], esi
            call ViewNetPlayer
    L0040ec39:
            call GetRaceTime
            _emit 0x8b
        _emit 0x0d
        _emit 0x20
        _emit 0x93
        _emit 0x67
        _emit 0x00
            add ecx, 0x3e8
            cmp ecx, eax
            jb L0040ec5f
            call GetRaceTime
            _emit 0x39
        _emit 0x05
        _emit 0x20
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jbe L0040ed42
    L0040ec5f:
            cmp dword ptr [gRace_over_reason], -1
            jne L0040ed42
            mov ecx, 0xd9
            call GetMiscString
            mov edi, eax
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x10]
            repne scasb
            not ecx
            sub edi, ecx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            lea edx, [esp + 0x10]
            shr ecx, 2
            rep movsd
            mov ecx, eax
            xor eax, eax
            and ecx, 3
            rep movsb
            mov edi, 0x58f640
            or ecx, 0xffffffff
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov eax, dword ptr [gNet_player_to_view_index]
            mov ecx, edx
            and ecx, 3
            test eax, eax
            rep movsb
            jge L0040ece2
            mov ecx, 0xda
            call GetMiscString
            lea edx, [esp + 0x10]
            mov edi, eax
            jmp L0040ecf7
    L0040ece2:
            lea ecx, [eax + eax*2]
            lea edx, [esp + 0x10]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edi, [ecx*4 + gNet_players+0x28]
    L0040ecf7:
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            sub edi, ecx
            mov esi, edi
            mov edi, edx
            mov edx, ecx
            or ecx, 0xffffffff
            repne scasb
            mov ecx, edx
            dec edi
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            call GetRaceTime
            _emit 0xa3
        _emit 0x20
        _emit 0x93
        _emit 0x67
        _emit 0x00
            lea eax, [esp + 0x10]
            push eax
            push -4
            push 0x1f4
            xor edx, edx
            mov ecx, 6
            call NewTextHeadupSlot
            mov edi, dword ptr [esp + 0xc]
    L0040ed42:
            mov eax, dword ptr [gProgram_state+0x4c]
            test eax, eax
            jne L0040ef60
            mov eax, dword ptr [gOpponent_viewing_mode]
            test eax, eax
            je L0040ed66
            mov eax, dword ptr [gPed_676914]
            mov esi, offset gProgram_state+0xac
            test eax, eax
            jne L0040ed6c
    L0040ed66:
            mov esi, dword ptr [gCar_to_view]
    L0040ed6c:
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [ecx + 0x50]
            fcomp dword ptr [gMatchFloat_005893f8]
            fnstsw ax
            test ah, 0x41
            je L0040ef60
            mov edx, dword ptr [gAction_replay_camera_mode]
            _emit 0xa1
        _emit 0x2c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            cmp eax, edx
            je L0040eda7
            fld dword ptr [gCamera_angle]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            mov word ptr [edi + 6], ax
    L0040eda7:
            mov eax, dword ptr [gCamera_hither]
            mov dword ptr [edi + 8], eax
            mov eax, dword ptr [gAction_replay_camera_mode]
            cmp eax, 8
            ja L0040ef54
            jmp dword ptr [eax*4 + 0x40ef6c]
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0x4a4]
            add ecx, 0x74
            push ebp
            lea edx, [esi + 0x70]
            push ecx
            mov ecx, dword ptr [esi + 0x7c]
            push edx
            push eax
            lea edx, [esi + 0x4c]
            push ecx
            push edx
            mov edx, dword ptr [esi + 0x10]
            mov ecx, esi
            add edx, 0x2c
            call GeneralisedPositionExternalCamera
            jmp L0040ef54
            mov ecx, esi
            call CheckDisablePlingMaterials
            mov eax, dword ptr [gCamera]
            mov edi, dword ptr [eax + 0x5c]
            mov ax, word ptr [gPanning_camera_angle]
            test ax, ax
            jne L0040ee3a
            fld dword ptr [gCamera_angle]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0xc], eax
            fild dword ptr [esp + 0xc]
            fmul qword ptr [gMatchDouble_00589408]
            call _ftol
            mov word ptr [gPanning_camera_angle], ax
    L0040ee3a:
            mov edx, ebp
            mov ecx, esi
            mov word ptr [edi + 6], ax
            call IncidentCam
            test eax, eax
            jne L0040ef54
            _emit 0x8b
        _emit 0x0d
        _emit 0x2c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [gAction_replay_camera_mode]
            cmp ecx, eax
            jmp L0040eeb4
            mov ecx, esi
            call CheckDisablePlingMaterials
            mov edx, dword ptr [gCamera]
            mov ax, word ptr [gPanning_camera_angle]
            test ax, ax
            mov edi, dword ptr [edx + 0x5c]
            jne L0040eea8
            fld dword ptr [gCamera_angle]
            fmul qword ptr [gDegreesToAngle_00589400]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0xc], eax
            fild dword ptr [esp + 0xc]
            fmul qword ptr [gMatchDouble_00589408]
            call _ftol
            mov word ptr [gPanning_camera_angle], ax
    L0040eea8:
            mov word ptr [edi + 6], ax
            _emit 0xa1
        _emit 0x2c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            cmp eax, 1
    L0040eeb4:
            je L0040eebd
            mov ecx, esi
            call SetUpPanningCamera
    L0040eebd:
            mov edx, ebp
            mov ecx, esi
            call PanningExternalCamera
            call EnablePlingMaterials
            jmp L0040ef54
            mov edx, ebp
            mov ecx, esi
            call FrozenCamera
            jmp L0040ef54
            call GetTestPed
            mov esi, eax
            test esi, esi
            jne L0040eeed
            call ChangeCameraType
            jmp L0040ef54
    L0040eeed:
            mov ecx, esi
            call GetCharacterMatrixPtr
            add esi, 0xc0
            lea ecx, [eax + 0x24]
            push ebp
            push offset gZero_v__car
            push esi
            push 0
            push 0
            push ecx
            mov edx, eax
            xor ecx, ecx
            call GeneralisedPositionExternalCamera
            jmp L0040ef54
            call OKToViewDrones
            test eax, eax
            je L0040ef54
            call GetCurrentViewDroneMat
            mov esi, eax
            push ebp
            push offset gZero_v__car
            call GetCurrentViewDroneDirection
            lea edx, [esi + 0x24]
            xor ecx, ecx
            push eax
            push 0
            push 0
            push edx
            mov edx, esi
            call GeneralisedPositionExternalCamera
            jmp L0040ef54
            mov eax, dword ptr [gCamera_cockpit_hither]
            mov edx, ebp
            mov ecx, esi
            mov dword ptr [edi + 8], eax
            call PositionCarMountedCamera
    L0040ef54:
            mov ecx, dword ptr [gAction_replay_camera_mode]
            _emit 0x89
        _emit 0x0d
        _emit 0x2c
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L0040ef60:
            pop edi
            pop esi
            pop ebp
            add esp, 0x104
            ret
            mov edi, edi
            _emit 0xc4
            _emit 0xed
            _emit 0x40
            _emit 0x00
            _emit 0x5e
            _emit 0xee
            _emit 0x40
            _emit 0x00
            _emit 0xf1
            _emit 0xed
            _emit 0x40
            _emit 0x00
            _emit 0xd0
            _emit 0xee
            _emit 0x40
            _emit 0x00
            _emit 0xc4
            _emit 0xed
            _emit 0x40
            _emit 0x00
            _emit 0xdb
            _emit 0xee
            _emit 0x40
            _emit 0x00
            _emit 0x14
            _emit 0xef
            _emit 0x40
            _emit 0x00
            _emit 0xc4
            _emit 0xed
            _emit 0x40
            _emit 0x00
            _emit 0x43
            _emit 0xef
            _emit 0x40
            _emit 0x00
    }
}
