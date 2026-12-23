/* Original assembly of PedScanForObjects. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cef80
void C2_NAKED C2_HOOK_FASTCALL PedScanForObjects(tPedestrian* pPed, tU32 pTime) {
    __asm {
            sub esp, 0x74
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ebp, edx
            push edi
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x1c], ebp
            test eax, eax
            je L004cf460
            mov dl, byte ptr [eax + 0x18]
            push esi
            and dl, 0xfb
            mov byte ptr [eax + 0x18], dl
            mov ebx, dword ptr [esi]
            add ebx, 0xd8
            call srand
            add esp, 4
            push 0x3f99999a
            push 0x3f4ccccd
            call SRandomBetween
            fmul qword ptr [gPed_scan_distance_scale]
            fstp dword ptr [esp + 0x20]
            call PHILGetFirstObject
            mov ecx, eax
            mov eax, dword ptr [gProgram_state+0x137c]
            test eax, 0x8000000
            mov dword ptr [esp + 0x14], 0x7f7fffff
            je L004cf065
            mov edi, dword ptr [gProgram_state+0xb4]
            mov edx, dword ptr [edi]
            fld dword ptr [edx + 0x50]
            fsub dword ptr [esi + 0x1c]
            fld dword ptr [edx + 0x54]
            fsub dword ptr [esi + 0x20]
            fxch st(1)
            fabs
            fxch st(1)
            fxch st(1)
            fcomp dword ptr [gPed_kill_motion_speed_threshold]
            fld dword ptr [edx + 0x58]
            fsub dword ptr [esi + 0x24]
            fnstsw ax
            fstp dword ptr [esp + 0x2c]
            test ah, 1
            je L004cf063
            fabs
            fcomp dword ptr [gPed_kill_motion_speed_threshold]
            fnstsw ax
            test ah, 1
            je L004cf065
            fld dword ptr [esp + 0x2c]
            fabs
            fcomp dword ptr [gPed_kill_motion_speed_threshold]
            fnstsw ax
            test ah, 1
            je L004cf065
            mov eax, dword ptr [edx + 0x50]
            mov ecx, dword ptr [edx + 0x54]
            mov edx, dword ptr [edx + 0x58]
            mov dword ptr [esp + 0x18], edi
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x44], edx
            jmp L004cf4ef
    L004cf063:
            fstp st(0)
    L004cf065:
            test ecx, ecx
            je L004cf4c0
    L004cf06d:
            mov edx, dword ptr [ecx + 0x23c]
            test edx, edx
            je L004cf09a
            mov al, byte ptr [ecx + 0x238]
            cmp al, 2
            jb L004cf089
            cmp al, 4
            jbe L004cf327
    L004cf089:
            test edx, edx
            je L004cf09a
            cmp byte ptr [ecx + 0x238], 5
            je L004cf327
    L004cf09a:
            mov edi, dword ptr [ecx]
            fld dword ptr [edi + 0x50]
            fsub dword ptr [esi + 0x1c]
            fld dword ptr [edi + 0x54]
            fsub dword ptr [esi + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fabs
            fxch st(1)
            fld dword ptr [edi + 0x58]
            fxch st(2)
            fcomp dword ptr [gPed_kill_motion_speed_threshold]
            fxch st(1)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fnstsw ax
            fstp dword ptr [esp + 0x2c]
            test ah, 1
            je L004cf327
            fld dword ptr [esp + 0x28]
            fabs
            fcomp dword ptr [gPed_kill_motion_speed_threshold]
            fnstsw ax
            test ah, 1
            je L004cf327
            fld dword ptr [esp + 0x2c]
            fabs
            fcomp dword ptr [gPed_kill_motion_speed_threshold]
            fnstsw ax
            test ah, 1
            je L004cf327
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            je L004cf1a8
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            mov eax, dword ptr [gEthereal_pedestrians]
            faddp st(1), st(0)
            test eax, eax
            fstp dword ptr [esp + 0x10]
            jne L004cf16f
            test edx, edx
            je L004cf16f
            cmp byte ptr [ecx + 0x238], 1
            jne L004cf16f
            test edx, edx
            je L004cf16f
            cmp dword ptr [edx + 0xc], 5
            jle L004cf16f
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [edx + 0x170c]
            fnstsw ax
            test ah, 1
            jne L004cf33b
    L004cf16f:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            je L004cf327
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [edi + 0x50]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [edi + 0x54]
            mov dword ptr [esp + 0x3c], edx
            mov edx, dword ptr [edi + 0x58]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x44], edx
            jmp L004cf327
    L004cf1a8:
            fld dword ptr [ecx + 0x68]
            _emit 0xd8
        _emit 0x23
            fld dword ptr [ecx + 0x70]
            fsub dword ptr [ebx + 8]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fcomp dword ptr [gConst_replay_rate_zero]
            fstp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x40
            je L004cf211
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004cf211
            test edx, edx
            je L004cf327
            cmp byte ptr [ecx + 0x238], 1
            jne L004cf327
            cmp dword ptr [edx + 0xc], 5
            jle L004cf327
            fld dword ptr [edx + 0x170c]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004cf327
    L004cf211:
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004cf24d
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004cf24d
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x10]
            jmp L004cf28b
    L004cf24d:
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x38]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            fxch st(2)
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
    L004cf28b:
            mov eax, dword ptr [gEthereal_pedestrians]
            test eax, eax
            jne L004cf2c0
            test edx, edx
            je L004cf2c0
            cmp byte ptr [ecx + 0x238], 1
            jne L004cf2c0
            test edx, edx
            je L004cf2c0
            cmp dword ptr [edx + 0xc], 5
            jle L004cf2c0
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [edx + 0x170c]
            fnstsw ax
            test ah, 1
            jne L004cf468
    L004cf2c0:
            fld dword ptr [ecx + 0x140]
            fadd st(0), st(0)
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004cf327
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x30]
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            faddp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fchs
            fcom dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            jne L004cf325
            fcomp dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            jne L004cf47c
            jmp L004cf327
    L004cf325:
            fstp st(0)
    L004cf327:
            call PHILGetNextObject
            mov ecx, eax
            test ecx, ecx
            je L004cf4c0
            jmp L004cf06d
    L004cf33b:
            mov eax, dword ptr [esp + 0x10]
            push 0
            push ebp
            push eax
            mov ecx, esi
            call DoPedAnnihilator
    L004cf34a:
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004cf460
            cmp dword ptr [esi + 0x10], 1
            jne L004cf460
            mov eax, dword ptr [esi + 0xc]
            mov cl, byte ptr [eax + 0x18]
            test cl, cl
            jne L004cf460
            mov edi, dword ptr [esi + 0x28]
            mov ecx, ebp
            sub ecx, edi
            cmp ecx, 0x2710
            jb L004cf460
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [edx + 0xc]
            test ecx, ecx
            jne L004cf460
            mov ecx, dword ptr [eax + 0x98]
            test ecx, ecx
            jg L004cf460
            mov eax, dword ptr [esi + 0x14]
            push 0
            push ebp
            push 1
            mov edx, dword ptr [eax + 0xc]
            mov ecx, dword ptr [eax + 8]
            push 0
            call IRandomBetween
            mov edx, 0x1e
            mov ecx, esi
            push eax
            call SetPedMove
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004cf460
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cf460
            mov dword ptr [eax + 0x1c], 0x65e4e4
            mov eax, dword ptr [esi + 0xc]
            xor ebx, ebx
            mov dword ptr [eax + 0x78], ebp
            mov ecx, dword ptr [esi + 0xc]
            mov byte ptr [ecx + 0x1a], 0
            mov edx, dword ptr [esi + 0xc]
            mov esi, dword ptr [esi]
            mov eax, dword ptr [edx + 0x1c]
            mov ecx, dword ptr [esi]
            mov bl, byte ptr [eax + 1]
            mov al, byte ptr [esi + 4]
            mov edx, dword ptr [ecx + 0x28]
            test al, al
            movsx edi, byte ptr [edx + 0x4d]
            jl L004cf460
            test edi, edi
            push 0
            mov ecx, esi
            jge L004cf436
            call GetCharacterModelSet
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, edi
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov edx, ebx
            mov ecx, esi
            push 0
            call SetCharacterAllBonesModel
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
            ret
    L004cf436:
            call GetCharacterModelSet
            mov edx, edi
            mov ecx, esi
            push eax
            push ebx
            call GetCharacterBoneModel
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, edi
            push eax
            call PipeSinglePedModelChange
            mov edx, edi
            mov ecx, esi
            push 0
            push ebx
            call SetCharacterBoneModel
    L004cf460:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
            ret
    L004cf468:
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push ebp
            push ecx
            mov ecx, esi
            call DoPedAnnihilator
            jmp L004cf34a
    L004cf47c:
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx]
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], ecx
            mov edx, dword ptr [eax + 0x50]
            mov dword ptr [esp + 0x3c], edx
            mov edx, dword ptr [eax + 0x54]
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esp + 0x40], edx
            test ecx, ecx
            mov dword ptr [esp + 0x44], eax
            je L004cf4b1
            cmp byte ptr [ecx + 0x238], 0x10
            jne L004cf4b1
            call DroneNoOp
    L004cf4b1:
            mov ecx, ebp
            xor ecx, esi
            push ecx
            call srand
            add esp, 4
            jmp L004cf4ef
    L004cf4c0:
            mov edx, ebp
            xor edx, esi
            push edx
            call srand
            mov eax, dword ptr [gPeds_suicidal]
            add esp, 4
            test eax, eax
            je L004cf34a
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gPedProximity_max_float]
            fnstsw ax
            test ah, 0x40
            jne L004cf34a
    L004cf4ef:
            mov eax, dword ptr [gBlind_pedestrians]
            test eax, eax
            jne L004cf501
            mov eax, dword ptr [gPed_valium_left]
            test eax, eax
            je L004cf511
    L004cf501:
            test dword ptr [gProgram_state+0x137c], 0x8000000
            je L004cf34a
    L004cf511:
            mov edx, dword ptr [esi + 0xc]
            mov cl, byte ptr [edx + 0x18]
            test cl, 2
            je L004cf537
            fld dword ptr [esp + 0x14]
            fdiv dword ptr [edx + 0xbc]
            fcomp qword ptr [gPed_medium_blood_cloud_force_threshold]
            fnstsw ax
            test ah, 1
            je L004cf34a
    L004cf537:
            or cl, 4
            mov byte ptr [edx + 0x18], cl
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            je L004cf592
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fsub dword ptr [esi + 0x1c]
            fxch st(1)
            fsub dword ptr [esi + 0x20]
            fxch st(2)
            fsub dword ptr [esi + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x48]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            push ebp
            push 0
            fstp dword ptr [esp + 0x58]
            lea edx, [esp + 0x50]
            mov ecx, esi
            call SetPedXZDirection
            xor edx, edx
            mov ecx, esi
            call RescanPedProximity
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
            ret
    L004cf592:
            mov edi, dword ptr [esp + 0x18]
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x3c]
            mov ecx, dword ptr [edi + 0x68]
            mov dword ptr [eax + 0x30], ecx
            mov edx, dword ptr [esi + 0xc]
            mov eax, dword ptr [edi + 0x6c]
            fld dword ptr [esp + 0x40]
            fxch st(1)
            mov dword ptr [edx + 0x34], eax
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [edi + 0x70]
            mov dword ptr [ecx + 0x38], edx
            mov eax, dword ptr [esi + 0xc]
            fstp dword ptr [eax + 0x3c]
            mov ecx, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [ecx + 0x40]
            mov edx, dword ptr [esi + 0xc]
            fstp dword ptr [edx + 0x44]
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x1c]
            fsub dword ptr [esp + 0x3c]
            fxch st(1)
            fsub dword ptr [esp + 0x40]
            fld dword ptr [esi + 0x24]
            fsub dword ptr [esp + 0x44]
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
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004cf63d
            fdivr qword ptr [gPed_kill_min_height]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x44]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L004cf65d
    L004cf63d:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x3c], 0x3f800000
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
    L004cf65d:
            push offset y_unit_vector
            mov ecx, 0x2aa8
            call IRandomPosNeg
            lea ecx, [esp + 0x58]
            push eax
            push ecx
            call BrMatrix34Rotate
            fld dword ptr [esp + 0x4c]
            mov edx, dword ptr [esi + 0xc]
            add esp, 0xc
            fld dword ptr [esp + 0x3c]
            fstp dword ptr [edx + 0xa4]
            mov eax, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x44]
            fxch st(1)
            fstp dword ptr [eax + 0xa8]
            mov ecx, dword ptr [esi + 0xc]
            fstp dword ptr [ecx + 0xac]
            fld dword ptr [edi + 0x68]
            fld dword ptr [edi + 0x6c]
            fld dword ptr [edi + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gPed_kill_min_height]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004cf6fd
            test dword ptr [gProgram_state+0x137c], 0x8000000
            je L004cf460
            cmp edi, dword ptr [gProgram_state+0xb4]
            jne L004cf460
    L004cf6fd:
            mov eax, dword ptr [esi + 0x10]
            test eax, eax
            jne L004cf7e7
            mov eax, dword ptr [esi + 0xc]
            push ebp
            push 0
            lea edx, [esp + 0x50]
            fld dword ptr [eax + 0xa4]
            fmul dword ptr [gFLOAT_0058a9c8]
            mov ecx, esi
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 0xa8]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [eax + 0xac]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x58]
            call SetPedXZDirection
            xor edx, edx
            mov ecx, esi
            call RescanPedProximity
            mov eax, dword ptr [esi + 0x10]
            cmp eax, 1
            fstp st(0)
            je L004cf7d9
            cmp eax, 2
            je L004cf7d9
            cmp eax, 4
            je L004cf7d9
            push 2
            push ebp
            push 1
            push 0
            push -1
            mov edx, 7
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gPed_move_fsm+0xc78]
            mov ecx, esi
            call SetPedMove
            mov edx, 6
            mov ecx, esi
            push 0
            push 0
            call MakePedNoise
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004cf7d9
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cf7d9
            mov dword ptr [eax + 0x1c], 0x65e4d8
            mov edx, dword ptr [esi + 0xc]
            push 0
            mov dword ptr [edx + 0x78], ebp
            mov eax, dword ptr [esi + 0xc]
            mov byte ptr [eax + 0x1a], 0
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [edx + 0x1c]
            xor edx, edx
            mov dl, byte ptr [eax + 1]
            mov eax, dword ptr [ecx]
            push edx
            mov edx, dword ptr [eax + 0x28]
            movsx edx, byte ptr [edx + 0x4d]
            call SetCharacterBoneModelAR
    L004cf7d9:
            mov dword ptr [esi + 0x28], ebp
            mov dword ptr [esi + 0x2c], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
            ret
    L004cf7e7:
            mov edx, dword ptr [esi + 0x2c]
            mov eax, ebp
            sub eax, edx
            cmp eax, 0x2710
            jb L004cf980
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [eax + 0x98]
            test ecx, ecx
            jg L004cf980
            mov cl, byte ptr [esi + 4]
            test cl, cl
            jle L004cf8a8
            test eax, eax
            je L004cf8a8
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov ecx, dword ptr [esi + 0xc]
            xor ebx, ebx
            mov dword ptr [ecx + 0x78], edx
            mov eax, dword ptr [esi + 0xc]
            mov byte ptr [eax + 0x1a], 0
            mov edi, dword ptr [esi]
            mov ecx, dword ptr [esi + 0xc]
            mov eax, dword ptr [edi]
            mov edx, dword ptr [ecx + 0x1c]
            mov ecx, dword ptr [eax + 0x28]
            mov al, byte ptr [edi + 4]
            mov bl, byte ptr [edx + 1]
            movsx ebp, byte ptr [ecx + 0x4d]
            test al, al
            jl L004cf8a8
            test ebp, ebp
            push 0
            mov ecx, edi
            jge L004cf87e
            call GetCharacterModelSet
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov edx, ebx
            mov ecx, edi
            push 0
            call SetCharacterAllBonesModel
            jmp L004cf8a8
    L004cf87e:
            call GetCharacterModelSet
            mov edx, ebp
            mov ecx, edi
            push eax
            push ebx
            call GetCharacterBoneModel
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            call PipeSinglePedModelChange
            mov edx, ebp
            mov ecx, edi
            push 0
            push ebx
            call SetCharacterBoneModel
    L004cf8a8:
            mov edx, 8
            xor ecx, ecx
            call IRandomBetween
            mov edi, dword ptr [eax*4 + gPed_move_fsm+0xc98]
            test edi, edi
            jge L004cf8c8
            neg edi
            mov ebx, 1
            jmp L004cf8cd
    L004cf8c8:
            mov ebx, 2
    L004cf8cd:
            cmp edi, 0xd
            je L004cf92e
            cmp edi, 0x28
            je L004cf92e
            cmp edi, 0x29
            je L004cf92e
            mov eax, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x1c]
            push ebp
            push 0
            fld dword ptr [eax + 0xa4]
            fmul dword ptr [gFLOAT_0058a9c8]
            lea edx, [esp + 0x50]
            mov ecx, esi
            fstp dword ptr [esp + 0x50]
            fld dword ptr [eax + 0xa8]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [eax + 0xac]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x58]
            call SetPedXZDirection
            xor edx, edx
            mov ecx, esi
            call RescanPedProximity
            fstp st(0)
            jmp L004cf932
    L004cf92e:
            mov ebp, dword ptr [esp + 0x1c]
    L004cf932:
            push ebx
            push ebp
            push 1
            push 0
            push -1
            mov edx, edi
            mov ecx, esi
            call SetPedMove
            add edi, -2
            cmp edi, 0xb
            ja L004cf980
            xor edx, edx
            mov dl, byte ptr [edi + 0x4cfa20]
            jmp dword ptr [edx*4 + 0x4cfa10]
            push 0
            push 0
            mov edx, 6
            jmp L004cf979
            push 0
            push 0
            mov edx, 8
            jmp L004cf979
            push 0
            push 1
            mov edx, 0xa
    L004cf979:
            mov ecx, esi
            call MakePedNoise
    L004cf980:
            mov eax, dword ptr [esi + 0x10]
            cmp eax, 1
            je L004cfa05
            cmp eax, 2
            je L004cfa05
            cmp eax, 4
            je L004cfa05
            push 2
            push ebp
            push 1
            push 0
            push -1
            mov edx, 7
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gPed_move_fsm+0xc78]
            mov ecx, esi
            call SetPedMove
            mov edx, 6
            mov ecx, esi
            push 0
            push 0
            call MakePedNoise
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004cfa05
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004cfa05
            mov dword ptr [eax + 0x1c], 0x65e4d8
            mov eax, dword ptr [esi + 0xc]
            push 0
            mov dword ptr [eax + 0x78], ebp
            mov ecx, dword ptr [esi + 0xc]
            mov byte ptr [ecx + 0x1a], 0
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi]
            mov eax, dword ptr [edx + 0x1c]
            xor edx, edx
            mov dl, byte ptr [eax + 1]
            mov eax, dword ptr [ecx]
            push edx
            mov edx, dword ptr [eax + 0x28]
            movsx edx, byte ptr [edx + 0x4d]
            call SetCharacterBoneModelAR
    L004cfa05:
            mov dword ptr [esi + 0x28], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x74
            ret
            _emit 0x5a
            _emit 0xf9
            _emit 0x4c
            _emit 0x00
            _emit 0x65
            _emit 0xf9
            _emit 0x4c
            _emit 0x00
            _emit 0x70
            _emit 0xf9
            _emit 0x4c
            _emit 0x00
            _emit 0x80
            _emit 0xf9
            _emit 0x4c
            _emit 0x00
            _emit 0x00
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x01
            _emit 0x01
            _emit 0x03
            _emit 0x02
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
