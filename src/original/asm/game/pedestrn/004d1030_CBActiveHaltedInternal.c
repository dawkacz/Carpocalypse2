/* Original assembly of CBActiveHaltedInternal. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d1030
int C2_NAKED C2_HOOK_FASTCALL CBActiveHaltedInternal(tPed_character_instance* pCharacter, tPhysics_object* pPhysics, const tFace_ref* pMode) {
    __asm {
            sub esp, 0x4c
            mov eax, dword ptr [gPed_676914]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            test eax, eax
            mov dword ptr [esp + 0x20], edi
            mov ebx, ecx
            jne L004d1bfc
            mov eax, dword ptr [gPipe_halted_ped_status]
            test eax, eax
            je L004d1097
            mov al, byte ptr [ebx + 5]
            lea edx, [ebx + 0x8c]
            mov cl, byte ptr [ebx + 4]
            push edx
            lea edx, [ebx + 0xcc]
            push edx
            lea edx, [ebx + 0xc0]
            push edx
            push eax
            push eax
            push ecx
            push ecx
            mov ecx, dword ptr [ebx + 0xe4]
            push 1
            push 5
            push -1
            or dl, 0xff
            call PipeSinglePedStatus
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 4
    L004d1097:
            mov eax, dword ptr [edi]
            mov esi, dword ptr [ebx + 0xe4]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [esi + 0x1c], ecx
            mov edx, dword ptr [edi]
            mov eax, dword ptr [edx + 0x54]
            mov dword ptr [esi + 0x20], eax
            mov ecx, dword ptr [edi]
            mov edx, dword ptr [ecx + 0x58]
            mov dword ptr [esi + 0x24], edx
            call GetTotalTime
            mov ebp, eax
            mov al, byte ptr [ebx + 0x14]
            test al, 1
            mov eax, dword ptr [esp + 0x60]
            jne L004d10cf
            test eax, eax
            je L004d1bcc
    L004d10cf:
            test eax, eax
            je L004d10ed
            mov ecx, dword ptr [eax + 0x34]
            mov edx, dword ptr [eax + 0x38]
            fld dword ptr [eax + 0x38]
            mov dword ptr [esp + 0x38], ecx
            mov ecx, dword ptr [eax + 0x3c]
            mov dword ptr [esp + 0x3c], edx
            mov dword ptr [esp + 0x40], ecx
            jmp L004d113e
    L004d10ed:
            fld dword ptr [gConst_replay_rate_zero]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [edi + 0x174]
            mov dx, word ptr [edi + 0x176]
            cmp eax, edx
            jge L004d113e
            lea ecx, [eax + eax*4]
            shl ecx, 4
            add ecx, offset gFace_list__car+0x38
            sub edx, eax
    L004d1117:
            _emit 0xd8
        _emit 0x11
            fnstsw ax
            test ah, 1
            je L004d1138
            mov eax, dword ptr [ecx - 4]
            mov dword ptr [esp + 0x38], eax
            mov eax, dword ptr [ecx]
            mov dword ptr [esp + 0x3c], eax
            mov eax, dword ptr [ecx + 4]
            fstp st(0)
            _emit 0xd9
        _emit 0x01
            mov dword ptr [esp + 0x40], eax
    L004d1138:
            add ecx, 0x50
            dec edx
            jne L004d1117
    L004d113e:
            fld dword ptr [ebx + 0x9c]
            fcomp qword ptr [gDOUBLE_0058aad0]
            fnstsw ax
            test ah, 0x41
            jne L004d116d
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d116d
            xor eax, eax
            mov dword ptr [esp + 0x18], 1
            fstp st(0)
            mov dword ptr [esp + 0x14], eax
            jmp L004d126b
    L004d116d:
            fld dword ptr [edi + 8]
            fcomp dword ptr [edi + 0xc]
            mov dword ptr [esp + 0x18], 0
            fnstsw ax
            test ah, 0x41
            jne L004d11b0
            fld dword ptr [edi + 8]
            fcomp dword ptr [edi + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004d11b0
            mov edi, dword ptr [edi]
            fld dword ptr [edi + 0x2c]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [edi + 0x30]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [edi + 0x34]
            jmp L004d120a
    L004d11b0:
            fld dword ptr [edi + 0xc]
            fcomp dword ptr [edi + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004d11eb
            fld dword ptr [edi + 0xc]
            fcomp dword ptr [edi + 8]
            fnstsw ax
            test ah, 0x41
            jne L004d11eb
            mov edi, dword ptr [edi]
            fld dword ptr [edi + 0x38]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [edi + 0x3c]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [edi + 0x40]
            jmp L004d120a
    L004d11eb:
            mov edi, dword ptr [edi]
            fld dword ptr [edi + 0x44]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [edi + 0x48]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [edi + 0x4c]
    L004d120a:
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(3)
            fcomp dword ptr [gConst_replay_rate_zero]
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fnstsw ax
            fstp dword ptr [esp + 0x1c]
            test ah, 0x40
            jne L004d1265
            fld dword ptr [esp + 0x1c]
            fabs
            fcomp qword ptr [gDOUBLE_0058aad8]
            fnstsw ax
            test ah, 1
            je L004d1265
            mov eax, 1
            jmp L004d1267
    L004d1265:
            xor eax, eax
    L004d1267:
            mov dword ptr [esp + 0x14], eax
    L004d126b:
            test eax, eax
            je L004d1497
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d1497
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 0x19]
            mov al, byte ptr [esi + 4]
            test al, al
            setg dl
            add edx, 2
            cmp ecx, edx
            jge L004d1497
            call SetPedRetainRootMode
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            movsx eax, byte ptr [eax + 7]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x40]
            mov eax, dword ptr [ecx + eax*8]
            add eax, -0x5a
            cmp eax, 0x17
            ja L004d13a2
            xor edx, edx
            mov dl, byte ptr [eax + 0x4d1c1c]
            jmp dword ptr [edx*4 + 0x4d1c0c]
            mov al, byte ptr [esi + 4]
            push 5
            push ebp
            push 0
            test al, al
            push 0
            push -1
            jle L004d1396
            mov edx, 0x5d
            mov ecx, esi
            call SetPedMove
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d13a2
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d13a2
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [eax + 0x78], ebp
            mov ecx, dword ptr [esi + 0xc]
            mov byte ptr [ecx + 0x1a], 0
            mov edx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esi]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x1c]
            mov edx, dword ptr [edi]
            mov cl, byte ptr [eax + 1]
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [esp + 0x60], ecx
            movsx ebp, byte ptr [eax + 0x4d]
            mov al, byte ptr [edi + 4]
            test al, al
            jl L004d13a2
            test ebp, ebp
            push 0
            mov ecx, edi
            jge L004d1362
            call GetCharacterModelSet
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, edi
            mov edx, dword ptr [esp + 0x60]
            push 0
            call SetCharacterAllBonesModel
            jmp L004d13a2
    L004d1362:
            call GetCharacterModelSet
            mov ecx, dword ptr [esp + 0x64]
            mov edx, ebp
            push eax
            push ecx
            mov ecx, edi
            call GetCharacterBoneModel
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            call PipeSinglePedModelChange
            mov ecx, edi
            mov edx, dword ptr [esp + 0x60]
            push 0
            push edx
            mov edx, ebp
            call SetCharacterBoneModel
            jmp L004d13a2
    L004d1396:
            mov edx, 0x5e
            mov ecx, esi
            call SetPedMove
    L004d13a2:
            call ClearPedRetainRootMode
            test byte ptr [ebx + 0x14], 1
            jne L004d13b8
            push 5
            push ebx
            call SetCharacterPhysicsLevelAR
            add esp, 8
    L004d13b8:
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            je L004d13d4
            fld dword ptr [gPed_tumble_factor]
            fchs
            fstp dword ptr [gPed_tumble_factor]
    L004d13d4:
            push 0
            push 0
            mov edx, 3
            mov ecx, esi
            call MakePedNoise
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [gPed_tumble_factor]
            mov edi, dword ptr [esp + 0x20]
            push 0
            lea edx, [esp + 0x48]
            push 0x3fb1eb85
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [gPed_tumble_factor]
            mov ecx, edi
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [gPed_tumble_factor]
            fstp dword ptr [esp + 0x54]
            call ApplyNonCarTumble
            mov esi, dword ptr [esi + 0xc]
            test esi, esi
            je L004d142e
            inc byte ptr [esi + 0x19]
    L004d142e:
            mov byte ptr [edi + 0xec], 0
            mov al, byte ptr [ebx + 0x14]
            test al, 1
            je L004d144e
            mov eax, dword ptr [ebx]
            movsx edx, byte ptr [ebx + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov eax, dword ptr [eax + edx*8 + 4]
            jmp L004d1455
    L004d144e:
            mov ecx, ebx
            call GetRootObject
    L004d1455:
            mov ecx, 0x2c
            lea edx, [eax + 0x8c]
    L004d1460:
            mov esi, 3
    L004d1465:
            mov edi, dword ptr [eax]
            add ecx, 4
            add edx, 4
            dec esi
            mov edi, dword ptr [edi + ecx - 4]
            mov dword ptr [edx - 4], edi
            jne L004d1465
            cmp ecx, 0x50
            jl L004d1460
            mov ecx, dword ptr [eax + 0x19c]
            or ch, 1
            mov dword ptr [eax + 0x19c], ecx
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x4c
            ret 4
    L004d1497:
            mov al, byte ptr [ebx + 5]
            lea edx, [ebx + 0x8c]
            mov cl, byte ptr [ebx + 4]
            push edx
            lea edx, [ebx + 0xcc]
            push edx
            lea edx, [ebx + 0xc0]
            push edx
            push eax
            push eax
            push ecx
            push ecx
            mov ecx, dword ptr [ebx + 0xe4]
            push 1
            push 5
            push -1
            or dl, 0xff
            call PipeSinglePedStatus
            mov eax, dword ptr [ebx + 0xe4]
            inc word ptr [eax + 6]
            call SetPedRetainRootMode
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            movsx eax, byte ptr [eax + 7]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x40]
            mov eax, dword ptr [ecx + eax*8]
            add eax, -0x5a
            cmp eax, 0x17
            ja L004d15ec
            xor edx, edx
            mov dl, byte ptr [eax + 0x4d1c44]
            jmp dword ptr [edx*4 + 0x4d1c34]
            mov al, byte ptr [esi + 4]
            push 5
            push ebp
            push 0
            test al, al
            push 0
            push -1
            jle L004d15e0
            mov edx, 0x5d
            mov ecx, esi
            call SetPedMove
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d15ec
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d15ec
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [eax + 0x78], ebp
            mov ecx, dword ptr [esi + 0xc]
            mov byte ptr [ecx + 0x1a], 0
            mov edx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esi]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x1c]
            mov edx, dword ptr [edi]
            mov cl, byte ptr [eax + 1]
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [esp + 0x10], ecx
            movsx ecx, byte ptr [eax + 0x4d]
            mov al, byte ptr [edi + 4]
            mov dword ptr [esp + 0x60], ecx
            test al, al
            jl L004d15ec
            mov eax, ecx
            push 0
            test eax, eax
            mov ecx, edi
            jge L004d15a6
            call GetCharacterModelSet
            mov edx, dword ptr [esp + 0x64]
            mov ecx, dword ptr [edi + 0xe4]
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, edi
            mov edx, dword ptr [esp + 0x10]
            push 0
            call SetCharacterAllBonesModel
            jmp L004d15ec
    L004d15a6:
            call GetCharacterModelSet
            mov edx, dword ptr [esp + 0x14]
            mov ecx, edi
            push eax
            push edx
            mov edx, dword ptr [esp + 0x6c]
            call GetCharacterBoneModel
            mov edx, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [edi + 0xe4]
            push eax
            call PipeSinglePedModelChange
            mov ecx, edi
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x60]
            push 0
            push eax
            call SetCharacterBoneModel
            jmp L004d15ec
    L004d15e0:
            mov edx, 0x5e
            mov ecx, esi
            call SetPedMove
    L004d15ec:
            call ClearPedRetainRootMode
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d15fc
            mov byte ptr [eax + 0x19], 0
    L004d15fc:
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d1a9e
            push ebp
            lea ecx, [esp + 0x54]
            push 1
            lea edx, [esp + 0x2c]
            push ecx
            push edx
            lea edx, [esp + 0x38]
            mov ecx, esi
            call RecacheAndSetFace
            mov eax, dword ptr [esp + 0x14]
            test eax, eax
            jne L004d1640
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L004d1791
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            je L004d1791
    L004d1640:
            mov eax, dword ptr [gImmortal_peds]
            test eax, eax
            jne L004d1791
            push 0
            push 0
            mov edx, 5
            mov ecx, esi
            call MakePedNoise
            xor edx, edx
            mov ecx, esi
            call KillPedestrian
            mov al, byte ptr [esi + 4]
            push 5
            push ebp
            push 0
            push 0
            test al, al
            push -1
            jle L004d1741
            mov edx, 0x5d
            mov ecx, esi
            call SetPedMove
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d174d
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d174d
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [eax + 0x78], ebp
            mov ecx, dword ptr [esi + 0xc]
            mov byte ptr [ecx + 0x1a], 0
            mov edx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esi]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x1c]
            mov edx, dword ptr [edi]
            mov cl, byte ptr [eax + 1]
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [esp + 0x14], ecx
            movsx ecx, byte ptr [eax + 0x4d]
            mov al, byte ptr [edi + 4]
            mov dword ptr [esp + 0x60], ecx
            test al, al
            jl L004d174d
            mov eax, ecx
            push 0
            test eax, eax
            mov ecx, edi
            jge L004d1707
            call GetCharacterModelSet
            mov edx, dword ptr [esp + 0x64]
            mov ecx, dword ptr [edi + 0xe4]
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, edi
            mov edx, dword ptr [esp + 0x14]
            push 0
            call SetCharacterAllBonesModel
            jmp L004d174d
    L004d1707:
            call GetCharacterModelSet
            mov edx, dword ptr [esp + 0x18]
            mov ecx, edi
            push eax
            push edx
            mov edx, dword ptr [esp + 0x6c]
            call GetCharacterBoneModel
            mov edx, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [edi + 0xe4]
            push eax
            call PipeSinglePedModelChange
            mov ecx, edi
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x60]
            push 0
            push eax
            call SetCharacterBoneModel
            jmp L004d174d
    L004d1741:
            mov edx, 0x5e
            mov ecx, esi
            call SetPedMove
    L004d174d:
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gConst_replay_rate_zero]
            push ebp
            push 0
            push 0
            fnstsw ax
            test ah, 0x40
            jne L004d1780
            fld dword ptr [gMutant_speed]
            push ecx
            mov ecx, dword ptr [esi]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            or edx, 0xffffffff
            call SetCharacterMoveAR
            jmp L004d1b73
    L004d1780:
            mov ecx, dword ptr [esi]
            push 0
            or edx, 0xffffffff
            call SetCharacterMoveAR
            jmp L004d1b73
    L004d1791:
            mov eax, dword ptr [ebx + 0xc]
            mov ecx, dword ptr [gPed_flags_0058f2e4]
            test ecx, eax
            je L004d18d5
            test dword ptr [gPed_flags_0058f2e4+0x8], eax
            je L004d18d5
            mov al, byte ptr [esi + 4]
            push 5
            push ebp
            push 0
            test al, al
            push 0
            push -1
            jle L004d187b
            mov edx, 0x5d
            mov ecx, esi
            call SetPedMove
            mov al, byte ptr [esi + 4]
            test al, al
            jle L004d1887
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d1887
            mov dword ptr [eax + 0x1c], 0x65e4e0
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [ecx + 0x78], ebp
            mov edx, dword ptr [esi + 0xc]
            mov byte ptr [edx + 0x1a], 0
            mov eax, dword ptr [esi + 0xc]
            mov edi, dword ptr [esi]
            xor edx, edx
            mov ecx, dword ptr [eax + 0x1c]
            mov eax, dword ptr [edi]
            mov dl, byte ptr [ecx + 1]
            mov ecx, dword ptr [eax + 0x28]
            mov al, byte ptr [edi + 4]
            test al, al
            movsx ebp, byte ptr [ecx + 0x4d]
            mov dword ptr [esp + 0x60], edx
            jl L004d1887
            test ebp, ebp
            push 0
            mov ecx, edi
            jge L004d1847
            call GetCharacterModelSet
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, edi
            mov edx, dword ptr [esp + 0x60]
            push 0
            call SetCharacterAllBonesModel
            jmp L004d1887
    L004d1847:
            call GetCharacterModelSet
            mov edx, dword ptr [esp + 0x64]
            mov ecx, edi
            push eax
            push edx
            mov edx, ebp
            call GetCharacterBoneModel
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebp
            push eax
            call PipeSinglePedModelChange
            mov edx, ebp
            mov ecx, edi
            mov eax, dword ptr [esp + 0x60]
            push 0
            push eax
            call SetCharacterBoneModel
            jmp L004d1887
    L004d187b:
            mov edx, 0x5e
            mov ecx, esi
            call SetPedMove
    L004d1887:
            mov esi, dword ptr [esi + 0xc]
            test esi, esi
            je L004d1b73
            cmp dword ptr [esi + 0xc0], 0x75bc2c
            jne L004d1b73
            mov ax, word ptr [esi + 0x2e]
            test al, 4
            jne L004d1b73
            or al, 4
            mov word ptr [esi + 0x2e], ax
            mov ecx, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [ecx*4 + gPed_points]
            call EarnCredits
            mov ecx, 4
            call DoFancyHeadup
            jmp L004d1b73
    L004d18d5:
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edx + 0xc]
            test eax, eax
            je L004d191a
            mov ecx, dword ptr [esi + 0xc]
            test ecx, ecx
            je L004d191a
            cmp dword ptr [ecx + 0xc0], 0x75bc2c
            jne L004d191a
            mov ax, word ptr [ecx + 0x2e]
            test al, 4
            jne L004d191a
            or al, 4
            mov word ptr [ecx + 0x2e], ax
            mov eax, dword ptr [gProgram_state+0x20]
            mov ecx, dword ptr [eax*4 + gPed_points]
            call EarnCredits
            mov ecx, 4
            call DoFancyHeadup
    L004d191a:
            mov eax, dword ptr [esp + 0x18]
            and byte ptr [esi + 8], 0xf7
            test eax, eax
            je L004d19b8
            push ebp
            push 0
            lea edx, [ebx + 0xa4]
            mov ecx, esi
            call SetPedXZDirection
            mov ecx, dword ptr [esi]
            mov dword ptr [esi + 0x10], 0
            mov eax, dword ptr [ecx + 0xc]
            mov ecx, dword ptr [gPed_flags_0058f2e4]
            test ecx, eax
            jne L004d199b
            test dword ptr [gPed_flags_0058f2e4+0x8], eax
            jne L004d199b
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d199b
            mov dword ptr [eax + 0x80], 0x64
            mov edx, dword ptr [esi + 0xc]
            push 1
            push ebp
            mov dword ptr [edx + 0xb8], 0x3db851ec
            mov eax, dword ptr [esi + 0xc]
            push 0
            push 0
            mov ecx, dword ptr [eax + 0x80]
            mov edx, 0x29
            push ecx
            mov ecx, esi
            call SetPedMove
            mov dword ptr [esi + 0x28], ebp
            jmp L004d1a85
    L004d199b:
            push 1
            push ebp
            push 0
            push 0
            push -1
            mov edx, 0x29
            mov ecx, esi
            call SetPedMove
            mov dword ptr [esi + 0x28], ebp
            jmp L004d1a85
    L004d19b8:
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x41
            jne L004d19d4
            mov edx, dword ptr [ebx]
            mov eax, dword ptr [edx + 0x28]
            movsx eax, byte ptr [eax + 0x4e]
            jmp L004d19dd
    L004d19d4:
            mov ecx, dword ptr [ebx]
            mov edx, dword ptr [ecx + 0x28]
            movsx eax, byte ptr [edx + 0x4f]
    L004d19dd:
            test eax, eax
            jge L004d1a24
            lea edi, [eax + eax*2]
            mov edx, ebx
            shl edi, 2
            sub edx, edi
            mov ecx, 0xc
            sub ecx, eax
            fld dword ptr [edx + 0x8c]
            fmul dword ptr [gFLOAT_0058a9c8]
            lea eax, [ecx + ecx*2]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [ebx + eax*4]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [edx + 0x94]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x34]
            jmp L004d1a4c
    L004d1a24:
            lea ecx, [eax + eax*2]
            add eax, 0xc
            mov edx, dword ptr [ebx + ecx*4 + 0x8c]
            lea ecx, [ebx + ecx*4]
            lea eax, [eax + eax*2]
            mov dword ptr [esp + 0x2c], edx
            fld dword ptr [ebx + eax*4]
            fstp dword ptr [esp + 0x30]
            mov ecx, dword ptr [ecx + 0x94]
            mov dword ptr [esp + 0x34], ecx
    L004d1a4c:
            push ebp
            push 0
            lea edx, [esp + 0x34]
            mov ecx, esi
            call SetPedXZDirection
            mov edx, 0x50
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x41
            je L004d1a75
            mov edx, 0x51
    L004d1a75:
            push 4
            push ebp
            push 1
            push 0
            push -1
            mov ecx, esi
            call SetPedMove
    L004d1a85:
            xor edx, edx
            mov ecx, esi
            call RescanPedProximity
            mov edx, ebp
            mov ecx, esi
            fstp st(0)
            call PedScanForObjects
            jmp L004d1b73
    L004d1a9e:
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gConst_replay_rate_zero]
            push ebp
            push 0
            push 0
            fnstsw ax
            test ah, 0x40
            jne L004d1ac4
            fld dword ptr [gMutant_speed]
            push ecx
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L004d1ac6
    L004d1ac4:
            push 0
    L004d1ac6:
            mov ecx, dword ptr [esi]
            or edx, 0xffffffff
            call SetCharacterMoveAR
            mov ecx, dword ptr [esi]
            test byte ptr [ecx + 0x14], 1
            je L004d1aea
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d1aef
    L004d1aea:
            call GetRootObject
    L004d1aef:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004d1b31
            mov ecx, dword ptr [esi]
            test byte ptr [ecx + 0x14], 1
            je L004d1b13
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d1b18
    L004d1b13:
            call GetRootObject
    L004d1b18:
            mov edx, dword ptr [eax + 0x258]
            fld dword ptr [edx + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            jne L004d1b73
    L004d1b31:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004d1b73
            mov ecx, 0x4b
            call PercentageChance
            test eax, eax
            je L004d1b73
            mov ax, word ptr [esi + 8]
            test al, 0x10
            jne L004d1b73
            mov ecx, dword ptr [gGoreLevel]
            test ecx, ecx
            jle L004d1b73
            mov ecx, dword ptr [esi]
            or al, 0x10
            mov word ptr [esi + 8], ax
            call GetCharacterActorPtr
            mov edx, eax
            mov ecx, offset gPed_slick
            call DoSpillage
    L004d1b73:
            test byte ptr [ebx + 0x14], 1
            je L004d1b8b
            mov eax, dword ptr [ebx]
            movsx edx, byte ptr [ebx + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov eax, dword ptr [eax + edx*8 + 4]
            jmp L004d1b92
    L004d1b8b:
            mov ecx, ebx
            call GetRootObject
    L004d1b92:
            mov ecx, 0x2c
            lea edx, [eax + 0x8c]
    L004d1b9d:
            mov esi, 3
    L004d1ba2:
            mov edi, dword ptr [eax]
            add ecx, 4
            add edx, 4
            dec esi
            mov edi, dword ptr [edi + ecx - 4]
            mov dword ptr [edx - 4], edi
            jne L004d1ba2
            cmp ecx, 0x50
            jl L004d1b9d
            mov ecx, dword ptr [eax + 0x19c]
            mov edi, dword ptr [esp + 0x20]
            or ch, 1
            mov dword ptr [eax + 0x19c], ecx
    L004d1bcc:
            cmp byte ptr [edi + 0x238], 5
            jne L004d1be1
            mov dword ptr [edi + 0x1a0], 0x40000
            jmp L004d1beb
    L004d1be1:
            mov dword ptr [edi + 0x1a0], 0x10000
    L004d1beb:
            mov ecx, edi
            mov dword ptr [edi + 0x1a4], 0x50000
            call ClearSplashes
    L004d1bfc:
            pop edi
            pop esi
            pop ebp
            mov eax, 1
            pop ebx
            add esp, 0x4c
            ret 4
            nop
            _emit 0xc9
            _emit 0x12
            _emit 0x4d
            _emit 0x00
            _emit 0xc9
            _emit 0x12
            _emit 0x4d
            _emit 0x00
            _emit 0xc9
            _emit 0x12
            _emit 0x4d
            _emit 0x00
            _emit 0xa2
            _emit 0x13
            _emit 0x4d
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x01
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x02
            _emit 0x05
            _emit 0x15
            _emit 0x4d
            _emit 0x00
            _emit 0x05
            _emit 0x15
            _emit 0x4d
            _emit 0x00
            _emit 0x05
            _emit 0x15
            _emit 0x4d
            _emit 0x00
            _emit 0xec
            _emit 0x15
            _emit 0x4d
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x01
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x03
            _emit 0x02
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
