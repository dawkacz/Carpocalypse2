/* Original assembly of MungeShrapnel. spark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f9790
void C2_NAKED C2_HOOK_FASTCALL MungeShrapnel(tU32 pTime) {
    __asm {
            sub esp, 0x34
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x10], ebx
            call MungeSmokeColumn
            mov eax, dword ptr [gNum_splash_types]
            test eax, eax
            je L004f9b82
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004f99b8
            call ARGetReplayRate
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x40
            jne L004f99af
            mov esi, 1
            mov ebp, 0x461c4000
    L004f97dc:
            xor edi, edi
    L004f97de:
            test esi, esi
            jne L004f97e9
            mov eax, 1
            jmp L004f97f0
    L004f97e9:
            mov ecx, esi
            call GetCarCount
    L004f97f0:
            cmp edi, eax
            jge L004f9845
            test esi, esi
            jne L004f97ff
            mov eax, offset gProgram_state+0xac
            jmp L004f9808
    L004f97ff:
            mov edx, edi
            mov ecx, esi
            call GetCarSpec
    L004f9808:
            mov ecx, dword ptr [eax + 8]
            cmp dword ptr [ecx + 0x250], ebp
            je L004f9842
            test eax, eax
            je L004f981d
            cmp dword ptr [eax + 0xc], 8
            je L004f9842
    L004f981d:
            mov eax, dword ptr [ecx]
            push ebx
            add eax, 0x2c
            lea edx, [ecx + 0x24]
            push eax
            mov eax, dword ptr [ecx + 0x250]
            push edx
            push eax
            lea edx, [ecx + 0x244]
            lea eax, [ecx + 0x74]
            push edx
            push eax
            lea edx, [ecx + 0x68]
            call GeneralCreateSplash
    L004f9842:
            inc edi
            jmp L004f97de
    L004f9845:
            inc esi
            cmp esi, 3
            jle L004f97dc
            mov ecx, dword ptr [gProgram_state+0xb4]
            cmp dword ptr [ecx + 0x250], ebp
            je L004f9860
            mov edx, ebx
            call CreateSplash
    L004f9860:
            xor ecx, ecx
            mov esi, offset gReplay_splashes
            mov dword ptr [esp + 0x14], ecx
    L004f986b:
            mov eax, dword ptr [gReplay_splash_flags]
            mov edx, 1
            shl edx, cl
            test eax, edx
            je L004f9992
            mov eax, dword ptr [esi + 4]
            dec eax
            je L004f9925
            dec eax
            je L004f98db
            sub eax, 0xfd
            jne L004f9992
            mov edx, dword ptr [esi]
            mov ecx, 0x30
            mov edi, dword ptr [edx]
            call FindNextChunk
            test eax, eax
            je L004f9992
            add eax, 4
            add edi, 0x2c
            push ebx
            push eax
            push edi
            lea edx, [esp + 0x44]
            lea ecx, [esp + 0x38]
            call GetVelocitiesFromMatrices
            mov ecx, dword ptr [esi + 8]
            lea eax, [esi + 0x18]
            push ebx
            push edi
            push eax
            lea edx, [esi + 0xc]
            push ecx
            lea eax, [esp + 0x48]
            push edx
            push eax
            jmp L004f9987
    L004f98db:
            mov ecx, dword ptr [esi]
            mov ebp, dword ptr [ecx + 0xe4]
            call GetCharacterActorPtr
            mov edx, dword ptr [gPedestrian_array]
            mov ecx, ebp
            mov edi, eax
            sub ecx, edx
            mov eax, 0x30c30c31
            add edi, 0x2c
            imul ecx
            movsx eax, word ptr [ebp + 6]
            sar edx, 4
            mov ecx, edx
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, 0x2b
            shl eax, 0x10
            or edx, eax
            call FindNextChunk
            test eax, eax
            je L004f9992
            push ebx
            add eax, 4
            jmp L004f9965
    L004f9925:
            mov edi, dword ptr [esi]
            mov eax, dword ptr [edi + 0x14]
            movsx ecx, byte ptr [eax + 4]
            lea edx, [ecx + ecx*4]
            movsx ecx, byte ptr [eax + 5]
            lea ecx, [ecx + edx*2]
            lea edx, [ecx + ecx*4]
            movsx ecx, byte ptr [eax + 6]
            movsx eax, byte ptr [eax + 7]
            lea ecx, [ecx + edx*2]
            lea edx, [ecx + ecx*4]
            mov ecx, 0xe
            lea edx, [eax + edx*2 - 0xd050]
            call FindNextChunk
            test eax, eax
            je L004f9992
            add edi, 0x2c
            push ebx
            add eax, 8
    L004f9965:
            push eax
            push edi
            lea edx, [esp + 0x44]
            lea ecx, [esp + 0x38]
            call GetVelocitiesFromMatrices
            mov edx, dword ptr [esi + 8]
            lea ecx, [esi + 0x18]
            push ebx
            push edi
            push ecx
            lea eax, [esi + 0xc]
            push edx
            lea ecx, [esp + 0x48]
            push eax
            push ecx
    L004f9987:
            lea edx, [esp + 0x44]
            xor ecx, ecx
            call GeneralCreateSplash
    L004f9992:
            mov ecx, dword ptr [esp + 0x14]
            add esi, 0x30
            inc ecx
            cmp esi, offset gDust_rotate
            mov dword ptr [esp + 0x14], ecx
            jl L004f986b
            jmp L004f9a2f
    L004f99af:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L004f9a2f
    L004f99b8:
            call PHILGetFirstObject
            mov esi, eax
            test esi, esi
            je L004f9a2f
            mov ebp, 0x461c4000
            mov edi, 8
    L004f99cd:
            cmp dword ptr [esi + 0x250], ebp
            je L004f9a22
            mov eax, dword ptr [esi + 0x258]
            test eax, eax
            je L004f9a22
            fld dword ptr [eax + 0x88]
            fcomp dword ptr [gFLOAT_0058afdc]
            fnstsw ax
            test ah, 1
            je L004f9a22
            test esi, esi
            je L004f9a19
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L004f9a19
            cmp byte ptr [esi + 0x238], 1
            jne L004f9a19
            test eax, eax
            je L004f9a19
            mov ecx, dword ptr [eax + 0xc]
            mov edx, 0x64
            cmp ecx, edi
            je L004f9a1b
    L004f9a19:
            mov edx, ebx
    L004f9a1b:
            mov ecx, esi
            call CreateSplash
    L004f9a22:
            mov ecx, esi
            call PHILGetNextObject
            mov esi, eax
            test esi, esi
            jne L004f99cd
    L004f9a2f:
            mov eax, dword ptr [gSplash_flags]
            test eax, eax
            je L004f9b82
            xor ebp, ebp
            mov esi, offset gSplash
    L004f9a43:
            mov eax, dword ptr [gSplash_flags]
            mov edi, 1
            mov ecx, ebp
            shl edi, cl
            test eax, edi
            je L004f9b72
            mov eax, dword ptr [esi + 0x10]
            test eax, eax
            jne L004f9aa6
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004f9a7b
            call ARGetReplayRate
            fcomp dword ptr [gFLOAT_0058b008]
            fnstsw ax
            test ah, 0x40
            jne L004f9aa6
    L004f9a7b:
            mov edx, dword ptr [gSplash_flags]
            mov eax, dword ptr [esi]
            not edi
            and edx, edi
            mov dword ptr [gSplash_flags], edx
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004f9b72
            push eax
            call BrActorRemove
            add esp, 4
            jmp L004f9b72
    L004f9aa6:
            fld dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x14]
            mov edx, dword ptr [esi]
            fld st(0)
            fmul dword ptr [gCamera_to_world]
            fld st(1)
            fxch st(1)
            fstp dword ptr [edx + 0x2c]
            mov eax, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x4]
            fstp dword ptr [eax + 0x30]
            mov ecx, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x8]
            fstp dword ptr [ecx + 0x34]
            fld dword ptr [esi + 0x14]
            mov edx, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0xc]
            fstp dword ptr [edx + 0x38]
            fld dword ptr [esi + 0x14]
            mov eax, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x10]
            fstp dword ptr [eax + 0x3c]
            fld dword ptr [esi + 0x14]
            mov ecx, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x14]
            fstp dword ptr [ecx + 0x40]
            fld dword ptr [esi + 0x14]
            mov edx, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x18]
            fstp dword ptr [edx + 0x44]
            fld dword ptr [esi + 0x14]
            mov eax, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x1c]
            fstp dword ptr [eax + 0x48]
            fld dword ptr [esi + 0x14]
            mov ecx, dword ptr [esi]
            fmul dword ptr [gCamera_to_world+0x20]
            fstp dword ptr [ecx + 0x4c]
            mov eax, dword ptr [gProgram_state+0x4c]
            test eax, eax
            je L004f9b6b
            fld dword ptr [gCamera_to_world]
            fmul dword ptr [gCamera_to_world]
            fld dword ptr [gCamera_to_world+0x8]
            fmul dword ptr [gCamera_to_world+0x8]
            mov edx, dword ptr [gCamera_to_world+0x4]
            push ecx
            faddp st(1), st(0)
            fsqrt
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call FastScalarArcTan2Angle
            mov ecx, dword ptr [esi]
            mov dx, ax
            neg edx
            add ecx, 0x2c
            call DRMatrix34PreRotateZ
    L004f9b6b:
            mov dword ptr [esi + 0x10], 0
    L004f9b72:
            add esi, 0x1c
            inc ebp
            cmp esi, offset gFlame_map
            jl L004f9a43
    L004f9b82:
            mov eax, dword ptr [gAFE]
            test eax, eax
            je L004f9bba
            call GetTotalTime
            mov esi, dword ptr [gNext_AFE_color_cycle]
            mov ecx, eax
            sub ecx, esi
            cmp ecx, 0x64
            jbe L004f9bb0
            mov dword ptr [gAFE_color_cycle], 1
            mov dword ptr [gNext_AFE_color_cycle], eax
            jmp L004f9bba
    L004f9bb0:
            mov dword ptr [gAFE_color_cycle], 0
    L004f9bba:
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L004f9c4a
            xor ebx, ebx
            mov esi, offset gShrapnel+0x14
    L004f9bce:
            mov edi, dword ptr [esi - 0x14]
            mov eax, dword ptr [gShrapnel_flags]
            mov edx, 1
            mov ecx, ebx
            lea ebp, [esi + 0xc]
            add edi, 0x2c
            shl edx, cl
            test eax, edx
            je L004f9c36
            call ARGetReplayRate
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esi]
            mov dword ptr [esp + 0x14], eax
            xor eax, eax
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x1c], ecx
            fimul dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x20], eax
            fiadd dword ptr [esp + 0x1c]
            call _ftol
            mov dword ptr [esi], eax
            mov dx, word ptr [esi]
            imul dx, dx, 0xb6
            push ebp
            mov ecx, edi
            call DrMatrix34Rotate
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 4]
            push edx
            push eax
            push edi
            call BrMatrix34PreShearX
            add esp, 0xc
    L004f9c36:
            add esi, 0x2c
            inc ebx
            cmp esi, offset gSmoke_column+0x14
            jl L004f9bce
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret
    L004f9c4a:
            mov ecx, 0xb
            call ARStartPipingSession
            xor ebx, ebx
            mov esi, offset gShrapnel+0x10
    L004f9c5b:
            mov eax, dword ptr [esi - 0x10]
            mov ebp, 1
            mov ecx, ebx
            shl ebp, cl
            mov ecx, dword ptr [gShrapnel_flags]
            lea edi, [eax + 0x2c]
            test ecx, ebp
            je L004f9e5b
            mov ecx, dword ptr [esi + 4]
            cmp ecx, -1
            jne L004f9ca3
            mov ecx, dword ptr [eax + 0xc]
            test ecx, ecx
            je L004f9c90
            push eax
            call BrActorRemove
            add esp, 4
    L004f9c90:
            mov eax, dword ptr [gShrapnel_flags]
            not ebp
            and eax, ebp
            mov dword ptr [gShrapnel_flags], eax
            jmp L004f9e5b
    L004f9ca3:
            mov eax, dword ptr [esi]
            xor edx, edx
            cmp eax, edx
            je L004f9ce0
            fld dword ptr [esi - 0xc]
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x20], edx
            fild qword ptr [esp + 0x1c]
            fmul dword ptr [gMatchFloat_0058afe8]
            fld dword ptr [esi - 8]
            fld dword ptr [esi - 4]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            fxch st(1)
            fxch st(2)
            fxch st(1)
            mov dword ptr [esi], edx
            jmp L004f9d1a
    L004f9ce0:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x28], edx
            fld dword ptr [esi - 0xc]
            mov dword ptr [esp + 0x24], eax
            add eax, ecx
            fild qword ptr [esp + 0x24]
            fmul dword ptr [gMatchFloat_0058afe8]
            fld dword ptr [esi - 8]
            fld dword ptr [esi - 4]
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            fxch st(1)
            fxch st(2)
            fxch st(1)
            mov dword ptr [esi + 4], eax
    L004f9d1a:
            mov eax, dword ptr [esp + 0x10]
            lea ebp, [edi + 0x24]
            fxch st(2)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            lea ecx, [eax + eax*4]
            mov dword ptr [esp + 0x30], 0
            shl ecx, 1
            mov dword ptr [esp + 0x2c], ecx
            lea edx, [esi + 0x10]
            fild qword ptr [esp + 0x2c]
            fxch st(2)
            fadd dword ptr [edi + 0x28]
            fxch st(3)
            fadd dword ptr [edi + 0x2c]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058b050]
            fxch st(1)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fxch st(2)
            fstp dword ptr [edi + 0x28]
            push edx
            mov ecx, edi
            fstp dword ptr [edi + 0x2c]
            fsubr dword ptr [esi - 8]
            fstp dword ptr [esi - 8]
            mov dx, word ptr [esi + 4]
            imul dx, dx, 0xb6
            call DrMatrix34Rotate
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 8]
            push eax
            push ecx
            push edi
            call BrMatrix34PreShearX
            fld dword ptr [esi - 0xc]
            fld dword ptr [esi - 8]
            fld dword ptr [esi - 4]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(1), st(0)
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x48], 0
            mov dword ptr [esp + 0x44], edx
            add esp, 0xc
            fild qword ptr [esp + 0x38]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_0058b000]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058afe8]
            fsubr dword ptr [gFLOAT_0058afdc]
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b004]
            fnstsw ax
            test ah, 1
            je L004f9dfb
            fstp st(0)
            fld dword ptr [gMatchFloat_0058b004]
    L004f9dfb:
            fld dword ptr [esi - 0xc]
            fmul st(0), st(1)
            fstp dword ptr [esi - 0xc]
            fld dword ptr [esi - 8]
            fmul st(0), st(1)
            fstp dword ptr [esi - 8]
            fld dword ptr [esi - 4]
            fmul st(0), st(1)
            fstp dword ptr [esi - 4]
            mov eax, dword ptr [esi + 4]
            cmp eax, 0x3e8
            fstp st(0)
            ja L004f9e29
            cmp eax, dword ptr [esp + 0x10]
            jb L004f9e29
            xor ecx, ecx
            jmp L004f9e2e
    L004f9e29:
            mov ecx, 1
    L004f9e2e:
            mov eax, dword ptr [esi - 0x10]
            shl ecx, 0xf
            mov edx, dword ptr [eax + 0x1c]
            mov ax, word ptr [esi + 4]
            sub ax, word ptr [esp + 0x10]
            push edx
            mov edx, ebp
            add ecx, ebx
            push eax
            call AddShrapnelToPipingSession
            cmp dword ptr [esi + 4], 0x3e8
            jbe L004f9e5b
            mov dword ptr [esi + 4], 0xffffffff
    L004f9e5b:
            add esi, 0x2c
            inc ebx
            cmp esi, offset gSmoke_column+0x10
            jl L004f9c5b
            call AREndPipingSession
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret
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
