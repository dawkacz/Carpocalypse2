/* Original assembly of MungeNapalm. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ce7d0
void C2_NAKED C2_HOOK_FASTCALL MungeNapalm(void) {
    __asm {
            sub esp, 0xa8
            push ebx
            push ebp
            push esi
            push edi
            call GetTotalTime
            mov ecx, 0x40
            mov dword ptr [esp + 0x20], eax
            call ARStartPipingSession
            xor edx, edx
            mov ebp, offset gNapalm_bolts+0x30
            mov dword ptr [esp + 0x30], edx
            jmp L004ce7fc
    L004ce7fa:
            xor edx, edx
    L004ce7fc:
            mov eax, dword ptr [ebp - 0x30]
            cmp eax, edx
            je L004cef50
            cmp dword ptr [gPed_676914], edx
            jne L004ced9a
            test byte ptr [eax + 8], 1
            jne L004ce83e
            mov eax, dword ptr [eax + 0xc]
            mov ecx, 7
            mov dword ptr [eax + 0x98], edx
            lea eax, [ebp - 0x2c]
    L004ce82a:
            mov esi, dword ptr [eax]
            add eax, 4
            dec ecx
            mov byte ptr [esi + 0x20], 1
            jne L004ce82a
            mov dword ptr [ebp - 0x30], edx
            jmp L004cef50
    L004ce83e:
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [ebp - 0xc]
            mov esi, dword ptr [esp + 0x20]
            mov edi, dword ptr [ebp - 8]
            sub ecx, edx
            sub esi, edi
            cmp ecx, 0x32
            jle L004ce96e
            lea edi, [ebp - 4]
            push 0x30
            lea edx, [ebp + 8]
            push edi
            push edx
            call memmove
            mov eax, dword ptr [ebp - 0x30]
            mov ecx, dword ptr [ebp - 0x2c]
            add esp, 0xc
            fld dword ptr [eax + 0x1c]
            fsub dword ptr [ecx + 0x50]
            _emit 0xd9
        _emit 0x1f
            fld dword ptr [eax + 0x20]
            fsub dword ptr [ecx + 0x54]
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fld dword ptr [eax + 0x24]
            fsub dword ptr [ecx + 0x58]
            fstp dword ptr [ebp + 4]
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ebp + 4]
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
            fsqrt
            fstp st(1)
            fcom dword ptr [gPed_direction_length_epsilon]
            fnstsw ax
            test ah, 0x41
            jne L004ce8f8
            fdivr qword ptr [gPed_kill_min_height]
            _emit 0xd9
        _emit 0x07
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ebp + 4]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x1f
            fxch st(1)
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            fstp dword ptr [ebp + 4]
            fstp st(0)
            jmp L004ce90e
    L004ce8f8:
            fstp st(0)
            mov dword ptr [edi], 0x3f800000
            mov dword ptr [ebp], 0
            mov dword ptr [ebp + 4], 0
    L004ce90e:
            push 0x3fa00000
            push 0x3f4ccccd
            call FRandomBetween
            _emit 0xd8
        _emit 0x0f
            push 0x3fa00000
            push 0x3f4ccccd
            _emit 0xd9
        _emit 0x1f
            call FRandomBetween
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            push 0x3fa00000
            push 0x3f4ccccd
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            call FRandomBetween
            fmul dword ptr [ebp + 4]
            cmp esi, 0x1f4
            fstp dword ptr [ebp + 4]
            jge L004ce96e
            mov eax, 0x1f4
            sub eax, esi
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_0058aa80]
            _emit 0xd8
        _emit 0x6d
        _emit 0x00
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
    L004ce96e:
            mov ecx, dword ptr [gFrame_period]
            mov dword ptr [esp + 0x48], 0
            fld dword ptr [ebp - 4]
            mov dword ptr [esp + 0x44], ecx
            mov eax, dword ptr [ebp - 0x2c]
            fild qword ptr [esp + 0x44]
            lea edx, [ebp - 0x2c]
            xor esi, esi
            mov dword ptr [esp + 0x18], esi
            fmul dword ptr [gMatchFloat_0058aa84]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [ebp + 4]
            fxch st(1)
            fadd dword ptr [eax + 0x50]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [eax + 0x50]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            mov eax, dword ptr [edx]
            fadd dword ptr [eax + 0x54]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [edx]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov ecx, dword ptr [ebp - 0x30]
            mov eax, dword ptr [edx]
            mov ecx, dword ptr [ecx]
            fld dword ptr [eax + 0x50]
            mov edi, dword ptr [ecx]
            movsx ecx, byte ptr [ecx + 5]
            mov edi, dword ptr [edi + 0x28]
            mov edi, dword ptr [edi + 0x38]
            mov edi, dword ptr [edi + ecx*8 + 4]
            mov ecx, dword ptr [edi]
            fsub dword ptr [ecx + 0x50]
            fstp dword ptr [esp + 0x24]
            mov ecx, dword ptr [edi]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ecx + 0x54]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [edi]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [ecx + 0x58]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fld dword ptr [edi + 0x30]
            fxch st(2)
            faddp st(3), st(0)
            fld st(1)
            fxch st(1)
            faddp st(3), st(0)
            fmul st(0), st(1)
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fcompp
            fstp st(0)
            fnstsw ax
            test ah, 1
            jne L004ceace
            fld dword ptr [edi + 0x34]
            fld dword ptr [esp + 0x10]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004ceace
            fld dword ptr [edi + 0x38]
            fld dword ptr [esp + 0x10]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004ceace
            fld dword ptr [edi + 0x24]
            fld dword ptr [esp + 0x10]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004ceace
            fld dword ptr [edi + 0x28]
            fld dword ptr [esp + 0x10]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004ceace
            fld dword ptr [edi + 0x2c]
            fld dword ptr [esp + 0x10]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004ceb7d
    L004ceace:
            mov ebx, edx
    L004cead0:
            test esi, esi
            je L004ceafa
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [edi]
            fld dword ptr [eax + 0x50]
            fsub dword ptr [edx + 0x50]
            fstp dword ptr [esp + 0x24]
            mov ecx, dword ptr [edi]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ecx + 0x54]
            fstp dword ptr [esp + 0x28]
            mov edx, dword ptr [edi]
            fld dword ptr [eax + 0x58]
            fsub dword ptr [edx + 0x58]
            fstp dword ptr [esp + 0x2c]
    L004ceafa:
            mov eax, dword ptr [edi]
            lea ecx, [esp + 0x24]
            add eax, 0x2c
            lea edx, [esp + 0x34]
            push eax
            push ecx
            push edx
            call BrMatrix34TApplyP
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [edi + 0x30]
            add esp, 0xc
            fnstsw ax
            test ah, 0x41
            je L004ceb66
            fld dword ptr [esp + 0x34]
            fcomp dword ptr [edi + 0x24]
            fnstsw ax
            test ah, 1
            jne L004ceb66
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [edi + 0x34]
            fnstsw ax
            test ah, 0x41
            je L004ceb66
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [edi + 0x28]
            fnstsw ax
            test ah, 1
            jne L004ceb66
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [edi + 0x38]
            fnstsw ax
            test ah, 0x41
            je L004ceb66
            fld dword ptr [esp + 0x3c]
            fcomp dword ptr [edi + 0x2c]
            fnstsw ax
            test ah, 1
            je L004ceb75
    L004ceb66:
            inc esi
            add ebx, 4
            cmp esi, 7
            jl L004cead0
            jmp L004ceb7d
    L004ceb75:
            mov dword ptr [esp + 0x18], 1
    L004ceb7d:
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            je L004ced9a
            mov eax, dword ptr [ebp - 0x30]
            mov ecx, dword ptr [eax]
            mov eax, dword ptr [ecx]
            movsx esi, byte ptr [ecx + 5]
            mov edx, dword ptr [eax + 0x28]
            add eax, 0x34
            mov edx, dword ptr [edx + 0x38]
            mov edx, dword ptr [edx + esi*8 + 4]
            add edx, 0x14
            push edx
            push eax
            call GetCharacterActorPtr
            mov edx, eax
            mov ecx, offset gNapalmed_ped_animation
            call Explode
            mov ecx, dword ptr [ebp - 0x30]
            mov esi, dword ptr [esp + 0x20]
            mov edx, dword ptr [ecx + 0xc]
            lea eax, [esi + 0x3a98]
            mov dword ptr [edx + 0x98], eax
            mov eax, dword ptr [ebp - 0x30]
            mov ecx, dword ptr [eax]
            call GetCharacterActorPtr
            mov ecx, dword ptr [ebp - 0x30]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ebp + 0x38]
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [edx + 0xc0], eax
            mov ecx, dword ptr [ebp - 0x30]
            mov eax, dword ptr [ecx + 0xc]
            or byte ptr [eax + 0x2e], 0x20
            mov edi, dword ptr [ebp - 0x30]
            cmp dword ptr [edi + 0x10], 4
            je L004cecdf
            push 2
            push esi
            push 1
            push 0
            push -1
            mov edx, 7
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gPed_move_fsm+0xc78]
            mov ecx, edi
            call SetPedMove
            mov edx, 6
            mov ecx, edi
            push 0
            push 0
            call MakePedNoise
            mov al, byte ptr [edi + 4]
            test al, al
            jle L004cecdf
            mov eax, dword ptr [edi + 0xc]
            test eax, eax
            je L004cecdf
            mov dword ptr [eax + 0x1c], 0x65e4d8
            mov edx, dword ptr [edi + 0xc]
            mov dword ptr [edx + 0x78], esi
            mov eax, dword ptr [edi + 0xc]
            mov byte ptr [eax + 0x1a], 0
            mov ecx, dword ptr [edi + 0xc]
            mov ebx, dword ptr [edi]
            xor eax, eax
            mov edx, dword ptr [ecx + 0x1c]
            mov ecx, dword ptr [ebx]
            mov al, byte ptr [edx + 1]
            mov edx, dword ptr [ecx + 0x28]
            mov dword ptr [esp + 0x10], eax
            mov al, byte ptr [ebx + 4]
            movsx esi, byte ptr [edx + 0x4d]
            test al, al
            jl L004cecdf
            test esi, esi
            push 0
            mov ecx, ebx
            jge L004cecad
            call GetCharacterModelSet
            mov ecx, dword ptr [ebx + 0xe4]
            mov edx, esi
            push eax
            push -1
            push 0
            call PipeSinglePedModelChange
            mov ecx, ebx
            mov edx, dword ptr [esp + 0x10]
            push 0
            call SetCharacterAllBonesModel
            jmp L004cecdf
    L004cecad:
            call GetCharacterModelSet
            mov edx, esi
            mov ecx, ebx
            push eax
            mov eax, dword ptr [esp + 0x18]
            push eax
            call GetCharacterBoneModel
            mov ecx, dword ptr [ebx + 0xe4]
            mov edx, esi
            push eax
            call PipeSinglePedModelChange
            mov edx, esi
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push ecx
            mov ecx, ebx
            call SetCharacterBoneModel
    L004cecdf:
            mov edx, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x14]
            mov dword ptr [edi + 0x28], edx
            mov eax, dword ptr [ebp - 0x30]
            mov ecx, dword ptr [esi + 0x18]
            push 0x61a8
            mov edi, dword ptr [eax]
            mov edx, dword ptr [ecx + 0x4c]
            xor ecx, ecx
            mov eax, dword ptr [edx + 0x18]
            xor edx, edx
            mov dx, word ptr [eax + 0x1e]
            call IRandomBetween
            mov edx, dword ptr [edi]
            movsx ecx, byte ptr [edi + 5]
            push eax
            mov eax, dword ptr [edx + 0x28]
            push 0
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            mov edx, esi
            push eax
            push 0
            mov ecx, 2
            call CreateSmokeColumn2
            mov ecx, dword ptr [ebp - 0x30]
            mov edx, 0xe76
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            add ecx, 0x1c
            push offset gZero_v__car
            push ecx
            mov ecx, dword ptr [gPedestrians_outlet]
            call DRS3StartSound3D
            mov ecx, dword ptr [ebp - 0x30]
            mov al, byte ptr [ecx + 4]
            test al, al
            jle L004ced7a
            mov eax, dword ptr [ebp + 0x38]
            test eax, eax
            je L004ced7a
            cmp dword ptr [eax + 0xc], 8
            jne L004ced7a
            mov edx, dword ptr [eax + 8]
            mov edx, dword ptr [edx]
            call PipeSinglePedIncident
    L004ced7a:
            lea eax, [ebp - 0x2c]
            mov ecx, 7
    L004ced82:
            mov edx, dword ptr [eax]
            add eax, 4
            dec ecx
            mov byte ptr [edx + 0x20], 1
            jne L004ced82
            mov dword ptr [ebp - 0x30], 0
            jmp L004cef50
    L004ced9a:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, 0x15
            mov dword ptr [esp + 0x18], eax
            xor eax, eax
            lea edi, [esp + 0x64]
            mov dword ptr [esp + 0x10], 0x65e5b8
            rep stosd
            lea ecx, [esp + 0x68]
            lea ebx, [ebp - 0x2c]
            mov dword ptr [esp + 0x14], ecx
    L004cedc2:
            mov eax, dword ptr [gPed_676914]
            mov edi, dword ptr [ebx]
            test eax, eax
            mov dword ptr [esp + 0x1c], edi
            je L004cede0
            cmp byte ptr [edi + 0x20], 4
            jne L004cef3f
            jmp L004cee85
    L004cede0:
            fild dword ptr [esp + 0x18]
            fsub qword ptr [gMatchDouble_0058aa88]
            call _ftol
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x18], eax
            cmp ecx, offset gFlamed_ped_flame_scales
            je L004cee85
            cmp eax, dword ptr [ebp - 8]
            jl L004cef3f
            mov ecx, dword ptr [ebp - 0xc]
            sub ecx, eax
            mov eax, 0x51eb851f
            imul ecx
            sar edx, 4
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0
            sets al
            dec eax
            and eax, edx
            lea ecx, [eax + 4]
            lea edx, [eax + eax*2]
            lea ecx, [ecx + ecx*2]
            lea eax, [ebp + edx*4 - 0x30]
            fld dword ptr [ebp + ecx*4 - 0x30]
            fmul qword ptr [gMatchDouble_0058aa88]
            fld dword ptr [eax + 0x34]
            fmul qword ptr [gMatchDouble_0058aa88]
            fstp dword ptr [esp + 0x60]
            fld dword ptr [eax + 0x2c]
            mov ecx, dword ptr [ebx - 4]
            fmul qword ptr [gMatchDouble_0058aa88]
            fsubr dword ptr [ecx + 0x50]
            fstp dword ptr [edi + 0x50]
            mov edx, dword ptr [ebx - 4]
            mov eax, dword ptr [ebx]
            fld dword ptr [edx + 0x54]
            fsub st(0), st(1)
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [ebx - 4]
            mov edx, dword ptr [ebx]
            fstp st(0)
            fld dword ptr [ecx + 0x58]
            fsub dword ptr [esp + 0x60]
            fstp dword ptr [edx + 0x58]
            mov byte ptr [edi + 0x20], 4
    L004cee85:
            mov eax, dword ptr [gCamera]
            lea edx, [edi + 0x2c]
            mov ecx, 9
            mov edi, edx
            lea esi, [eax + 0x2c]
            push 0x3f800000
            rep movsd
            mov esi, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x44], edx
            mov ecx, dword ptr [esi + 0x1c]
            mov eax, dword ptr [ecx + 0x40]
            xor ecx, ecx
            mov cx, word ptr [eax + 0x36]
            mov dword ptr [esp + 0x20], ecx
            push ecx
            fild dword ptr [esp + 0x24]
            xor ecx, ecx
            mov cx, word ptr [eax + 0x34]
            _emit 0xd8
        _emit 0x0f
            mov dword ptr [esp + 0x24], ecx
            fmul dword ptr [gMatchFloat_0058aa90]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fild dword ptr [esp + 0x24]
            push ecx
            _emit 0xd8
        _emit 0x0f
            fmul dword ptr [gMatchFloat_0058aa90]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edx
            call BrMatrix34PreScale
            mov eax, dword ptr [ebx]
            add esp, 0x10
            mov dx, word ptr [eax + 0x58]
            xor dx, word ptr [eax + 0x54]
            xor dx, word ptr [eax + 0x50]
            mov eax, dword ptr [esp + 0x40]
            push edx
            push eax
            call BrMatrix34PreRotateZ
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esi + 0x50]
            mov byte ptr [esi + 0x20], 4
            add edi, 4
            mov dword ptr [eax - 4], ecx
            mov edx, dword ptr [esi + 0x54]
            mov dword ptr [eax], edx
            mov ecx, dword ptr [esi + 0x58]
            mov dword ptr [eax + 4], ecx
            add esp, 8
            add ebx, 4
            add eax, 0xc
            cmp edi, offset gMatchData_0065e5d4
            mov dword ptr [esp + 0x10], edi
            mov dword ptr [esp + 0x14], eax
            jl L004cedc2
    L004cef3f:
            mov ecx, dword ptr [esp + 0x30]
            lea edx, [esp + 0x64]
            push edx
            mov edx, dword ptr [ebp - 0x30]
            call AddBurningPedToSession
    L004cef50:
            mov eax, dword ptr [esp + 0x30]
            add ebp, 0x6c
            inc eax
            cmp eax, 5
            mov dword ptr [esp + 0x30], eax
            jl L004ce7fa
            call AREndPipingSession
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xa8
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
    }
}
