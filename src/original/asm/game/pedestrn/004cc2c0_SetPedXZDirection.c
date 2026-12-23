/* Original assembly of SetPedXZDirection. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004cc2c0
void C2_NAKED C2_HOOK_FASTCALL SetPedXZDirection(tPedestrian* pPed, br_vector3* pDir, float pArg3, tU32 pTime) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor ebp, ebp
            mov eax, dword ptr [esi + 0xc]
            mov edi, dword ptr [eax + 0xb0]
            cmp edi, ebp
            je L004cc655
            cmp dword ptr [edi + 0x30], ebp
            je L004cc655
            push edx
            mov edx, offset y_unit_vector
            lea ecx, [esp + 0x1c]
            call DRVector3SafeCross
            mov eax, dword ptr [edi + 0x30]
            lea edx, [esp + 0x18]
            add eax, 0x34
            lea ecx, [esp + 0x24]
            push eax
            call DRVector3SafeCross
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
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004cc369
            fdivr qword ptr [gPed_kill_min_height]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            jmp L004cc383
    L004cc369:
            fstp st(0)
            mov dword ptr [esp + 0x18], 0x3f800000
            mov dword ptr [esp + 0x1c], 0
            mov dword ptr [esp + 0x20], 0
    L004cc383:
            mov ecx, dword ptr [esi + 0xc]
            cmp dword ptr [ecx + 0x6c], ebp
            je L004cc3bf
            fld dword ptr [ecx + 0x50]
            fld dword ptr [ecx + 0x4c]
            fld dword ptr [ecx + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp qword ptr [gPed_direction_hold_dot]
            fnstsw ax
            test ah, 0x41
            je L004cc655
    L004cc3bf:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [gConst_replay_rate_zero]
            fstp dword ptr [ecx + 0x48]
            mov ecx, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x1c]
            fnstsw ax
            fstp dword ptr [ecx + 0x4c]
            mov edx, dword ptr [esi + 0xc]
            fld dword ptr [esp + 0x20]
            test ah, 0x40
            fstp dword ptr [edx + 0x50]
            mov eax, dword ptr [esi + 0xc]
            jne L004cc4dc
            mov ecx, dword ptr [eax + 0x48]
            mov dword ptr [eax + 0x54], ecx
            mov eax, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + 0x4c]
            mov dword ptr [eax + 0x58], edx
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [eax + 0x50]
            mov dword ptr [eax + 0x5c], ecx
            mov eax, dword ptr [esi]
            fld dword ptr [eax + 0xd8]
            fld dword ptr [eax + 0xdc]
            fld dword ptr [eax + 0xe0]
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
            movsx edx, word ptr [eax + 0x1e]
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x10]
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 0x10]
            fdivr dword ptr [esp + 0x34]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gPed_turn_seconds_per_frame]
            fstp st(1)
            fcom qword ptr [gPed_kill_relative_speed_ratio]
            fnstsw ax
            test ah, 0x41
            jne L004cc47d
            fstp st(0)
            fld dword ptr [gMatchFloat_0058a9f8]
    L004cc47d:
            mov eax, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x10], eax
            mov ecx, dword ptr [esi + 0xc]
            fild qword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [gPed_milliseconds_scale]
            mov dword ptr [ecx + 0x6c], eax
            fsubp st(1), st(0)
            call _ftol
            mov edx, dword ptr [esi + 0xc]
            mov dword ptr [edx + 0x70], eax
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + 0xc0]
            mov dword ptr [ecx + 0x60], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + 0xc4]
            mov dword ptr [ecx + 0x64], edx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [eax + 0xc8]
            mov dword ptr [ecx + 0x68], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
    L004cc4dc:
            mov dword ptr [eax + 0x6c], ebp
            mov edi, dword ptr [esi]
            mov esi, dword ptr [esi + 0xc]
            mov al, byte ptr [edi + 0x14]
            add esi, 0x48
            test al, 1
            je L004cc500
            mov ecx, dword ptr [edi]
            movsx eax, byte ptr [edi + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov ebx, dword ptr [ecx + eax*8 + 4]
            jmp L004cc509
    L004cc500:
            mov ecx, edi
            call GetRootObject
            mov ebx, eax
    L004cc509:
            cmp dword ptr [gPed_676914], ebp
            je L004cc51d
            cmp dword ptr [gBOOL_00744804], ebp
            je L004cc655
    L004cc51d:
            test byte ptr [edi + 0x14], 4
            jne L004cc55d
            cmp dword ptr [gProgram_state+0x28], ebp
            je L004cc55d
            mov ebp, dword ptr [edi + 0xe4]
            mov eax, dword ptr [gPedestrian_array]
            mov ecx, ebp
            sub ecx, eax
            mov eax, 0x30c30c31
            imul ecx
            movsx eax, word ptr [ebp + 6]
            mov ecx, edx
            sar ecx, 4
            mov edx, ecx
            shr edx, 0x1f
            add ecx, edx
            mov edx, esi
            shl eax, 0x10
            or ecx, eax
            call PipeSinglePedDir
    L004cc55d:
            lea eax, [edi + 0xcc]
            mov edx, esi
            push eax
            mov ecx, edi
            call SetCharacterDirection
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L004cc655
            mov ecx, dword ptr [ebx]
            lea edx, [ebx + 0x8c]
            add ecx, 0x2c
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gPed_matrix_orientation_threshold]
            fnstsw ax
            test ah, 1
            jne L004cc600
            fld dword ptr [edx + 0xc]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [edx + 0x10]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [edx + 0x14]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x14]
            faddp st(1), st(0)
            fcomp dword ptr [gPed_matrix_orientation_threshold]
            fnstsw ax
            test ah, 1
            jne L004cc600
            fld dword ptr [edx + 0x18]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [edx + 0x20]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x20]
            faddp st(1), st(0)
            fcomp dword ptr [gPed_matrix_orientation_threshold]
            fnstsw ax
            test ah, 1
            je L004cc655
    L004cc600:
            test byte ptr [edi + 0x14], 1
            je L004cc618
            mov ecx, dword ptr [edi]
            movsx eax, byte ptr [edi + 5]
            mov edx, dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x38]
            mov eax, dword ptr [ecx + eax*8 + 4]
            jmp L004cc61f
    L004cc618:
            mov ecx, edi
            call GetRootObject
    L004cc61f:
            mov ecx, 0x2c
            lea edx, [eax + 0x8c]
    L004cc62a:
            mov esi, 3
    L004cc62f:
            mov edi, dword ptr [eax]
            add ecx, 4
            add edx, 4
            dec esi
            mov edi, dword ptr [edi + ecx - 4]
            mov dword ptr [edx - 4], edi
            jne L004cc62f
            cmp ecx, 0x50
            jl L004cc62a
            mov ecx, dword ptr [eax + 0x19c]
            or ch, 1
            mov dword ptr [eax + 0x19c], ecx
    L004cc655:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 8
            nop
    }
}
