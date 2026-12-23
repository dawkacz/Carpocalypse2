/* Original assembly of PollActionReplayControls. replay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e69b0
void C2_NAKED C2_HOOK_FASTCALL PollActionReplayControls(tU32 *pFrame_period, tU32* pAverage_frame_period) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            call EdgeTriggerModeOff
            call PDGetTotalTime
            mov dword ptr [esp + 0x14], eax
            call ARGetReplayRate
            fstp dword ptr [esp + 0x10]
            mov ebx, dword ptr [gKey_down]
            call PDAnyKeyDown
            cmp ebx, -1
            mov dword ptr [gKey_down], eax
            je L004e69f0
            cmp ebx, 4
            jne L004e6a77
    L004e69f0:
            mov ecx, 0x3a
            call KeyIsDown
            test eax, eax
            je L004e6a72
            call DRS3StopAllOutletSoundsExceptCDA
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004e6a1f
            mov ebp, 1
            mov ecx, ebp
            call RenderAFrame
            mov ecx, ebp
            call RenderAFrame
    L004e6a1f:
            push esi
            push edi
            push offset PostProcess
            push offset PreProcess
            push offset DoZappyActionReplayHeadups
            push offset AfterActionReplay
            mov edx, offset TurnOffActionReplay
            mov ecx, offset TurnOnActionReplay
            call ARToggleReplay
            test eax, eax
            jne L004e6fd9
            mov ecx, 0x25
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L004e6a72:
            mov eax, dword ptr [gKey_down]
    L004e6a77:
            cmp eax, -1
            mov ebp, 1
            je L004e6a8e
            xor edi, edi
            mov dword ptr [gMouse_in_use], edi
            jmp L004e6b39
    L004e6a8e:
            cmp ebx, -1
            je L004e6aab
            cmp ebx, 4
            je L004e6aab
            cmp ebx, 0x55
            je L004e6aab
            cmp ebx, 0x57
            je L004e6aab
            cmp ebx, 0x4c
            jne L004e6b31
    L004e6aab:
            call EitherMouseButtonDown
            test eax, eax
            je L004e6b2c
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x1c]
            call GetMousePosition
            mov eax, dword ptr [gReal_graf_data_index]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
            xor edi, edi
            lea eax, [eax + eax*8]
            xor esi, esi
            shl eax, 4
            add eax, offset gMatchData_0065fc24
    L004e6add:
            cmp ecx, dword ptr [eax - 4]
            jl L004e6af0
            cmp edx, dword ptr [eax]
            jl L004e6af0
            cmp ecx, dword ptr [eax + 4]
            jge L004e6af0
            cmp edx, dword ptr [eax + 8]
            jl L004e6b00
    L004e6af0:
            inc esi
            add eax, 0x10
            cmp esi, 9
            jl L004e6add
            mov eax, dword ptr [gKey_down]
            jmp L004e6b0c
    L004e6b00:
            mov eax, dword ptr [esi*4 + gMatchData_0065fbf8]
            mov dword ptr [gKey_down], eax
    L004e6b0c:
            cmp esi, 9
            jne L004e6b24
            cmp dword ptr [gMatchData_006a23cc], edi
            jne L004e6b24
            push edi
            call PickActionReplayManualCameraTarget
            mov eax, dword ptr [gKey_down]
    L004e6b24:
            mov dword ptr [gMatchData_006a23cc], ebp
            jmp L004e6b39
    L004e6b2c:
            mov eax, dword ptr [gKey_down]
    L004e6b31:
            xor edi, edi
            mov dword ptr [gMatchData_006a23cc], edi
    L004e6b39:
            cmp eax, 0x4b
            jne L004e6b54
            cmp ebx, -1
            je L004e6b48
            cmp ebx, 4
            jne L004e6b54
    L004e6b48:
            call MovieRecordButtonPressed
            mov eax, dword ptr [gKey_down]
            jmp L004e6b7f
    L004e6b54:
            cmp eax, 0x4c
            jne L004e6b79
            cmp ebx, eax
            mov dword ptr [gReplay_show_controls], ebp
            je L004e6b7f
            call ChangeCameraType
            call PDGetTotalTime
            mov dword ptr [gUnk_006a23c8], eax
            mov eax, dword ptr [gKey_down]
            jmp L004e6b7f
    L004e6b79:
            mov dword ptr [gReplay_show_controls], edi
    L004e6b7f:
            cmp eax, 0x56
            je L004e6b89
            cmp eax, 0x6a
            jne L004e6b93
    L004e6b89:
            cmp ebx, -1
            je L004e6bcc
            cmp ebx, 4
            je L004e6bcc
    L004e6b93:
            cmp eax, 0x51
            je L004e6b9d
            cmp eax, 0x32
            jne L004e6be2
    L004e6b9d:
            cmp ebx, -1
            je L004e6ba7
            cmp ebx, 4
            jne L004e6be2
    L004e6ba7:
            call ARGetReplayDirection
            neg eax
            mov dword ptr [esp + 0x20], eax
            push ecx
            fild dword ptr [esp + 0x24]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call ARSetReplayDirection
            call ARReplayPauseState
            test eax, eax
            je L004e6bdd
            xor ecx, ecx
            jmp L004e6bd8
    L004e6bcc:
            call ARReplayPauseState
            mov ecx, eax
            neg ecx
            sbb ecx, ecx
            inc ecx
    L004e6bd8:
            call ARSetPause
    L004e6bdd:
            mov eax, dword ptr [gKey_down]
    L004e6be2:
            cmp eax, 0x52
            jne L004e6c10
            cmp ebx, -1
            je L004e6bf1
            cmp ebx, 4
            jne L004e6c10
    L004e6bf1:
            push 0xbf800000
            call ARSetReplayRate
            push 0xbf800000
            call ARSetReplayDirection
            mov dword ptr [gSingle_frame_mode], ebp
            jmp L004e6da2
    L004e6c10:
            cmp eax, 0x54
            jne L004e6c3e
            cmp ebx, -1
            je L004e6c1f
            cmp ebx, 4
            jne L004e6c3e
    L004e6c1f:
            push 0x3f800000
            call ARSetReplayRate
            push 0x3f800000
            call ARSetReplayDirection
            mov dword ptr [gSingle_frame_mode], ebp
            jmp L004e6da2
    L004e6c3e:
            cmp eax, 0x55
            je L004e6d34
            cmp eax, 0x44
            je L004e6d34
            cmp eax, 0x57
            je L004e6cc9
            cmp eax, 0x45
            je L004e6cc9
            cmp eax, 0x3b
            jne L004e6c7f
            push 0xbf800000
            call ARSetReplayRate
            push 0xbf800000
            call ARSetReplayDirection
            xor ecx, ecx
            call ARSetPause
            jmp L004e6da2
    L004e6c7f:
            cmp eax, 0x3a
            jne L004e6ca4
            push 0x3f800000
            call ARSetReplayRate
            push 0x3f800000
            call ARSetReplayDirection
            xor ecx, ecx
            call ARSetPause
            jmp L004e6da2
    L004e6ca4:
            call ARReplayPauseState
            test eax, eax
            je L004e6cb3
            push edi
            jmp L004e6d9d
    L004e6cb3:
            call ARGetReplayDirection
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L004e6d9d
    L004e6cc9:
            call ARGetReplayRate
            fcomp qword ptr [gMatchDouble_0058adc8]
            fnstsw ax
            test ah, 1
            je L004e6ce5
            push 0x3f99999a
            call ARSetReplayRate
    L004e6ce5:
            cmp dword ptr [gMatchData_006a23d0], edi
            je L004e6d1b
            call ARGetReplayRate
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [gMatchData_006a23d0]
            sub eax, edx
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x20], eax
            push ecx
            fild qword ptr [esp + 0x24]
            fmul qword ptr [gMatchDouble_0058add0]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call ARSetReplayRate
    L004e6d1b:
            call ARGetReplayRate
            fcomp dword ptr [gMatchFloat_0058add8]
            fnstsw ax
            test ah, 0x41
            jne L004e6da2
            push 0x41000000
            jmp L004e6d9d
    L004e6d34:
            call ARGetReplayRate
            fcomp qword ptr [gMatchDouble_0058ade0]
            fnstsw ax
            test ah, 0x41
            jne L004e6d50
            push 0xbf99999a
            call ARSetReplayRate
    L004e6d50:
            cmp dword ptr [gMatchData_006a23d0], edi
            je L004e6d86
            call ARGetReplayRate
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [gMatchData_006a23d0]
            sub ecx, edx
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x20], ecx
            push ecx
            fild qword ptr [esp + 0x24]
            fmul qword ptr [gMatchDouble_0058ade8]
            fsubp st(1), st(0)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call ARSetReplayRate
    L004e6d86:
            call ARGetReplayRate
            fcomp dword ptr [gMatchFloat_0058adf0]
            fnstsw ax
            test ah, 1
            je L004e6da2
            push 0xc1000000
    L004e6d9d:
            call ARSetReplayRate
    L004e6da2:
            mov eax, dword ptr [gKey_down]
            cmp eax, 0x58
            je L004e6db1
            cmp eax, 0x42
            jne L004e6dc3
    L004e6db1:
            cmp ebx, -1
            je L004e6e54
            cmp ebx, 4
            je L004e6e54
    L004e6dc3:
            cmp eax, 0x5a
            je L004e6dd1
            cmp eax, 0x43
            jne L004e6eca
    L004e6dd1:
            cmp ebx, -1
            je L004e6ddf
            cmp ebx, 4
            jne L004e6eca
    L004e6ddf:
            mov eax, dword ptr [gNoTransients]
            mov dword ptr [gTime_of_last_zappy_headups], edi
            cmp eax, edi
            je L004e6df4
            mov dword ptr [gRecording_mouse_disabled], ebp
    L004e6df4:
            mov ecx, ebp
            call RenderAFrame
            mov ecx, ebp
            call RenderAFrame
            mov edx, offset PreProcess
            mov ecx, offset DoZappyActionReplayHeadups
            push offset PostProcess
            call FUN_00403210
            cmp dword ptr [gNoTransients], edi
            je L004e6e2d
            call GetNextReplayRecordState
            test eax, eax
            jne L004e6e2d
            mov dword ptr [gRecording_mouse_disabled], edi
    L004e6e2d:
            push 0xbf800000
            call ARSetReplayRate
            mov ecx, dword ptr [gFrame_period]
            call MungeCarGraphics
            call GrooveThoseDelics
            push edi
            call ARSetReplayRate
            push 0xbf800000
            jmp L004e6ebe
    L004e6e54:
            mov eax, dword ptr [gNoTransients]
            mov dword ptr [gTime_of_last_zappy_headups], edi
            cmp eax, edi
            je L004e6e69
            mov dword ptr [gRecording_mouse_disabled], ebp
    L004e6e69:
            mov ecx, ebp
            call RenderAFrame
            mov ecx, ebp
            call RenderAFrame
            mov edx, offset PreProcess
            mov ecx, offset DoZappyActionReplayHeadups
            push offset PostProcess
            call FUN_00403c70
            cmp dword ptr [gNoTransients], edi
            je L004e6e99
            mov dword ptr [gRecording_mouse_disabled], edi
    L004e6e99:
            push 0x3f800000
            call ARSetReplayRate
            mov ecx, dword ptr [gFrame_period]
            call MungeCarGraphics
            call GrooveThoseDelics
            push edi
            call ARSetReplayRate
            push 0x3f800000
    L004e6ebe:
            call ARSetReplayDirection
            mov ecx, ebp
            call ARSetPause
    L004e6eca:
            fld dword ptr [gUnk_006a2378]
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            jne L004e6ef3
            mov edx, dword ptr [gUnk_006a2378]
            push edx
            call ARSetReplayRate
            mov dword ptr [gUnk_006a2378], 0
    L004e6ef3:
            call ARGetReplayRate
            fmul dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004e6f1c
            call ARGetReplayRate
            fstp dword ptr [gUnk_006a2378]
            push edi
            call ARSetReplayRate
            jmp L004e6f26
    L004e6f1c:
            mov dword ptr [gUnk_006a2378], 0
    L004e6f26:
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x40
            jne L004e6f5b
            call ARGetReplayRate
            fdiv dword ptr [esp + 0x10]
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x20], eax
            fimul dword ptr [esp + 0x20]
            call _ftol
            mov dword ptr [gFrame_period], eax
    L004e6f5b:
            call ARGetReplayRate
            fabs
            fcomp qword ptr [gMatchDouble_0058adc8]
            fnstsw ax
            test ah, 1
            je L004e6f77
            mov dword ptr [gMatchData_006a23d0], edi
            jmp L004e6f81
    L004e6f77:
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [gMatchData_006a23d0], ecx
    L004e6f81:
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L004e6fb1
            call ARGetReplayRate
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L004e6fb1
            call ARGoForwards
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    L004e6fb1:
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L004e6fd9
            call ARGetReplayRate
            _emit 0xd8
        _emit 0x1d
        _emit 0xc0
        _emit 0xad
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            je L004e6fd9
            call ARGoBackwards
    L004e6fd9:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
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
