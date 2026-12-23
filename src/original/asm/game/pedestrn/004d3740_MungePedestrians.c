/* Original assembly of MungePedestrians. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004d3740
void C2_NAKED C2_HOOK_FASTCALL MungePedestrians(void) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x3b8
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov ebp, eax
            mov eax, dword ptr [gPed_valium_left]
            xor ebx, ebx
            mov dword ptr [esp + 0x14], ebp
            cmp eax, ebx
            je L004d3779
            sub eax, dword ptr [gFrame_period]
            mov dword ptr [gPed_valium_left], eax
            jns L004d3779
            mov dword ptr [gPed_valium_left], ebx
    L004d3779:
            mov dword ptr [gCount_active_peds], ebx
            mov dword ptr [gPedestrians_in_sight], ebx
            call GetTotalTime
            mov edx, dword ptr [gPed_last_munging]
            xor ecx, ecx
            cmp eax, edx
            sete cl
            mov dword ptr [gPeds_already_munged], ecx
            call GetTotalTime
            mov edx, dword ptr [gLast_scare_time]
            mov dword ptr [gPed_last_munging], eax
            add edx, 0x12c
            mov dword ptr [esp + 0x44], ebx
            cmp ebp, edx
            jbe L004d37d8
            cmp dword ptr [gBlind_pedestrians], ebx
            jne L004d37d8
            cmp dword ptr [gPed_valium_left], ebx
            jne L004d37d8
            mov dword ptr [gLast_scare_time], ebp
            mov esi, 1
            jmp L004d37da
    L004d37d8:
            xor esi, esi
    L004d37da:
            mov eax, dword ptr [gPed_676914]
            mov dword ptr [esp + 0x68], esi
            cmp eax, ebx
            jne L004d392b
            mov eax, dword ptr [gPed_count]
            mov ecx, dword ptr [gPedestrian_array]
            xor edi, edi
            cmp eax, ebx
            jle L004d392b
            lea eax, [esp + 0x148]
            mov dword ptr [esp + 0x24], eax
            jmp L004d3811
    L004d380d:
            mov ebp, dword ptr [esp + 0x14]
    L004d3811:
            mov dx, word ptr [ecx + 8]
            test dl, 0x80
            jne L004d3913
            fld dword ptr [ecx + 0x1c]
            fsub dword ptr [gCamera_to_world+0x24]
            fabs
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gPed_process_distance]
            fnstsw ax
            test ah, 1
            je L004d386a
            fld dword ptr [ecx + 0x20]
            fsub dword ptr [gCamera_to_world+0x28]
            fabs
            fcomp dword ptr [gPed_process_distance_inner]
            fnstsw ax
            test ah, 1
            je L004d386a
            fld dword ptr [ecx + 0x24]
            fsub dword ptr [gCamera_to_world+0x2c]
            fabs
            fcomp dword ptr [gPed_process_distance]
            fnstsw ax
            test ah, 1
            jne L004d3891
    L004d386a:
            mov eax, dword ptr [ecx + 0xc]
            cmp eax, ebx
            je L004d3913
            mov eax, dword ptr [eax + 0x8c]
            cmp eax, ebx
            je L004d3913
            sub ebp, eax
            cmp ebp, 0x1d4c
            jae L004d3913
    L004d3891:
            test dl, 1
            jne L004d38df
            cmp dword ptr [gPed_nearness], ebx
            jne L004d38df
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gPed_popup_distance]
            fnstsw ax
            test ah, 0x41
            je L004d38df
            fld dword ptr [ecx + 0x20]
            fsub dword ptr [gCamera_to_world+0x28]
            fabs
            fcomp dword ptr [gPed_popup_distance_inner]
            fnstsw ax
            test ah, 0x41
            je L004d38df
            fld dword ptr [ecx + 0x24]
            fsub dword ptr [gCamera_to_world+0x2c]
            fabs
            fcomp dword ptr [gPed_popup_distance]
            fnstsw ax
            test ah, 0x41
            jne L004d3913
    L004d38df:
            mov eax, edx
            or al, 1
            cmp esi, ebx
            mov word ptr [ecx + 8], ax
            je L004d391a
            test al, 1
            je L004d391a
            cmp dword ptr [ecx + 0x10], ebx
            jne L004d391a
            cmp dword ptr [esp + 0x44], 0xa
            jge L004d391a
            mov eax, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x44]
            inc ebp
            mov dword ptr [eax], ecx
            add eax, 4
            mov dword ptr [esp + 0x44], ebp
            mov dword ptr [esp + 0x24], eax
            jmp L004d391a
    L004d3913:
            and edx, 0xfffffffe
            mov word ptr [ecx + 8], dx
    L004d391a:
            mov eax, dword ptr [gPed_count]
            inc edi
            add ecx, 0x54
            cmp edi, eax
            jl L004d380d
    L004d392b:
            mov eax, dword ptr [gPed_count]
            mov ebp, dword ptr [gPedestrian_array]
            cmp eax, ebx
            mov dword ptr [esp + 0x58], ebx
            jle L004d570f
            mov esi, dword ptr [esp + 0x14]
            xor ebx, ebx
            mov edi, 0xfffffffe
            jmp L004d395a
    L004d394f:
            mov esi, dword ptr [esp + 0x14]
            mov edi, 0xfffffffe
            xor ebx, ebx
    L004d395a:
            test byte ptr [ebp + 8], 1
            je L004d5539
            mov ecx, dword ptr [ebp]
            mov al, byte ptr [ecx + 4]
            test al, al
            jge L004d39dc
            cmp dword ptr [gPed_676914], ebx
            jne L004d39dc
            call MakeCharacterRenderable
            cmp eax, 1
            jne L004d3989
            and word ptr [ebp + 8], di
            jmp L004d56f5
    L004d3989:
            mov ecx, dword ptr [ebp]
            push ebx
            xor edx, edx
            call MakeCharacterCollideworthy
            cmp eax, 0x15
            jne L004d39aa
            mov ecx, dword ptr [ebp]
            call CharacterNoLongerRenderable
            and word ptr [ebp + 8], di
            jmp L004d56f5
    L004d39aa:
            mov eax, dword ptr [ebp]
            lea ecx, [eax + 0x8c]
            lea edx, [eax + 0xcc]
            push ecx
            push edx
            mov dl, byte ptr [eax + 5]
            lea ecx, [eax + 0xc0]
            mov al, byte ptr [eax + 4]
            push ecx
            push edx
            push -1
            push eax
            push -1
            push 1
            push ebx
            push 1
            xor dl, dl
            mov ecx, ebp
            call PipeSinglePedStatus
    L004d39dc:
            mov ecx, dword ptr [gPedestrians_in_sight]
            mov dword ptr [ebp + 0x50], ecx
            mov eax, dword ptr [gPed_676914]
            cmp eax, ebx
            mov dword ptr [gPedestrians_in_sight], ebp
            jne L004d3a06
            mov ax, word ptr [ebp + 8]
            test al, 0x20
            je L004d3a00
            or al, 0x40
            jmp L004d3a02
    L004d3a00:
            or al, 0x20
    L004d3a02:
            mov word ptr [ebp + 8], ax
    L004d3a06:
            fld dword ptr [ebp + 0x4c]
            fcomp dword ptr [gPedestrian_speed_factor]
            fnstsw ax
            test ah, 0x40
            jne L004d3a8e
            mov al, byte ptr [ebp + 4]
            test al, al
            jle L004d3a8e
            mov ecx, dword ptr [ebp]
            push ebx
            push ebx
            push ebx
            push 0xbf800000
            or edx, 0xffffffff
            call SetCharacterMove
            fld dword ptr [ebp + 0x4c]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d3a48
            mov ecx, dword ptr [ebp]
            call EnableOverallMovement
    L004d3a48:
            fld dword ptr [gPedestrian_speed_factor]
            fcomp dword ptr [gConst_replay_rate_zero]
            mov ecx, dword ptr [ebp]
            fnstsw ax
            test ah, 0x40
            jne L004d3a81
            movsx edx, word ptr [ecx + 0x1e]
            mov dword ptr [esp + 0x18], edx
            push ebx
            fild dword ptr [esp + 0x1c]
            push ebx
            push ebx
            push ecx
            or edx, 0xffffffff
            fdiv dword ptr [gPedestrian_speed_factor]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call SetCharacterMove
            jmp L004d3a86
    L004d3a81:
            call DisableOverallMovement
    L004d3a86:
            mov eax, dword ptr [gPedestrian_speed_factor]
            mov dword ptr [ebp + 0x4c], eax
    L004d3a8e:
            mov edx, dword ptr [gCount_active_peds]
            inc edx
            mov dword ptr [gCount_active_peds], edx
            mov eax, dword ptr [ebp + 0xc]
            cmp eax, ebx
            je L004d3aad
            cmp eax, offset gPed_cache_00694328
            jne L004d3bd2
    L004d3aad:
            cmp dword ptr [gPed_676914], ebx
            je L004d3abe
            mov dword ptr [ebp + 0xc], 0x694328
            jmp L004d3b20
    L004d3abe:
            mov ecx, dword ptr [esp + 0x14]
            xor esi, esi
            mov eax, offset gPed_cache_006944c0+0x74
            lea edi, [ecx + 1]
            xor ecx, ecx
    L004d3ace:
            cmp dword ptr [eax + 0x40], ebx
            je L004d3aec
            mov edx, dword ptr [eax]
            cmp edx, edi
            jae L004d3add
            mov edi, edx
            mov esi, ecx
    L004d3add:
            add eax, 0x12c
            inc ecx
            cmp eax, offset gNapalm_bolts+0x74
            jl L004d3ace
            jmp L004d3aff
    L004d3aec:
            lea eax, [ecx + ecx*2]
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            lea eax, [edx*4 + gPed_cache_006944c0]
            mov dword ptr [ebp + 0xc], eax
    L004d3aff:
            cmp ecx, 0x64
            jne L004d3b20
            lea eax, [esi + esi*2]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea eax, [eax*4 + gPed_cache_006944c0]
            mov dword ptr [ebp + 0xc], eax
            mov ecx, dword ptr [eax + 0xb4]
            mov dword ptr [ecx + 0xc], ebx
    L004d3b20:
            mov esi, dword ptr [ebp + 0xc]
            mov eax, dword ptr [esi + 0xb0]
            cmp eax, ebx
            je L004d3b36
            mov dword ptr [eax + 0x14], ebx
            mov dword ptr [esi + 0xb0], ebx
    L004d3b36:
            mov eax, dword ptr [ebp + 0x14]
            mov edi, dword ptr [ebp + 0xc]
            mov edx, dword ptr [eax + 4]
            cmp edx, ebx
            je L004d3b53
            mov ecx, dword ptr [eax]
            call IRandomBetween
            add eax, dword ptr [esp + 0x14]
            mov dword ptr [edi + 0x7c], eax
            jmp L004d3b56
    L004d3b53:
            mov dword ptr [edi + 0x7c], ebx
    L004d3b56:
            mov eax, dword ptr [esi + 0xc4]
            mov byte ptr [esi + 0x18], 0
            mov dword ptr [esi + 0x6c], ebx
            mov dword ptr [esi + 0x80], ebx
            mov byte ptr [esi + 0x19], 0
            mov dword ptr [esi + 0xc0], ebx
            mov dword ptr [esi + 0x1c], ebx
            mov word ptr [esi + 0x2e], bx
            mov byte ptr [esi + 0x21], 0
            mov dword ptr [esi + 0xa0], 0xffffffff
            mov dword ptr [esi + 0x9c], ebx
            mov dword ptr [esi + 0x88], ebx
            mov dword ptr [esi + 0x8c], ebx
            mov edx, dword ptr [gPed_spurting_period]
            and al, 0xfe
            mov dword ptr [esi + 0x84], edx
            mov dword ptr [esi + 0xc4], eax
            mov dword ptr [esi + 0x94], ebx
            mov dword ptr [esi + 0x90], ebx
            mov dword ptr [esi + 0x98], ebx
            add esi, 0x23
            xor eax, eax
            mov dword ptr [esi], eax
            mov dword ptr [esi + 4], eax
            mov word ptr [esi + 8], ax
            mov esi, dword ptr [esp + 0x14]
    L004d3bd2:
            mov edi, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [edi + 0xc4]
            mov dword ptr [edi + 0xb4], ebp
            and ecx, 0xfffffffd
            mov dword ptr [edi + 0x74], esi
            mov dword ptr [edi + 0xc4], ecx
            mov ecx, dword ptr [ebp]
            call GetCharacterMatrixPtr
            mov dword ptr [esp + 0x48], eax
            mov eax, dword ptr [gPed_676914]
            cmp eax, ebx
            jne L004d3e7d
            mov ecx, dword ptr [ebp]
            mov eax, dword ptr [ecx + 0x14]
            cmp eax, ebx
            je L004d3cd1
            test al, 1
            je L004d3c2a
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d3c2f
    L004d3c2a:
            call GetRootObject
    L004d3c2f:
            xor edx, edx
            mov ecx, eax
            call PHILGetObjectProperty
            fcomp dword ptr [gPed_gravity_multiplier]
            fnstsw ax
            test ah, 0x40
            jne L004d3ccd
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d3c64
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d3c69
    L004d3c64:
            call GetRootObject
    L004d3c69:
            fld dword ptr [gPed_gravity_multiplier]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ebx
            push eax
            call PHILSetObjectProperty
            mov eax, dword ptr [ebp]
            add esp, 0x10
            mov cl, byte ptr [eax + 6]
            test cl, cl
            jl L004d3ccd
            mov edx, dword ptr [eax]
            xor esi, esi
            mov ecx, dword ptr [edx + 0x28]
            mov dl, byte ptr [ecx + 0x29]
            test dl, dl
            jbe L004d3ccd
    L004d3c97:
            movsx eax, byte ptr [eax + 6]
            fld dword ptr [gPed_gravity_multiplier]
            mov ecx, dword ptr [ecx + 0x34]
            sub esp, 8
            mov edx, dword ptr [ecx + eax*8 + 4]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            mov eax, dword ptr [edx + esi*4]
            push ebx
            push eax
            call PHILSetObjectProperty
            mov eax, dword ptr [ebp]
            xor edx, edx
            add esp, 0x10
            inc esi
            mov ecx, dword ptr [eax]
            mov ecx, dword ptr [ecx + 0x28]
            mov dl, byte ptr [ecx + 0x29]
            cmp esi, edx
            jl L004d3c97
    L004d3ccd:
            mov esi, dword ptr [esp + 0x14]
    L004d3cd1:
            cmp dword ptr [gPed_676914], ebx
            jne L004d3e7d
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d3cf8
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d3cfd
    L004d3cf8:
            call GetRootObject
    L004d3cfd:
            cmp dword ptr [eax + 0x258], ebx
            je L004d3e26
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d3d24
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d3d29
    L004d3d24:
            call GetRootObject
    L004d3d29:
            mov eax, dword ptr [eax + 0x258]
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            je L004d3e26
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [eax + 0x98]
            cmp ecx, ebx
            jge L004d3d8e
            mov dword ptr [eax + 0x98], ebx
            mov ecx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [ecx + 0x98]
            lea eax, [eax + eax*2]
            lea edx, [eax + eax*8]
            mov eax, offset gNapalm_bolts+0x6c
            shl edx, 2
            sub eax, edx
            mov edx, 7
            lea ecx, [eax + 4]
    L004d3d7a:
            mov esi, dword ptr [ecx]
            add ecx, 4
            dec edx
            mov byte ptr [esi + 0x20], 1
            jne L004d3d7a
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [eax], ebx
            jmp L004d3db1
    L004d3d8e:
            jle L004d3db1
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [eax]
            movsx eax, byte ptr [eax + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov ecx, dword ptr [ecx + eax*8 + 4]
            call StopObjectSmokingInstantly
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [edx + 0x98], ebx
    L004d3db1:
            cmp dword ptr [edi + 0x94], ebx
            jne L004d3dbf
            mov dword ptr [edi + 0x94], esi
    L004d3dbf:
            mov al, byte ptr [ebp + 4]
            test al, al
            mov eax, dword ptr [ebp]
            mov edx, dword ptr [eax]
            movsx ecx, byte ptr [eax + 7]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x40]
            mov eax, dword ptr [edx + ecx*8]
            jle L004d3e0c
            cmp eax, 0x6e
            je L004d3df0
            push 5
            push esi
            push ebx
            push ebx
            push -1
            mov edx, 0x6e
            mov ecx, ebp
            call SetPedMove
    L004d3df0:
            mov edx, dword ptr [edi + 0x94]
            mov eax, esi
            sub eax, edx
            cmp eax, 0x7530
            jbe L004d3e2c
            xor edx, edx
            mov ecx, ebp
            call KillPedestrian
            jmp L004d3e2c
    L004d3e0c:
            cmp eax, 0x5e
            je L004d3e2c
            push 5
            push esi
            push ebx
            push ebx
            push -1
            mov edx, 0x5e
            mov ecx, ebp
            call SetPedMove
            jmp L004d3e2c
    L004d3e26:
            mov dword ptr [edi + 0x94], ebx
    L004d3e2c:
            mov eax, dword ptr [ebp + 0xc]
            mov eax, dword ptr [eax + 0x98]
            cmp eax, ebx
            jle L004d3e7d
            mov cl, byte ptr [ebp + 4]
            test cl, cl
            jle L004d3e7d
            cmp esi, eax
            jb L004d3e6f
            cmp dword ptr [gImmortal_peds], ebx
            jne L004d3e6f
            xor edx, edx
            mov ecx, ebp
            call KillPedestrian
            mov edx, esi
            mov ecx, ebp
            push 0x3f000000
            push ebx
            call DoPostElectricution
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [ecx + 0x98], ebx
            jmp L004d3e7d
    L004d3e6f:
            push ebx
            push ebx
            mov edx, 6
            mov ecx, ebp
            call MakePedNoise
    L004d3e7d:
            mov edx, dword ptr [ebp]
            test byte ptr [edx + 0x14], 4
            jne L004d4b5b
            mov eax, dword ptr [ebp + 0x10]
            xor ebx, ebx
            cmp eax, ebx
            je L004d3e9c
            cmp eax, 1
            jne L004d4b5b
    L004d3e9c:
            mov ecx, dword ptr [gPed_676914]
            cmp ecx, ebx
            je L004d3eb4
            cmp dword ptr [gBOOL_00744804], ebx
            je L004d4b5b
            xor ebx, ebx
    L004d3eb4:
            mov eax, dword ptr [ebp + 0xc]
            cmp eax, ebx
            je L004d3ffd
            cmp dword ptr [eax + 0x80], ebx
            je L004d3ffd
            cmp ecx, ebx
            je L004d3f3f
            call ARGetReplayRate
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            je L004d3f3f
            mov eax, dword ptr [gFrame_period]
            mov esi, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0xbc], eax
            mov dword ptr [esp + 0xc0], ebx
            fild qword ptr [esp + 0xbc]
            mov ecx, dword ptr [esi + 0x80]
            mov dword ptr [esp + 0x90], ebx
            mov dword ptr [esp + 0x8c], ecx
            fmul dword ptr [esi + 0xb8]
            fiadd dword ptr [esp + 0x8c]
            call _ftol
            mov dword ptr [esi + 0x80], eax
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [eax + 0x80]
            cmp ecx, 0x64
            jb L004d3fa3
            mov ecx, 0x64
            jmp L004d3f9d
    L004d3f3f:
            mov esi, dword ptr [ebp + 0xc]
            mov eax, dword ptr [gFrame_period]
            mov dword ptr [esp + 0xa0], ebx
            mov dword ptr [esp + 0xac], eax
            mov edx, dword ptr [esi + 0x80]
            mov dword ptr [esp + 0xb0], ebx
            mov dword ptr [esp + 0x9c], edx
            fild qword ptr [esp + 0x9c]
            fild qword ptr [esp + 0xac]
            fmul dword ptr [esi + 0xb8]
            fsubp st(1), st(0)
            call _ftol
            mov dword ptr [esi + 0x80], eax
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [eax + 0x80]
            cmp ecx, 0x1e
            ja L004d3fa3
            mov ecx, 0x1e
    L004d3f9d:
            mov dword ptr [eax + 0x80], ebx
    L004d3fa3:
            fld dword ptr [gPedestrian_speed_factor]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004d3fcd
            mov dword ptr [esp + 0x7c], ecx
            mov dword ptr [esp + 0x80], ebx
            fild qword ptr [esp + 0x7c]
            fdiv dword ptr [gPedestrian_speed_factor]
            jmp L004d3fe2
    L004d3fcd:
            mov dword ptr [esp + 0xa4], ecx
            mov dword ptr [esp + 0xa8], ebx
            fild qword ptr [esp + 0xa4]
    L004d3fe2:
            mov ecx, dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x10]
            push ecx
            mov ecx, dword ptr [ebp]
            push ebx
            push ebx
            push edx
            or edx, 0xffffffff
            call SetCharacterMoveAR
    L004d3ffd:
            and byte ptr [ebp + 8], 0xf9
            mov edi, dword ptr [gCount_changed_points]
            xor esi, esi
            cmp edi, ebx
            je L004d406f
            xor edx, edx
            cmp edi, ebx
            jle L004d406f
            mov ecx, offset gChanged_points+0x4
    L004d4018:
            fld dword ptr [ebp + 0x20]
            fld dword ptr [ebp + 0x1c]
            fsub dword ptr [ecx - 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fld dword ptr [ebp + 0x24]
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp qword ptr [gMatchDouble_0058ab58]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004d406a
            inc edx
            add ecx, 0xc
            cmp edx, edi
            jl L004d4018
            jmp L004d406f
    L004d406a:
            mov esi, 1
    L004d406f:
            mov edx, dword ptr [gBOOL_00744804]
            mov edi, dword ptr [esp + 0x14]
            mov eax, esi
            push edi
            or eax, edx
            lea ecx, [esp + 0xec]
            push eax
            lea edx, [esp + 0x34]
            push ecx
            push edx
            lea edx, [esp + 0x7c]
            mov ecx, ebp
            call RecacheAndSetFace
            cmp eax, ebx
            mov dword ptr [esp + 0x1c], eax
            jne L004d40c4
            mov eax, dword ptr [gBOOL_00744804]
            push edi
            or esi, eax
            lea eax, [esp + 0xec]
            push esi
            lea ecx, [esp + 0x34]
            push eax
            push ecx
            lea edx, [esp + 0x7c]
            mov ecx, ebp
            call RecacheAndSetFace
            mov dword ptr [esp + 0x1c], eax
    L004d40c4:
            cmp dword ptr [esp + 0x6c], ebx
            je L004d4277
            mov eax, dword ptr [ebp + 0x10]
            cmp eax, 3
            je L004d4277
            cmp eax, 6
            je L004d4277
            cmp eax, 5
            je L004d4277
            mov edx, dword ptr [esp + 0x48]
            mov ecx, dword ptr [ebp]
            fld dword ptr [edx + 0x28]
            fsub dword ptr [esp + 0xec]
            xor edx, edx
            fstp dword ptr [esp + 0x18]
            call GetClearanceFromCharacterInstance
            fsubr dword ptr [esp + 0x18]
            cmp dword ptr [ebp + 0x10], 3
            fstp dword ptr [esp + 0x18]
            je L004d41eb
            mov esi, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0x30]
            cmp ecx, ebx
            je L004d4154
            mov eax, dword ptr [ebp]
            fld dword ptr [esp + 0x18]
            mov edx, dword ptr [eax]
            fld dword ptr [edx + 0x50]
            fsub qword ptr [gMatchDouble_0058ab60]
            fcompp
            fnstsw ax
            test ah, 1
            jne L004d4154
            fld dword ptr [ecx + 0x38]
            fcomp dword ptr [gPed_cos_max_slope]
            fnstsw ax
            test ah, 0x41
            je L004d41eb
    L004d4154:
            mov ax, word ptr [ebp + 8]
            test al, 0x40
            jne L004d41a1
            test al, 0x80
            jne L004d56f5
            push offset gZero_v__car
            lea edx, [ebp + 0x1c]
            mov ecx, ebp
            call PipeSinglePedPos
            or byte ptr [ebp + 8], 0x80
            mov dword ptr [gPipe_halted_ped_status], 1
            mov eax, dword ptr [ebp]
            push ebx
            push eax
            call SetCharacterPhysicsLevelAR
            mov ecx, dword ptr [ebp]
            add esp, 8
            call CharacterNoLongerRenderable
            mov dword ptr [gPipe_halted_ped_status], ebx
            jmp L004d56ee
    L004d41a1:
            mov dword ptr [esi + 0x30], ebx
            mov ecx, dword ptr [ebp]
            mov edx, dword ptr [ecx]
            push edx
            push ebp
            push offset gMatchFloat_0065e6dc
            call dr_dprintf
            mov eax, dword ptr [ebp + 0xc]
            add esp, 0xc
            mov dword ptr [eax + 0x6c], ebx
            mov ecx, dword ptr [ebp]
            push 5
            push ecx
            call SetCharacterPhysicsLevelAR
            add esp, 8
            mov edx, 0x48
            mov ecx, ebp
            push 3
            push edi
            push ebx
            push ebx
            push -1
            call SetPedMove
            mov dword ptr [ebp + 0x10], 3
            jmp L004d427b
    L004d41eb:
            mov esi, dword ptr [ebp]
            mov ecx, esi
            call GetCharacterMatrixPtr
            add eax, 0x24
            push 1
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0xc8], edx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [esp + 0xcc], ecx
            mov ecx, esi
            mov edx, dword ptr [eax + 8]
            mov dword ptr [esp + 0xd0], edx
            lea edx, [esp + 0xec]
            call SetCharacterPosition
            test byte ptr [esi + 0x14], 4
            jne L004d4248
            mov ecx, esi
            call GetCharacterMatrixPtr
            mov ecx, dword ptr [esi + 0xe4]
            add eax, 0x24
            push eax
            lea edx, [esp + 0xc8]
            call PipeSinglePedPos
    L004d4248:
            mov eax, dword ptr [ebp + 0xc]
            cmp dword ptr [eax + 0x6c], ebx
            je L004d425d
            mov dword ptr [eax + 0x6c], ebx
            mov edx, dword ptr [ebp + 0xc]
            push edi
            push ebx
            add edx, 0x54
            jmp L004d4268
    L004d425d:
            mov edx, dword ptr [ebp]
            push edi
            push ebx
            add edx, 0xc0
    L004d4268:
            mov ecx, ebp
            call SetPedXZDirection
            mov dword ptr [esp + 0x2c], 1
    L004d4277:
            mov esi, dword ptr [esp + 0x1c]
    L004d427b:
            mov eax, dword ptr [ebp]
            test byte ptr [eax + 0x14], 4
            jne L004d4b5b
            mov al, byte ptr [ebp + 4]
            test al, al
            jle L004d4b5b
            mov eax, dword ptr [gBOOL_00744804]
            test eax, eax
            je L004d42a7
            mov eax, 1
            mov dword ptr [esp + 0x2c], eax
            jmp L004d42ab
    L004d42a7:
            mov eax, dword ptr [esp + 0x2c]
    L004d42ab:
            test eax, eax
            jne L004d42f8
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [ebp + 0xc]
            fld dword ptr [eax + 0xc8]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [eax + 0xc4]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [eax + 0xc0]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0xc]
            faddp st(1), st(0)
            fcomp qword ptr [gMatchDouble_0058ab68]
            fnstsw ax
            test ah, 1
            je L004d42ee
            mov eax, 1
            jmp L004d42f0
    L004d42ee:
            xor eax, eax
    L004d42f0:
            test eax, eax
            mov dword ptr [esp + 0x2c], eax
            je L004d4318
    L004d42f8:
            mov eax, dword ptr [esi + 0x30]
            test eax, eax
            je L004d4b5b
            mov ecx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [ecx + 0x6c]
            test eax, eax
            jne L004d4318
            xor edx, edx
            mov ecx, ebp
            call RescanPedProximity
            fstp st(0)
    L004d4318:
            mov eax, dword ptr [esi + 0x30]
            test eax, eax
            je L004d4b5b
            mov edi, dword ptr [ebp]
            mov eax, dword ptr [edi]
            movsx edx, byte ptr [edi + 7]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x40]
            mov ecx, dword ptr [eax + edx*8 + 4]
            mov al, byte ptr [ecx + 0x2a]
            test al, al
            jne L004d4b5b
            mov esi, dword ptr [ebp + 0xc]
            xor ebx, ebx
            cmp dword ptr [esi + 0x6c], ebx
            je L004d45d9
            mov eax, dword ptr [esi + 0x70]
            mov edx, dword ptr [esp + 0x14]
            cmp edx, eax
            jb L004d448b
            mov dword ptr [esi + 0x6c], ebx
            mov esi, dword ptr [ebp]
            mov edi, dword ptr [ebp + 0xc]
            mov al, byte ptr [esi + 0x14]
            add edi, 0x48
            test al, 1
            je L004d4383
            mov edx, dword ptr [esi]
            movsx ecx, byte ptr [esi + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov ebx, dword ptr [edx + ecx*8 + 4]
            jmp L004d438c
    L004d4383:
            mov ecx, esi
            call GetRootObject
            mov ebx, eax
    L004d438c:
            mov eax, dword ptr [gPed_676914]
            mov dword ptr [esp + 0x10], ebx
            test eax, eax
            je L004d43a6
            mov eax, dword ptr [gBOOL_00744804]
            test eax, eax
            je L004d45c9
    L004d43a6:
            test byte ptr [esi + 0x14], 4
            jne L004d43ec
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004d43ec
            mov ebx, dword ptr [esi + 0xe4]
            mov edx, dword ptr [gPedestrian_array]
            mov ecx, ebx
            mov eax, 0x30c30c31
            sub ecx, edx
            imul ecx
            sar edx, 4
            mov eax, edx
            mov ecx, edx
            movsx edx, word ptr [ebx + 6]
            shr eax, 0x1f
            add ecx, eax
            shl edx, 0x10
            or ecx, edx
            mov edx, edi
            call PipeSinglePedDir
            mov ebx, dword ptr [esp + 0x10]
    L004d43ec:
            lea eax, [esi + 0xcc]
            mov edx, edi
            push eax
            mov ecx, esi
            call SetCharacterDirection
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004d45c9
            mov edx, dword ptr [ebx]
            push 0x3f333333
            add edx, 0x2c
            lea ecx, [ebx + 0x8c]
            call OrientationChanged
            test eax, eax
            je L004d45c9
            test byte ptr [esi + 0x14], 1
            je L004d443e
            mov eax, dword ptr [esi]
            movsx edx, byte ptr [esi + 5]
            mov ecx, dword ptr [eax + 0x28]
            mov eax, dword ptr [ecx + 0x38]
            mov eax, dword ptr [eax + edx*8 + 4]
            jmp L004d4445
    L004d443e:
            mov ecx, esi
            call GetRootObject
    L004d4445:
            mov ecx, 0x2c
            lea edx, [eax + 0x8c]
    L004d4450:
            mov esi, 3
    L004d4455:
            mov edi, dword ptr [eax]
            add ecx, 4
            add edx, 4
            dec esi
            mov edi, dword ptr [ecx + edi - 4]
            mov dword ptr [edx - 4], edi
            jne L004d4455
            cmp ecx, 0x50
            jl L004d4450
            mov ecx, dword ptr [eax + 0x19c]
            xor edx, edx
            or ch, 1
            mov dword ptr [eax + 0x19c], ecx
            mov ecx, ebp
            call RescanPedProximity
            fstp st(0)
            jmp L004d4733
    L004d448b:
            mov ecx, dword ptr [esi + 0x6c]
            mov dword ptr [esp + 0x98], ebx
            sub edx, ecx
            sub eax, ecx
            mov dword ptr [esp + 0x94], edx
            mov dword ptr [esp + 0xb4], eax
            fild qword ptr [esp + 0x94]
            mov dword ptr [esp + 0xb8], ebx
            fild qword ptr [esp + 0xb4]
            fld dword ptr [gFLOAT_0058a9d8]
            fld dword ptr [esi + 0x54]
            fxch st(2)
            fdivp st(3), st(0)
            fsub st(0), st(2)
            fld dword ptr [esi + 0x60]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(1)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fld dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x58]
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x74]
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x5c]
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x78]
            mov al, byte ptr [edi + 0x14]
            fstp st(0)
            test al, 1
            fstp st(0)
            je L004d4523
            mov ecx, dword ptr [edi]
            movsx eax, byte ptr [edi + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov edx, dword ptr [ecx + eax*8 + 4]
            mov dword ptr [esp + 0x10], edx
            jmp L004d4530
    L004d4523:
            mov ecx, edi
            call GetRootObject
            mov dword ptr [esp + 0x10], eax
            xor ebx, ebx
    L004d4530:
            cmp dword ptr [gPed_676914], ebx
            je L004d4544
            cmp dword ptr [gBOOL_00744804], ebx
            je L004d45c9
    L004d4544:
            test byte ptr [edi + 0x14], 4
            jne L004d458a
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004d458a
            mov esi, dword ptr [edi + 0xe4]
            mov edx, dword ptr [gPedestrian_array]
            mov ecx, esi
            mov eax, 0x30c30c31
            sub ecx, edx
            lea ebx, [esp + 0x70]
            imul ecx
            sar edx, 4
            mov eax, edx
            mov ecx, edx
            movsx edx, word ptr [esi + 6]
            shr eax, 0x1f
            add ecx, eax
            shl edx, 0x10
            or ecx, edx
            mov edx, ebx
            call PipeSinglePedDir
    L004d458a:
            lea eax, [edi + 0xcc]
            lea edx, [esp + 0x70]
            push eax
            mov ecx, edi
            call SetCharacterDirection
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004d45c9
            mov eax, dword ptr [esp + 0x10]
            push 0x3f333333
            mov edx, dword ptr [eax]
            lea ecx, [eax + 0x8c]
            add edx, 0x2c
            call OrientationChanged
            test eax, eax
            je L004d45c9
            mov ecx, edi
            call AssertRootObjectsMatrix
    L004d45c9:
            xor edx, edx
            mov ecx, ebp
            call RescanPedProximity
            fstp st(0)
            jmp L004d4733
    L004d45d9:
            mov eax, dword ptr [esi + 0x7c]
            cmp eax, ebx
            je L004d4733
            cmp dword ptr [esp + 0x14], eax
            jb L004d4733
            mov eax, dword ptr [ebp + 0x14]
            mov edx, dword ptr [eax + 4]
            test edx, edx
            je L004d4608
            mov ecx, dword ptr [eax]
            call IRandomBetween
            add eax, dword ptr [esp + 0x14]
            mov dword ptr [esi + 0x7c], eax
            jmp L004d460f
    L004d4608:
            mov dword ptr [esi + 0x7c], 0
    L004d460f:
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            push offset y_unit_vector
            je L004d4637
            mov eax, dword ptr [ebp + 0x14]
            xor edx, edx
            mov ecx, 0x71c
            mov dx, word ptr [eax + 0x10]
            call IRandomBetween
            jmp L004d464e
    L004d4637:
            mov edx, dword ptr [ebp + 0x14]
            xor eax, eax
            mov ecx, 0x71c
            mov ax, word ptr [edx + 0x10]
            mov edx, eax
            call IRandomBetween
            neg eax
    L004d464e:
            lea ecx, [esp + 0x11c]
            push eax
            push ecx
            call BrMatrix34Rotate
            mov eax, dword ptr [ebp]
            add esp, 0xc
            lea edx, [esp + 0x118]
            lea ecx, [esp + 0x100]
            fld dword ptr [eax + 0xc0]
            fstp dword ptr [esp + 0xd0]
            mov dword ptr [esp + 0xd4], 0
            push edx
            fld dword ptr [eax + 0xc8]
            lea eax, [esp + 0xd4]
            push eax
            push ecx
            fstp dword ptr [esp + 0xe4]
            call BrMatrix34ApplyV
            mov eax, dword ptr [ebp]
            mov esi, dword ptr [ebp + 0xc]
            mov ebx, dword ptr [esp + 0x20]
            mov ecx, 0x4b
            mov edx, dword ptr [eax + 0xc0]
            lea edi, [esp + 0x17c]
            rep movsd
            mov dword ptr [esp + 0xe8], edx
            mov ecx, dword ptr [eax + 0xc4]
            add esp, 0xc
            mov dword ptr [esp + 0xe0], ecx
            mov edx, dword ptr [eax + 0xc8]
            mov ecx, ebp
            mov dword ptr [esp + 0xe4], edx
            push ebx
            push 0x3f800000
            lea edx, [esp + 0x108]
            call SetPedXZDirection
            lea edx, [esp + 0x100]
            mov ecx, ebp
            call RescanPedProximity
            mov edi, dword ptr [ebp + 0xc]
            fstp st(0)
            mov al, byte ptr [edi + 0x18]
            test al, al
            je L004d4733
            mov ecx, 0x4b
            lea esi, [esp + 0x170]
            rep movsd
            push ebx
            push 0
            lea edx, [esp + 0xe4]
            mov ecx, ebp
            call SetPedXZDirection
    L004d4733:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, ebp
            call PedScanForObjects
            mov eax, dword ptr [ebp + 0xc]
            mov cl, byte ptr [eax + 0x18]
            test cl, cl
            je L004d4b5b
            mov ecx, dword ptr [ebp]
            call GetCharacterMatrixPtr
            fld dword ptr [eax + 0x28]
            mov ecx, dword ptr [ebp + 0xc]
            fld dword ptr [eax + 0x24]
            fsub dword ptr [ecx + 0x3c]
            fxch st(1)
            fsub dword ptr [ecx + 0x40]
            fld dword ptr [eax + 0x2c]
            fsub dword ptr [ecx + 0x44]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gPed_min_dist_avoid_collisions_squared]
            fnstsw ax
            test ah, 1
            je L004d4b4a
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gPed_reach_squared]
            fnstsw ax
            test ah, 0x41
            jne L004d4807
            push 0x3f800000
            push 0x3f333333
            call FRandomBetween
            fld dword ptr [gPed_reach_squared]
            fld dword ptr [esp + 0x20]
            fsqrt
            fxch st(1)
            fsqrt
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fsubp st(1), st(0)
            fmulp st(1), st(0)
            fst dword ptr [esp + 0x40]
            fcomp qword ptr [gPed_kill_relative_speed_ratio]
            fnstsw ax
            test ah, 0x41
            jne L004d480f
            mov dword ptr [esp + 0x40], 0x3f000000
            jmp L004d480f
    L004d4807:
            mov dword ptr [esp + 0x40], 0
    L004d480f:
            mov ecx, dword ptr [ebp + 0xc]
            cmp byte ptr [ecx + 0x18], 1
            jne L004d485b
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            jne L004d484f
            mov eax, dword ptr [gBlind_pedestrians]
            test eax, eax
            jne L004d484f
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d485b
            cmp dword ptr [ebp + 0x10], 1
            jne L004d485b
            mov ecx, 0x64
            call PercentageChance
            test eax, eax
            je L004d485b
    L004d484f:
            mov edx, dword ptr [ebp + 0xc]
            mov byte ptr [edx + 0x18], 0
            jmp L004d4b5b
    L004d485b:
            mov eax, dword ptr [gPeds_suicidal]
            test eax, eax
            je L004d4871
            mov eax, dword ptr [ebp + 0xc]
            test byte ptr [eax + 0x18], 4
            jne L004d4b5b
    L004d4871:
            mov eax, dword ptr [ebp + 0xc]
            cmp byte ptr [eax + 0x18], 4
            jne L004d48aa
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [eax + 0x90]
            cmp ecx, edx
            jb L004d4b5b
            mov edx, 0x1f4
            mov ecx, 0xc8
            call IRandomBetween
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [ebp + 0xc]
            add eax, ecx
            mov dword ptr [edx + 0x90], eax
    L004d48aa:
            mov ecx, dword ptr [ebp + 0xc]
            fld dword ptr [ecx + 0x30]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d48e1
            fld dword ptr [ecx + 0x34]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d48e1
            fld dword ptr [ecx + 0x38]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d48e1
            xor esi, esi
            jmp L004d48e6
    L004d48e1:
            mov esi, 1
    L004d48e6:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d491a
            mov eax, dword ptr [ecx + 0xa4]
            mov dword ptr [esp + 0x4c], eax
            mov edx, dword ptr [ecx + 0xa8]
            mov dword ptr [esp + 0x50], edx
            mov eax, dword ptr [ecx + 0xac]
            mov dword ptr [esp + 0x54], eax
            jmp L004d4a2d
    L004d491a:
            mov eax, dword ptr [ebp]
            lea edx, [ecx + 0xa4]
            fld dword ptr [ecx + 0xa8]
            fld dword ptr [eax + 0xc4]
            fld dword ptr [eax + 0xc8]
            fld dword ptr [ecx + 0xac]
            _emit 0xd9
        _emit 0x02
            fxch st(3)
            fmulp st(4), st(0)
            lea ecx, [eax + 0xc0]
            fmulp st(1), st(0)
            faddp st(2), st(0)
            _emit 0xd8
        _emit 0x09
            faddp st(1), st(0)
            fabs
            fcomp qword ptr [gMatchDouble_0058ab70]
            fnstsw ax
            test ah, 0x41
            jne L004d498d
            mov ecx, 0x32
            mov dword ptr [esp + 0x30], 0
            call PercentageChance
            neg eax
            sbb eax, eax
            mov dword ptr [esp + 0x38], 0
            and al, 0xfe
            inc eax
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x34]
            jmp L004d4997
    L004d498d:
            push ecx
            lea ecx, [esp + 0x34]
            call DRVector3SafeCross
    L004d4997:
            mov ecx, dword ptr [ebp + 0xc]
            lea edx, [esp + 0x30]
            add ecx, 0xa4
            push ecx
            lea ecx, [esp + 0x50]
            call DRVector3SafeCross
            test esi, esi
            je L004d4a2d
            mov ecx, dword ptr [ebp + 0xc]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x30]
            fld dword ptr [ecx + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x50]
            fxch st(1)
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [esp + 0x54]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 1
            je L004d4a2d
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a9c8]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            add ecx, 0xa4
            lea edx, [esp + 0x30]
            push ecx
            lea ecx, [esp + 0x50]
            fstp dword ptr [esp + 0x3c]
            call DRVector3SafeCross
    L004d4a2d:
            mov edx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x40]
            push edx
            push ebx
            lea edx, [esp + 0x54]
            mov ecx, ebp
            call SetPedXZDirection
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [eax + 0xa4]
            mov dword ptr [esp + 0xf4], ecx
            mov edx, dword ptr [eax + 0xa8]
            mov dword ptr [esp + 0xf8], edx
            mov eax, dword ptr [eax + 0xac]
            lea edx, [esp + 0x4c]
            mov ecx, ebp
            mov dword ptr [esp + 0xfc], eax
            call RescanPedProximity
            mov ecx, dword ptr [ebp + 0xc]
            fstp dword ptr [esp + 0x18]
            mov al, byte ptr [ecx + 0x18]
            test al, al
            je L004d4b5b
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004d4b5b
            fld dword ptr [esp + 0x30]
            fmul dword ptr [gFLOAT_0058a9c8]
            lea edx, [esp + 0xf4]
            lea ecx, [esp + 0x10c]
            push edx
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fmul dword ptr [gFLOAT_0058a9c8]
            fstp dword ptr [esp + 0x3c]
            call DRVector3SafeCross
            lea edx, [esp + 0x10c]
            mov ecx, ebp
            mov eax, dword ptr [esp + 0x14]
            push eax
            push ebx
            call SetPedXZDirection
            mov esi, dword ptr [ebp + 0xc]
            mov ecx, 0x4b
            lea edi, [esp + 0x29c]
            lea edx, [esp + 0x10c]
            rep movsd
            mov ecx, ebp
            call RescanPedProximity
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            je L004d4b5b
            mov edi, dword ptr [ebp + 0xc]
            mov ecx, 0x4b
            lea esi, [esp + 0x29c]
            lea edx, [esp + 0x4c]
            rep movsd
            mov ecx, dword ptr [esp + 0x14]
            push ecx
            push ebx
            mov ecx, ebp
            call SetPedXZDirection
            mov edx, dword ptr [ebp + 0xc]
            xor eax, eax
            mov dword ptr [edx + 0xc], eax
            jmp L004d4b4f
    L004d4b4a:
            xor eax, eax
            mov dword ptr [ecx + 0xc], eax
    L004d4b4f:
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [ecx + 0x10], eax
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [edx + 0x14], eax
    L004d4b5b:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004d4d52
            mov ecx, dword ptr [ebp]
            mov eax, dword ptr [ecx + 0x14]
            test al, 4
            jne L004d4d52
            test al, 1
            je L004d4b8c
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d4b91
    L004d4b8c:
            call GetRootObject
    L004d4b91:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004d4d52
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d4bba
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d4bbf
    L004d4bba:
            call GetRootObject
    L004d4bbf:
            mov eax, dword ptr [eax + 0x258]
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            je L004d4d52
            fld dword ptr [gGravity_multiplier]
            fcomp qword ptr [gPed_kill_min_height]
            fnstsw ax
            test ah, 0x40
            je L004d4d52
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d4c0e
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d4c13
    L004d4c0e:
            call GetRootObject
    L004d4c13:
            fld dword ptr [eax + 0x254]
            fcomp qword ptr [gPed_kill_min_height]
            fnstsw ax
            test ah, 0x40
            je L004d4d52
            mov eax, dword ptr [ebp + 0xc]
            push 5
            mov dword ptr [eax + 0x6c], 0
            mov ecx, dword ptr [ebp]
            push ecx
            call SetCharacterPhysicsLevelAR
            mov ecx, dword ptr [ebp]
            add esp, 8
            test byte ptr [ecx + 0x14], 1
            je L004d4c5d
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov esi, dword ptr [edx + ecx*8 + 4]
            jmp L004d4c64
    L004d4c5d:
            call GetRootObject
            mov esi, eax
    L004d4c64:
            push 0x3f800000
            call SRandomPosNeg
            fstp dword ptr [esi + 0x74]
            push 0x3f800000
            call SRandomPosNeg
            fstp dword ptr [esi + 0x78]
            push 0x3f800000
            call SRandomPosNeg
            fstp dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x78]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fadd dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fsqrt
            fst dword ptr [esp + 0x18]
            fdivr dword ptr [gMatchFloat_0058aaa4]
            fmul dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x24]
            fxch st(3)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esi + 0x74]
            fadd dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x74]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x18]
            fdivr dword ptr [gMatchFloat_0058aaa4]
            fxch st(2)
            fmulp st(2), st(0)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fstp dword ptr [esi + 0x78]
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esp + 0x28]
            fsqrt
            fstp st(1)
            fdivr dword ptr [gMatchFloat_0058aaa4]
            fmul dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
    L004d4d52:
            mov eax, dword ptr [ebp]
            mov edx, dword ptr [eax]
            movsx ecx, byte ptr [eax + 7]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x40]
            mov eax, dword ptr [edx + ecx*8]
            mov ecx, dword ptr [gDrunk_pedestrians]
            test ecx, ecx
            je L004d4d75
            mov ecx, 4
            jmp L004d4d95
    L004d4d75:
            mov ecx, dword ptr [gDancing_peds]
            test ecx, ecx
            je L004d4d86
            mov ecx, 3
            jmp L004d4d95
    L004d4d86:
            mov ecx, dword ptr [gPanicking_peds]
            test ecx, ecx
            je L004d4dbf
            mov ecx, 5
    L004d4d95:
            mov edx, eax
            shl edx, 3
            sub edx, eax
            add edx, ecx
            mov edx, dword ptr [edx*4 + gPed_move_fsm+0x4]
            cmp eax, edx
            je L004d4de9
            mov esi, dword ptr [esp + 0x14]
            push -1
            push esi
            push 0
            push 0
            push -1
            mov ecx, ebp
            call SetPedMove
            jmp L004d4ded
    L004d4dbf:
            cmp eax, 0x70
            je L004d4dce
            cmp eax, 0x1f
            je L004d4dce
            cmp eax, 0x6f
            jne L004d4de9
    L004d4dce:
            mov esi, dword ptr [esp + 0x14]
            push -1
            push esi
            push 0
            push 0
            push -1
            mov edx, 0x1e
            mov ecx, ebp
            call SetPedMove
            jmp L004d4ded
    L004d4de9:
            mov esi, dword ptr [esp + 0x14]
    L004d4ded:
            mov ecx, dword ptr [ebp]
            push 0
            mov edx, esi
            call MungeCharacterAnimation
            mov eax, dword ptr [ebp]
            test byte ptr [eax + 0x14], 4
            jne L004d4ec5
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 0x28]
            movsx ecx, byte ptr [eax + 5]
            mov edx, dword ptr [edx + 0x38]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            test ecx, ecx
            je L004d4ec5
            mov eax, dword ptr [eax + 0xd8]
            mov dword ptr [ecx + 0x68], eax
            mov edx, dword ptr [ebp]
            mov eax, dword ptr [edx + 0xdc]
            mov dword ptr [ecx + 0x6c], eax
            mov edx, dword ptr [ebp]
            mov eax, dword ptr [edx + 0xe0]
            mov dword ptr [ecx + 0x70], eax
            mov al, byte ptr [ebp + 4]
            test al, al
            jg L004d4ec5
            cmp dword ptr [ebp + 0x10], 6
            jne L004d4ec5
            mov ecx, dword ptr [ebp]
            mov eax, dword ptr [ecx]
            movsx edx, byte ptr [ecx + 7]
            mov eax, dword ptr [eax + 0x28]
            mov eax, dword ptr [eax + 0x40]
            cmp dword ptr [eax + edx*8], 0x71
            je L004d4ec5
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004d4e7b
            cmp word ptr [ecx + 0x1e], 0
            je L004d4e95
    L004d4e7b:
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            je L004d4ec5
            cmp word ptr [ecx + 0x1e], 0
            je L004d4ec5
    L004d4e95:
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gConst_replay_rate_zero]
            push esi
            push 0
            push 0
            fnstsw ax
            test ah, 0x40
            jne L004d4ebb
            fld dword ptr [gMutant_speed]
            push ecx
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            jmp L004d4ebd
    L004d4ebb:
            push 0
    L004d4ebd:
            or edx, 0xffffffff
            call SetCharacterMoveAR
    L004d4ec5:
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [eax + 0x24]
            mov dword ptr [ebp + 0x1c], ecx
            mov edx, dword ptr [eax + 0x28]
            mov dword ptr [ebp + 0x20], edx
            mov eax, dword ptr [eax + 0x2c]
            mov dword ptr [ebp + 0x24], eax
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004d56f5
            mov eax, dword ptr [ebp + 0xc]
            test eax, eax
            je L004d4fdd
            mov ecx, dword ptr [eax + 0x1c]
            test ecx, ecx
            je L004d4fdd
            mov ecx, dword ptr [eax + 0x78]
            mov edx, dword ptr [esp + 0x14]
            add ecx, 0x7d
            cmp edx, ecx
            jbe L004d4fdd
            mov cl, byte ptr [eax + 0x1a]
            inc cl
            mov byte ptr [eax + 0x1a], cl
            mov eax, dword ptr [ebp + 0xc]
            mov edx, dword ptr [eax + 0x1c]
            mov cl, byte ptr [eax + 0x1a]
            cmp cl, byte ptr [edx]
            jb L004d4f29
            mov byte ptr [eax + 0x1a], 1
    L004d4f29:
            mov eax, dword ptr [ebp + 0xc]
            xor edx, edx
            mov dl, byte ptr [eax + 0x1a]
            mov ecx, dword ptr [eax + 0x1c]
            cmp byte ptr [edx + ecx + 1], 0x63
            jne L004d4f47
            mov dword ptr [eax + 0x1c], 0
            jmp L004d4fdd
    L004d4f47:
            mov edx, dword ptr [esp + 0x14]
            xor ebx, ebx
            mov dword ptr [eax + 0x78], edx
            mov cl, byte ptr [ebp + 4]
            mov eax, dword ptr [ebp + 0xc]
            mov esi, dword ptr [ebp]
            test cl, cl
            mov edx, dword ptr [eax + 0x1c]
            setle bl
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x1a]
            xor eax, eax
            mov al, byte ptr [edx + ecx + 1]
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x28], eax
            mov al, byte ptr [esi + 4]
            mov edx, dword ptr [ecx + 0x28]
            test al, al
            movsx edi, byte ptr [edx + 0x4d]
            jl L004d4fdd
            test edi, edi
            push ebx
            mov ecx, esi
            jge L004d4fac
            call GetCharacterModelSet
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, edi
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, esi
            mov edx, dword ptr [esp + 0x28]
            push ebx
            call SetCharacterAllBonesModel
            jmp L004d4fdd
    L004d4fac:
            call GetCharacterModelSet
            mov edx, edi
            mov ecx, esi
            push eax
            mov eax, dword ptr [esp + 0x30]
            push eax
            call GetCharacterBoneModel
            mov ecx, dword ptr [esi + 0xe4]
            mov edx, edi
            push eax
            call PipeSinglePedModelChange
            mov edx, edi
            mov ecx, dword ptr [esp + 0x28]
            push ebx
            push ecx
            mov ecx, esi
            call SetCharacterBoneModel
    L004d4fdd:
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d4ff8
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            jmp L004d4ffd
    L004d4ff8:
            call GetRootObject
    L004d4ffd:
            mov ecx, dword ptr [eax + 0x258]
            test ecx, ecx
            je L004d5044
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d5022
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [eax + 0x28]
            movsx eax, byte ptr [ecx + 5]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004d5027
    L004d5022:
            call GetRootObject
    L004d5027:
            mov edx, dword ptr [eax + 0x258]
            fld dword ptr [edx + 0x88]
            fcomp dword ptr [gFLOAT_0058a9d8]
            fnstsw ax
            test ah, 1
            jne L004d5388
    L004d5044:
            mov eax, dword ptr [gGoreLevel]
            test eax, eax
            jle L004d5388
            fld dword ptr [gMutant_speed]
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            jne L004d50de
            mov al, byte ptr [ebp + 4]
            test al, al
            jg L004d50de
            cmp dword ptr [ebp + 0x10], 6
            jne L004d50de
            mov eax, dword ptr [esp + 0x14]
            _emit 0x8b
        _emit 0x15
        _emit 0x28
        _emit 0x04
        _emit 0x6a
        _emit 0x00
            sub eax, edx
            cmp eax, 0x12c
            jbe L004d50de
            mov ecx, 0x28
            call PercentageChance
            test eax, eax
            je L004d50de
            mov ecx, dword ptr [esp + 0x14]
            _emit 0x89
        _emit 0x0d
        _emit 0x28
        _emit 0x04
        _emit 0x6a
        _emit 0x00
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 1
            je L004d50b7
            mov edx, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov esi, dword ptr [edx + ecx*8 + 4]
            jmp L004d50be
    L004d50b7:
            call GetRootObject
            mov esi, eax
    L004d50be:
            fld dword ptr [gGiblet_scrape_start]
            call _ftol
            push eax
            lea eax, [ebp + 0x1c]
            push eax
            push 0x3d75c28f
            push 0
            mov edx, esi
            mov ecx, ebp
            call DoGiblets
    L004d50de:
            mov eax, dword ptr [ebp]
            xor ebx, ebx
            cmp dword ptr [eax + 0xc], ebx
            je L004d5388
            mov esi, dword ptr [ebp + 0xc]
            cmp esi, ebx
            je L004d5388
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 0x88]
            mov eax, dword ptr [esi + 0x84]
            mov ecx, edi
            sub ecx, edx
            cmp ecx, eax
            jbe L004d5388
            mov cl, byte ptr [ebp + 4]
            test cl, cl
            jg L004d5155
            mov dword ptr [esp + 0x84], eax
            mov dword ptr [esp + 0x88], ebx
            fild qword ptr [esp + 0x84]
            fmul qword ptr [gMatchDouble_0058ab78]
            call _ftol
            mov dword ptr [esi + 0x84], eax
            mov eax, dword ptr [ebp + 0xc]
            cmp dword ptr [eax + 0x84], 0x3e8
            jbe L004d5155
            mov dword ptr [eax + 0x84], ebx
    L004d5155:
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [edx + 0x88], edi
            mov eax, dword ptr [ebp]
            mov edi, 1
            mov eax, dword ptr [eax]
            mov dword ptr [esp + 0x3c], eax
            mov eax, dword ptr [eax + 0x28]
            mov dword ptr [esp + 0x18], eax
            cmp byte ptr [eax + 0x29], 1
            jbe L004d5388
            mov dword ptr [esp + 0x28], 0x3c
            mov dword ptr [esp + 0x24], 0x34
            mov dword ptr [esp + 0x10], 0x65e4f4
    L004d5195:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [edi*4 + gPow2_array]
            test dword ptr [eax + 0xc], ecx
            je L004d5355
            test dword ptr [eax + 0x10], ecx
            jne L004d5355
            mov ecx, dword ptr [eax]
            mov ebx, dword ptr [gPed_spurty_lumps_count]
            movsx eax, byte ptr [eax + 6]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x34]
            mov edx, dword ptr [ecx + eax*8 + 4]
            mov eax, dword ptr [ebp + 0xc]
            mov esi, dword ptr [edx + edi*4]
            mov cl, byte ptr [eax + edi + 0x23]
            lea edx, [eax + edi + 0x23]
            mov eax, ecx
            and eax, 0xff
            add esi, 0x68
            cmp eax, ebx
            jge L004d5221
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L004d5221
            mov byte ptr [edx], 0
            jmp L004d5267
    L004d5221:
            test cl, cl
            je L004d522d
            sub cl, byte ptr [gPed_spurty_lumps_count]
            mov byte ptr [edx], cl
    L004d522d:
            mov ecx, dword ptr [ebp]
            mov edx, edi
            call GetBoneMatrixPtr
            mov ecx, dword ptr [eax]
            mov dword ptr [esp + 0x5c], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x60], edx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x64], ecx
            mov ecx, dword ptr [esp + 0x3c]
            lea edx, [esp + 0x5c]
            push esi
            push edx
            mov edx, dword ptr [ecx + 0x2c]
            mov ecx, dword ptr [esp + 0x30]
            lea edx, [edx + ecx + 0x20]
            mov ecx, eax
            call DoSpurt
    L004d5267:
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [edx + 0x3c]
            movsx esi, byte ptr [eax + ecx + 0x28]
            mov ecx, dword ptr [ebp]
            mov eax, dword ptr [esi*4 + gPow2_array]
            and eax, dword ptr [ecx + 0xc]
            je L004d529e
            mov edx, dword ptr [ecx]
            movsx ebx, byte ptr [ecx + 6]
            mov edx, dword ptr [edx + 0x28]
            mov edx, dword ptr [edx + 0x34]
            mov edx, dword ptr [edx + ebx*8 + 4]
            mov ebx, dword ptr [edx + esi*4]
            add ebx, 0x68
            jmp L004d52a4
    L004d529e:
            lea ebx, [ecx + 0xd8]
    L004d52a4:
            test eax, eax
            je L004d52b7
            mov eax, dword ptr [ebp + 0xc]
            mov dl, byte ptr [eax + edi + 0x23]
            test dl, dl
            je L004d5355
    L004d52b7:
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gConst_replay_rate_zero]
            fnstsw ax
            test ah, 0x40
            fstp st(0)
            je L004d52fd
            mov edx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [edx + 0x84]
            test eax, eax
            je L004d5355
    L004d52fd:
            mov edx, esi
            call GetBoneMatrixPtr
            test esi, esi
            mov dword ptr [esp + 0x1c], eax
            mov ecx, eax
            je L004d5324
            mov eax, dword ptr [ecx]
            mov dword ptr [esp + 0x5c], eax
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x60], edx
            mov eax, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x64], eax
            jmp L004d533b
    L004d5324:
            mov edx, dword ptr [esp + 0x10]
            push ecx
            lea eax, [esp + 0x60]
            push edx
            push eax
            call BrMatrix34ApplyV
            mov ecx, dword ptr [esp + 0x28]
            add esp, 0xc
    L004d533b:
            mov eax, dword ptr [esp + 0x3c]
            lea edx, [esp + 0x5c]
            push ebx
            push edx
            mov edx, dword ptr [eax + 0x2c]
            mov eax, dword ptr [esp + 0x30]
            lea edx, [edx + eax + 0x2c]
            call DoSpurt
    L004d5355:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x28]
            mov esi, dword ptr [esp + 0x24]
            add edx, 0xc
            add ecx, 0x3c
            mov dword ptr [esp + 0x10], edx
            mov edx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x28], ecx
            xor ecx, ecx
            inc edi
            mov cl, byte ptr [edx + 0x29]
            add esi, 0x34
            cmp edi, ecx
            mov dword ptr [esp + 0x24], esi
            jl L004d5195
    L004d5388:
            mov eax, dword ptr [esp + 0x68]
            test eax, eax
            je L004d56f5
            mov eax, dword ptr [ebp + 0x10]
            cmp eax, 1
            je L004d53ac
            mov cl, byte ptr [ebp + 4]
            test cl, cl
            jle L004d53ac
            cmp eax, 5
            jne L004d56f5
    L004d53ac:
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            jle L004d56f5
            lea ecx, [esp + 0x148]
            mov dword ptr [esp + 0x3c], eax
            mov dword ptr [esp + 0x24], ecx
            mov ecx, dword ptr [esp + 0x48]
    L004d53cb:
            mov edx, dword ptr [esp + 0x24]
            mov esi, dword ptr [edx]
            mov eax, dword ptr [esi + 0x10]
            test eax, eax
            jne L004d551a
            fld dword ptr [ecx + 0x28]
            fld dword ptr [ecx + 0x24]
            fsub dword ptr [esi + 0x1c]
            fxch st(1)
            fsub dword ptr [esi + 0x20]
            fld dword ptr [ecx + 0x2c]
            fsub dword ptr [esi + 0x24]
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
            fcomp dword ptr [gMatchFloat_0058ab80]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004d551a
            mov eax, dword ptr [esp + 0x14]
            push 2
            push eax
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
            jle L004d550f
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L004d550f
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [eax + 0x1c], 0x65e4d8
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [ecx + 0x78], edx
            mov eax, dword ptr [esi + 0xc]
            mov byte ptr [eax + 0x1a], 0
            mov ecx, dword ptr [esi + 0xc]
            mov edi, dword ptr [esi]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x1c]
            mov ecx, dword ptr [edi]
            mov al, byte ptr [edx + 1]
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [esp + 0x10], eax
            mov al, byte ptr [edi + 4]
            movsx ebx, byte ptr [edx + 0x4d]
            test al, al
            jl L004d550f
            test ebx, ebx
            push 0
            mov ecx, edi
            jge L004d54dd
            call GetCharacterModelSet
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebx
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, edi
            mov edx, dword ptr [esp + 0x10]
            push 0
            call SetCharacterAllBonesModel
            jmp L004d550f
    L004d54dd:
            call GetCharacterModelSet
            mov edx, ebx
            mov ecx, edi
            push eax
            mov eax, dword ptr [esp + 0x18]
            push eax
            call GetCharacterBoneModel
            mov ecx, dword ptr [edi + 0xe4]
            mov edx, ebx
            push eax
            call PipeSinglePedModelChange
            mov edx, ebx
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push ecx
            mov ecx, edi
            call SetCharacterBoneModel
    L004d550f:
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x48]
            mov dword ptr [esi + 0x28], edx
    L004d551a:
            mov edx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x3c]
            add edx, 4
            dec eax
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x3c], eax
            jne L004d53cb
            jmp L004d56f5
    L004d5539:
            mov eax, dword ptr [ebp]
            mov cl, byte ptr [eax + 4]
            test cl, cl
            jl L004d56f5
            mov edx, dword ptr [gPed_676914]
            test edx, edx
            jne L004d56f5
            lea edx, [eax + 0x8c]
            xor edi, edi
            push edx
            lea edx, [eax + 0xcc]
            push edx
            lea edx, [eax + 0xc0]
            mov al, byte ptr [eax + 5]
            push edx
            push -1
            push eax
            push -1
            push ecx
            mov ebx, 1
            push edi
            push ebx
            push edi
            mov dl, bl
            mov ecx, ebp
            call PipeSinglePedStatus
            mov ecx, dword ptr [ebp]
            cmp dword ptr [ecx + 0xbc], edi
            je L004d5596
            call StopCharacterMorphing
    L004d5596:
            mov ecx, dword ptr [ebp]
            test byte ptr [ecx + 0x14], 4
            je L004d5603
            test byte ptr [ebp + 8], 0x80
            jne L004d5603
            lea esi, [ebp + 0x1c]
            push offset gZero_v__car
            mov edx, esi
            mov ecx, ebp
            call PipeSinglePedPos
            or byte ptr [ebp + 8], 0x80
            mov dword ptr [gPipe_halted_ped_status], ebx
            mov edx, dword ptr [ebp]
            push edi
            push edx
            call SetCharacterPhysicsLevelAR
            mov ecx, dword ptr [ebp]
            add esp, 8
            call CharacterNoLongerRenderable
            mov ecx, ebp
            mov dword ptr [gPipe_halted_ped_status], edi
            call OneLessPed
            mov al, byte ptr [ebp + 4]
            test al, al
            jle L004d5603
            mov ecx, esi
            call FindYVerticallyBelow
            fsubr dword ptr [ebp + 0x20]
            mov ecx, ebp
            fstp dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x18]
            push eax
            call ScoreForKilledPedestrian
    L004d5603:
            mov eax, dword ptr [ebp]
            push edi
            push eax
            mov esi, dword ptr [eax + 0x10]
            call SetCharacterPhysicsLevel
            mov ecx, dword ptr [ebp]
            add esp, 8
            call CharacterNoLongerRenderable
            mov ecx, dword ptr [ebp]
            mov eax, dword ptr [ecx + 0x10]
            cmp esi, eax
            je L004d562f
            push eax
            mov edx, esi
            mov ecx, ebp
            call PipeSingleVanishedDismembered
    L004d562f:
            mov eax, dword ptr [ebp + 0xc]
            cmp eax, edi
            je L004d56f5
            mov ecx, dword ptr [eax + 0x98]
            cmp ecx, edi
            je L004d56f5
            jge L004d5683
            mov dword ptr [eax + 0x98], edi
            mov edx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [edx + 0x98]
            mov edx, 7
            lea eax, [eax + eax*2]
            lea eax, [eax + eax*8]
            shl eax, 2
            mov ecx, eax
            mov eax, offset gNapalm_bolts+0x6c
            sub eax, ecx
            lea ecx, [eax + 4]
    L004d5673:
            mov esi, dword ptr [ecx]
            add ecx, 4
            dec edx
            mov byte ptr [esi + 0x20], 1
            jne L004d5673
            mov dword ptr [eax], edi
            jmp L004d56f5
    L004d5683:
            mov al, byte ptr [ebp + 4]
            test al, al
            jle L004d5692
            push edi
            mov ecx, ebp
            call ScoreForKilledPedestrian
    L004d5692:
            mov eax, dword ptr [ebp]
            mov edx, dword ptr [eax]
            mov ecx, dword ptr [edx + 0x28]
            movsx edx, byte ptr [eax + 5]
            mov eax, dword ptr [ecx + 0x38]
            mov ecx, dword ptr [eax + edx*8 + 4]
            call StopObjectSmokingInstantly
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [ecx + 0x98], edi
            mov al, byte ptr [ebp + 8]
            test al, 0x80
            jne L004d56f5
            push offset gZero_v__car
            lea edx, [ebp + 0x1c]
            mov ecx, ebp
            call PipeSinglePedPos
            or byte ptr [ebp + 8], 0x80
            mov dword ptr [gPipe_halted_ped_status], ebx
            mov edx, dword ptr [ebp]
            push edi
            push edx
            call SetCharacterPhysicsLevelAR
            mov ecx, dword ptr [ebp]
            add esp, 8
            call CharacterNoLongerRenderable
            mov dword ptr [gPipe_halted_ped_status], edi
    L004d56ee:
            mov ecx, ebp
            call OneLessPed
    L004d56f5:
            mov eax, dword ptr [esp + 0x58]
            mov ecx, dword ptr [gPed_count]
            inc eax
            add ebp, 0x54
            cmp eax, ecx
            mov dword ptr [esp + 0x58], eax
            jl L004d394f
    L004d570f:
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            xor eax, eax
            mov dword ptr [gPed_nearness], eax
            mov dword ptr [gCount_changed_points], eax
            pop ebp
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
    }
}
