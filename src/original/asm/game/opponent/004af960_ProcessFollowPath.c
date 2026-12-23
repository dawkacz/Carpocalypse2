/* Original assembly of ProcessFollowPath. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004af960
tFollow_path_result C2_NAKED C2_HOOK_FASTCALL ProcessFollowPath(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand, int pPursuit_mode, int pIgnore_end, int pNever_struggle) {
    __asm {
            sub esp, 0x130
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ebx, ebx
            push edi
            mov ebp, dword ptr [esi + 8]
            mov eax, dword ptr [ebp + 0x4e0]
            mov ecx, dword ptr [ebp + 0x50c]
            mov dword ptr [esp + 0x68], eax
            mov eax, edx
            sub eax, ebx
            mov dword ptr [esp + 0x48], ecx
            je L004b10c9
            dec eax
            je L004af9bd
            push 0x4f2
            push offset gMatchFloat_0065bd04
            push 0x4f2
            push offset gMatchFloat_0065bce0
            call BrFatal
            add esp, 0x10
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004af9bd:
            mov eax, dword ptr [esi + 0xf0]
            test ah, 4
            jne L004b0815
            mov edx, dword ptr [esi + 0xb0]
            mov ecx, eax
            shr ecx, 5
            and edx, 0x20
            and ecx, 0x20
            xor edx, ecx
            jne L004b0815
            cmp dword ptr [esp + 0x148], ebx
            jne L004afb9f
            test ah, 2
            jne L004afb9f
            mov eax, dword ptr [esi + 0xc8]
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            lea edx, [eax + 0x3e8]
            cmp ecx, edx
            jbe L004afb9f
            add eax, 0x2710
            cmp ecx, eax
            jae L004afb9f
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            call GetOpponentsSectionFinishNodePoint
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            mov edi, eax
            call GetOpponentsSectionStartNodePoint
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x20
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            fstp dword ptr [esp + 0x14]
            call GetOpponentsSectionFinishNodePoint
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            mov edi, eax
            call GetOpponentsSectionStartNodePoint
            fld dword ptr [edi + 4]
            fsub dword ptr [eax + 4]
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            fstp dword ptr [esp + 0x18]
            call GetOpponentsSectionFinishNodePoint
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            mov edi, eax
            call GetOpponentsSectionStartNodePoint
            fld dword ptr [edi + 8]
            fsub dword ptr [eax + 8]
            mov eax, dword ptr [esi + 8]
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            mov edi, dword ptr [eax + 0x10]
            fstp dword ptr [esp + 0x1c]
            call GetOpponentsSectionStartNodePoint
            fld dword ptr [edi + 0x50]
            _emit 0xd8
        _emit 0x20
            mov ecx, dword ptr [esi + 8]
            mov dx, word ptr [esi + 0xe8]
            mov edi, dword ptr [ecx + 0x10]
            mov ecx, esi
            fstp dword ptr [esp + 0x28]
            call GetOpponentsSectionStartNodePoint
            fld dword ptr [edi + 0x54]
            fsub dword ptr [eax + 4]
            mov edx, dword ptr [esi + 8]
            mov ecx, esi
            mov edi, dword ptr [edx + 0x10]
            mov dx, word ptr [esi + 0xe8]
            fstp dword ptr [esp + 0x2c]
            call GetOpponentsSectionStartNodePoint
            fld dword ptr [edi + 0x58]
            fsub dword ptr [eax + 8]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fld st(1)
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fdivp st(1), st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fsubr dword ptr [esp + 0x28]
            fxch st(2)
            fsubr dword ptr [esp + 0x2c]
            fxch st(1)
            fsubp st(3), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fstp dword ptr [esp + 0x10]
            call GetOpponentsSectionWidth
            fld dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 0x41
            je L004afb9f
            mov eax, dword ptr [esi + 0xf0]
            or ah, 2
            mov dword ptr [esi + 0xf0], eax
    L004afb9f:
            mov eax, dword ptr [esi + 0xc8]
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            add eax, 0x2710
            cmp ecx, eax
            jbe L004afbe8
            mov eax, dword ptr [esi + 0xf0]
            test ah, 2
            jne L004afbe8
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065bca0
            call DoNotDprintf_oppoproc
            add esp, 8
            mov eax, 2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004afbe8:
            mov ecx, dword ptr [ebp + 0x12d0]
            mov eax, dword ptr [ebp + 8]
            or ecx, 0x40000
            mov dword ptr [ebp + 0x12d0], ecx
            mov ecx, 0x100
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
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
            fmul qword ptr [gMatchDouble_0058a5f8]
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gMatchFloat_0058a600]
            fnstsw ax
            test ah, 0x41
            jne L004afc68
            mov edx, dword ptr [esi + 0xf0]
            or edx, ecx
            mov dword ptr [esi + 0xf0], edx
            mov eax, dword ptr [esi + 0xb0]
            or eax, ecx
            mov dword ptr [esi + 0xb0], eax
    L004afc68:
            cmp dword ptr [esi + 0xbc], ebx
            je L004afecc
            mov eax, dword ptr [esi + 0xf0]
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            and eax, 0xff
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], ebx
            mov edi, dword ptr [esi + 0xbc]
            lea eax, [eax + eax*2]
            fild qword ptr [esp + 0x14]
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x18], ebx
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            lea ecx, [eax + eax - 0x2ee]
            lea eax, [edi + 0xabe]
            mov dword ptr [esp + 0x14], ecx
            mov ecx, dword ptr [esi + 8]
            fild qword ptr [esp + 0x14]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], ebx
            fld dword ptr [edx + 4]
            _emit 0xd8
        _emit 0x0d
        _emit 0xf4
        _emit 0xa5
        _emit 0x58
        _emit 0x00
            fsubr st(0), st(1)
            fiadd dword ptr [esp + 0x14]
            fld st(2)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004afd44
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x10]
            sub esp, 8
            add ecx, 0xec
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            push offset gMatchFloat_0065bc78
            call DoNotDprintf_oppoproc
            mov eax, dword ptr [esi + 0xf0]
            add esp, 0x10
            and ah, 0xfd
            mov dword ptr [esi + 0xf0], eax
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0xc8], ecx
            mov dword ptr [esi + 0xbc], ebx
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0xc0], edx
            mov dword ptr [ebp + 0x12c0], ebx
            mov dword ptr [ebp + 0x12b8], ebx
            jmp L004afff9
    L004afd44:
            fld dword ptr [edx + 4]
            fmul dword ptr [gMatchFloat_0058a5f0]
            add edi, 0x7d0
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x14], edi
            fild qword ptr [esp + 0x14]
            fxch st(1)
            fsubp st(1), st(0)
            fadd st(0), st(1)
            fxch st(1)
            fxch st(2)
            fcompp
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L004afe1a
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [ebp + 0x12b8], ebx
            mov dword ptr [esp + 0x18], ebx
            fld dword ptr [eax + 4]
            fmul dword ptr [gMatchFloat_0058a604]
            fld dword ptr [ebp + 0x1254]
            fchs
            fxch st(1)
            fstp dword ptr [ebp + 0x12c0]
            mov ecx, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x14], ecx
            fild qword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a608]
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004afde6
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fadd dword ptr [ebp + 0x1254]
            xor eax, eax
            fstp dword ptr [ebp + 0x1254]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004afde6:
            fld dword ptr [esp + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004afeb7
            fld dword ptr [ebp + 0x1254]
            fsub dword ptr [esp + 0x10]
            xor eax, eax
            fstp dword ptr [ebp + 0x1254]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004afe1a:
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [ebp + 0x12c0], ebx
            mov dword ptr [esp + 0x18], ebx
            fld dword ptr [edx + 4]
            fmul dword ptr [gMatchFloat_0058a610]
            fld dword ptr [ebp + 0x1254]
            fchs
            fxch st(1)
            fstp dword ptr [ebp + 0x12b8]
            mov eax, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x14], eax
            fild qword ptr [esp + 0x14]
            fld st(1)
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a608]
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004afe87
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fadd dword ptr [ebp + 0x1254]
            xor eax, eax
            fstp dword ptr [ebp + 0x1254]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004afe87:
            fld dword ptr [esp + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004afeb7
            fld dword ptr [ebp + 0x1254]
            fsub dword ptr [esp + 0x10]
            xor eax, eax
            fstp dword ptr [ebp + 0x1254]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004afeb7:
            mov dword ptr [ebp + 0x1254], ebx
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004afecc:
            mov edi, dword ptr [esp + 0x148]
            cmp edi, ebx
            je L004afedf
            fld dword ptr [gMatchFloat_0058a614]
            jmp L004afee5
    L004afedf:
            fld dword ptr [gMatchFloat_0058a600]
    L004afee5:
            cmp dword ptr [esp + 0x14c], ebx
            jne L004afff7
            fld dword ptr [esp + 0x10]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004afff9
            mov edx, dword ptr [esi + 0xc0]
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            add edx, 0x7d0
            cmp eax, edx
            jbe L004afff9
            cmp dword ptr [esp + 0x144], ebx
            jne L004aff33
            test dword ptr [esi + 0xf0], ecx
            je L004afff9
    L004aff33:
            fld dword ptr [esp + 0x10]
            movsx eax, word ptr [esi + 0xe8]
            mov ecx, dword ptr [esi + 8]
            sub esp, 8
            add ecx, 0xec
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push eax
            push ecx
            push offset gMatchFloat_0065bc2c
            call DoNotDprintf_oppoproc
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            add esp, 0x14
            cmp edi, ebx
            mov dword ptr [esi + 0xbc], edx
            jne L004affd9
            mov ax, word ptr [esi + 0xec]
            cmp ax, word ptr [esi + 0xe8]
            jne L004affd9
            mov eax, dword ptr [esi + 0xf0]
            mov ecx, eax
            and ecx, 0xff
            cmp ecx, 3
            jb L004affc4
            mov dword ptr [ebp + 0x12b8], ebx
            mov dword ptr [ebp + 0x12c0], ebx
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push edx
            push offset gMatchFloat_0065bbe8
            call DoNotDprintf_oppoproc
            add esp, 8
            mov eax, 2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004affc4:
            lea ecx, [eax + 1]
            xor ecx, eax
            and ecx, 0xff
            xor ecx, eax
            mov dword ptr [esi + 0xf0], ecx
            jmp L004afff9
    L004affd9:
            mov eax, dword ptr [esi + 0xf0]
            mov dx, word ptr [esi + 0xe8]
            and al, 0
            mov word ptr [esi + 0xec], dx
            mov dword ptr [esi + 0xf0], eax
            jmp L004afff9
    L004afff7:
            fstp st(0)
    L004afff9:
            movsx eax, word ptr [esi + 0xe8]
            push esi
            lea ecx, [esp + 0x60]
            push eax
            push ecx
            lea edx, [esp + 0x6c]
            lea ecx, [esp + 0x58]
            call GetStraight
            mov edx, dword ptr [esi + 8]
            mov ebx, eax
            mov ecx, dword ptr [esi + 0xf0]
            mov dword ptr [esp + 0x40], ebx
            mov eax, dword ptr [edx + 0x10]
            test ch, 8
            mov eax, dword ptr [eax + 0x58]
            mov dword ptr [esp + 0x54], eax
            mov edx, dword ptr [edx + 0x10]
            fld dword ptr [esp + 0x54]
            mov eax, dword ptr [edx + 0x50]
            fsub dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x58], eax
            mov eax, dword ptr [ebp + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x70]
            fmul qword ptr [gMatchDouble_0058a5f8]
            fld dword ptr [esp + 0x58]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058a5f8]
            fxch st(2)
            fsub dword ptr [esp + 0x64]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x24]
            je L004b11d3
            fld dword ptr [esi + 0x108]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fld st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004b00fd
            mov ax, word ptr [esi + 0x110]
            and ch, 0xf7
            cmp ax, 0x4e20
            mov dword ptr [esi + 0xf0], ecx
            mov word ptr [esi + 0xe8], ax
            jl L004b0180
            movsx ecx, ax
            push esi
            lea edx, [esp + 0x60]
            push ecx
            push edx
            lea edx, [esp + 0x6c]
            lea ecx, [esp + 0x58]
            call GetStraight
            jmp L004b0180
    L004b00fd:
            mov ecx, dword ptr [esp + 0x5c]
            lea eax, [esp + 0x4c]
            push esi
            push eax
            push ecx
            mov edx, ebx
            lea ecx, [esp + 0x8c]
            call CalcCorners
            lea edx, [esp + 0xf0]
            lea ecx, [esp + 0x80]
            push ebp
            push edx
            push esi
            push ecx
            mov ecx, dword ptr [esp + 0xa4]
            mov edx, eax
            call CalcSOCs
            fild dword ptr [esp + 0x98]
            fld dword ptr [gMatchFloat_0058a618]
            mov edx, eax
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004b11c2
            fstp st(0)
    L004b0154:
            lea eax, [esi + 0xd4]
            mov dword ptr [eax], 0x42a00000
    L004b0160:
            lea ecx, [esp + 0x80]
            push esi
            push ecx
            lea ecx, [esp + 0x5c]
            push ecx
            mov ecx, dword ptr [esp + 0x30]
            push ecx
            push eax
            lea ecx, [esp + 0x104]
            call SetMaxSpeedFromSOCs
    L004b0180:
            mov ecx, dword ptr [esi + 0xf0]
            test ch, 8
            jne L004b02b8
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x60]
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x58]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fsub dword ptr [esp + 0x4c]
            fxch st(3)
            fsub dword ptr [esp + 0x50]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esp + 0x40]
            fsqrt
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchFloat_0058a628]
            fstp dword ptr [esp + 0x44]
            fnstsw ax
            test ah, 0x41
            jne L004b024e
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x20]
            fcom dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x41
            jne L004b0254
            fcom dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L004b0224
            fsub dword ptr [esp + 0x20]
            jmp L004b0254
    L004b0224:
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x44]
            fchs
            fld dword ptr [esp + 0x5c]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fdivp st(1), st(0)
            jmp L004b0254
    L004b024e:
            fld dword ptr [gFLOAT_0058a61c]
    L004b0254:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gMatchFloat_0058a628]
            fnstsw ax
            test ah, 0x41
            jne L004b02a7
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058a628]
            fnstsw ax
            test ah, 0x41
            jne L004b02a7
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x38]
            fchs
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            fdivp st(1), st(0)
            fld dword ptr [gFLOAT_0058a61c]
            jmp L004b035e
    L004b02a7:
            fld dword ptr [gFLOAT_0058a61c]
            fld dword ptr [gFLOAT_0058a61c]
            jmp L004b035e
    L004b02b8:
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esi + 0xfc]
            fxch st(1)
            fsub dword ptr [esi + 0x100]
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            faddp st(2), st(0)
            fcomp dword ptr [gMatchFloat_0058a628]
            fsqrt
            fst dword ptr [esp + 0x34]
            fsub dword ptr [esi + 0x104]
            fnstsw ax
            fdiv dword ptr [esi + 0x10c]
            test ah, 0x41
            jne L004b0331
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esi + 0x104]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            jmp L004b0337
    L004b0331:
            fld dword ptr [gFLOAT_0058a61c]
    L004b0337:
            fld dword ptr [esi + 0x104]
            fmul dword ptr [gFLOAT_0058a620]
            test ch, 0x10
            fdivr qword ptr [gDOUBLE_0058a630]
            jne L004b0358
            fxch st(2)
            fchs
            fxch st(2)
            fchs
            jmp L004b035e
    L004b0358:
            fxch st(1)
            fchs
            fxch st(1)
    L004b035e:
            fld st(2)
            fabs
            fcomp dword ptr [gFLOAT_0058a638]
            fnstsw ax
            test ah, 0x41
            jne L004b0569
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFLOAT_0058a61c]
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058a63c]
            mov dword ptr [esi + 0xd4], 0x40c00000
            fnstsw ax
            test ah, 1
            je L004b0619
            fstp st(0)
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x60]
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x58]
            fld dword ptr [esp + 0x54]
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fld st(3)
            fld st(4)
            fxch st(4)
            fst dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x40]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(3)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x38]
            faddp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 1
            je L004b041b
            fstp st(0)
            fld dword ptr [gFLOAT_0058a61c]
            fld dword ptr [gFLOAT_0058a61c]
            jmp L004b043c
    L004b041b:
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058a638]
            fld dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            je L004b043c
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
    L004b043c:
            fld dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x40]
            fsubrp st(3), st(0)
            fsub st(0), st(1)
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fxch st(1)
            fld st(4)
            fmul st(0), st(5)
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x18]
            fxch st(4)
            fcomp dword ptr [gFLOAT_0058a61c]
            faddp st(2), st(0)
            fnstsw ax
            fchs
            fxch st(1)
            fsqrt
            test ah, 0x40
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [esp + 0x20]
            fstp st(1)
            jne L004b04b6
            fld dword ptr [esp + 0x20]
            fcomp dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x40
            jne L004b04b6
            fld dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x20]
            fdivp st(1), st(0)
    L004b04b6:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058a640]
            fld dword ptr [ebp + 0x1258]
            fnstsw ax
            test ah, 1
            jne L004b04d7
            fmul dword ptr [gMatchFloat_0058a640]
            fdiv dword ptr [esp + 0x24]
    L004b04d7:
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fld st(1)
            fxch st(3)
            fchs
            fxch st(1)
            faddp st(4), st(0)
            fxch st(3)
            fcomp dword ptr [gFLOAT_0058a61c]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fstp st(0)
            fnstsw ax
            test ah, 0x41
            jne L004b0619
            mov eax, dword ptr [esi + 0xc4]
            xor edx, edx
            cmp eax, edx
            jne L004b052b
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [esi + 0xf4], edx
            mov dword ptr [esi + 0xc4], eax
            jmp L004b0552
    L004b052b:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edi, ecx
            sub edi, eax
            cmp edi, 0x1388
            jbe L004b0552
            mov eax, dword ptr [esi + 0xf4]
            mov dword ptr [esi + 0xc4], ecx
            xor eax, 1
            mov dword ptr [esi + 0xf4], eax
    L004b0552:
            cmp dword ptr [esi + 0xf4], edx
            je L004b061b
            fmul dword ptr [gFLOAT_0058a644]
            jmp L004b061b
    L004b0569:
            fld dword ptr [esi + 0xd4]
            fcomp dword ptr [gMatchFloat_0058a648]
            xor edx, edx
            mov dword ptr [esi + 0xc4], edx
            fnstsw ax
            test ah, 0x41
            jne L004b05a6
            fld st(1)
            fld dword ptr [gMatchFloat_0058a648]
            fsub dword ptr [esi + 0xd4]
            fxch st(1)
            fabs
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esi + 0xd4]
            fstp dword ptr [esi + 0xd4]
    L004b05a6:
            fld dword ptr [esp + 0x24]
            fcomp dword ptr [gMatchFloat_0058a640]
            fld dword ptr [ebp + 0x1258]
            fnstsw ax
            test ah, 1
            jne L004b05c7
            fmul dword ptr [gMatchFloat_0058a640]
            fdiv dword ptr [esp + 0x24]
    L004b05c7:
            fxch st(3)
            fmul dword ptr [gFLOAT_0058a64c]
            fsub st(0), st(2)
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fadd st(0), st(2)
            fxch st(2)
            fstp st(0)
            fstp st(0)
            fcom dword ptr [ebp + 0x1258]
            fnstsw ax
            test ah, 0x41
            jne L004b05f6
            fstp st(0)
            fld dword ptr [ebp + 0x1258]
            jmp L004b061b
    L004b05f6:
            fld dword ptr [ebp + 0x1258]
            fld st(1)
            fxch st(1)
            fchs
            fstp dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            je L004b061b
            fstp st(0)
            fld dword ptr [esp + 0x20]
            jmp L004b061b
    L004b0619:
            xor edx, edx
    L004b061b:
            xor ecx, ecx
            mov cx, word ptr [ebp + 0x80]
            and cl, 0
            cmp ecx, 0x300
            jne L004b0637
            fld dword ptr [gCop_speed_factor]
            jmp L004b063d
    L004b0637:
            fld dword ptr [gOpponent_speed_factor]
    L004b063d:
            fcom dword ptr [gFLOAT_0058a638]
            fnstsw ax
            test ah, 1
            je L004b0652
            fld dword ptr [gFLOAT_0058a638]
            jmp L004b0654
    L004b0652:
            fld st(0)
    L004b0654:
            mov ecx, dword ptr [esp + 0x68]
            cmp ecx, 0x32
            jle L004b0677
            cmp ecx, 0x62
            jge L004b067c
            lea eax, [ecx - 0x32]
            mov dword ptr [esp + 0x68], eax
            fild dword ptr [esp + 0x68]
            fmul dword ptr [gMatchFloat_0058a650]
            fsubp st(1), st(0)
            jmp L004b0682
    L004b0677:
            cmp ecx, 0x62
            jl L004b0682
    L004b067c:
            fsub dword ptr [gMatchFloat_0058a654]
    L004b0682:
            mov eax, dword ptr [esp + 0x48]
            cmp eax, 0x32
            jle L004b06a5
            cmp eax, 0x62
            jge L004b06aa
            lea edi, [eax - 0x32]
            mov dword ptr [esp + 0x48], edi
            fild dword ptr [esp + 0x48]
            fmul dword ptr [gMatchFloat_0058a658]
            fsubp st(1), st(0)
            jmp L004b06b0
    L004b06a5:
            cmp eax, 0x62
            jl L004b06b0
    L004b06aa:
            fsub dword ptr [gMatchFloat_0058a65c]
    L004b06b0:
            cmp ecx, 0x63
            jge L004b06ba
            cmp eax, 0x63
            jl L004b06c2
    L004b06ba:
            fstp st(0)
            fld dword ptr [gFLOAT_0058a61c]
    L004b06c2:
            fld dword ptr [esi + 0xd4]
            mov ecx, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x18], edx
            fmul st(0), st(2)
            mov dword ptr [esp + 0x14], ecx
            fsub dword ptr [esp + 0x10]
            fild qword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a63c]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fsub dword ptr [esi + 0xd0]
            fmul dword ptr [gMatchFloat_0058a660]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fdivp st(1), st(0)
            fmul dword ptr [gFLOAT_0058a64c]
            fadd dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0xcc]
            fstp st(1)
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004b0727
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004b0727:
            fld dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fchs
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L004b0746
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004b0746:
            fld st(0)
            fld dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esi + 0xcc]
            fstp dword ptr [esi + 0xd0]
            mov eax, dword ptr [ebp + 8]
            fmul dword ptr [eax + 4]
            fcom dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x41
            jne L004b077b
            fstp dword ptr [ebp + 0x12b8]
            mov dword ptr [ebp + 0x12c0], edx
            jmp L004b0789
    L004b077b:
            fchs
            fstp dword ptr [ebp + 0x12c0]
            mov dword ptr [ebp + 0x12b8], edx
    L004b0789:
            mov ecx, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x18], edx
            fld st(0)
            mov dword ptr [esp + 0x14], ecx
            fild qword ptr [esp + 0x14]
            fxch st(1)
            fsub dword ptr [ebp + 0x1254]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a608]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004b07e3
            fstp st(0)
            fstp st(0)
            fld dword ptr [esp + 0x10]
            fadd dword ptr [ebp + 0x1254]
            xor eax, eax
            fstp dword ptr [ebp + 0x1254]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b07e3:
            fld dword ptr [esp + 0x10]
            fchs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004b0800
            fstp st(0)
            fld dword ptr [ebp + 0x1254]
            fsub dword ptr [esp + 0x10]
    L004b0800:
            fstp dword ptr [ebp + 0x1254]
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b0815:
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            call GetOpponentsSectionStartNodePoint
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            mov ebx, eax
            call GetOpponentsSectionFinishNodePoint
            mov ecx, dword ptr [esi + 0xf0]
            mov edi, eax
            mov eax, dword ptr [esi + 0xb0]
            mov edx, ecx
            and eax, 0x20
            shr edx, 5
            mov ebp, eax
            and edx, 0x20
            and ebp, 0xffffffe0
            xor edx, ebp
            je L004b0cc2
            and ch, 0xfb
            shl eax, 5
            or ecx, eax
            mov dword ptr [esi + 0xf0], ecx
            mov eax, dword ptr [esi + 8]
            test ch, 4
            je L004b0b39
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065bbd4
            call DoNotDprintf_oppoproc
            fld dword ptr [edi + 4]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 4]
            mov ecx, dword ptr [esi + 8]
            add esp, 8
            fld dword ptr [edi + 8]
            mov eax, dword ptr [ecx + 0x10]
            fsub dword ptr [ebx + 8]
            fld dword ptr [eax + 0x58]
            fld dword ptr [eax + 0x54]
            fsub dword ptr [ebx + 4]
            fxch st(4)
            fst dword ptr [esp + 0x14]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fsub dword ptr [ebx + 8]
            fmul dword ptr [esp + 0x1c]
            faddp st(1), st(0)
            fld dword ptr [eax + 0x50]
            _emit 0xd8
        _emit 0x23
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fst dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 1
            je L004b0923
            mov edx, dword ptr [ebx]
            mov dword ptr [esi + 0xdc], edx
            mov eax, dword ptr [ebx + 4]
            mov dword ptr [esi + 0xe0], eax
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [esi + 0xe4], ecx
            jmp L004b09b8
    L004b0923:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [gFLOAT_0058a638]
            fnstsw ax
            test ah, 0x41
            jne L004b0950
            mov edx, dword ptr [edi]
            mov dword ptr [esi + 0xdc], edx
            mov eax, dword ptr [edi + 4]
            mov dword ptr [esi + 0xe0], eax
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [esi + 0xe4], ecx
            jmp L004b09b8
    L004b0950:
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld st(1)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(3)
            fstp dword ptr [esi + 0xdc]
            fstp dword ptr [esi + 0xe0]
            fxch st(1)
            fstp dword ptr [esi + 0xe4]
            _emit 0xd9
        _emit 0x03
            fadd st(0), st(1)
            fstp dword ptr [esi + 0xdc]
            fstp st(0)
            fld dword ptr [ebx + 4]
            fadd dword ptr [esp + 0x10]
            fstp dword ptr [esi + 0xe0]
            fld dword ptr [ebx + 8]
            fadd dword ptr [esp + 0x20]
            fstp dword ptr [esi + 0xe4]
    L004b09b8:
            mov edx, dword ptr [gFrame_period_for_this_munging]
            xor edi, edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], edi
            fild qword ptr [esp + 0x14]
            fld dword ptr [esi + 0xdc]
            fxch st(1)
            fmul qword ptr [gMatchDouble_0058a668]
            fld dword ptr [esi + 0xe0]
            mov eax, dword ptr [esi + 8]
            mov ecx, esi
            fld dword ptr [esi + 0xe4]
            mov eax, dword ptr [eax + 0x10]
            fld st(2)
            fxch st(4)
            fsub dword ptr [eax + 0x50]
            fxch st(2)
            fsub dword ptr [eax + 0x54]
            fxch st(1)
            fsub dword ptr [eax + 0x58]
            fxch st(4)
            fmul dword ptr [gMatchFloat_0058a648]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            call TurnOpponentPhysicsOff
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 1
            je L004b0a99
            mov eax, dword ptr [esi + 0xdc]
            mov dword ptr [esi + 0xf8], edi
            mov ecx, dword ptr [esi + 8]
            fstp st(0)
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [edx + 0x50], eax
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xe0]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [edx + 0x54], eax
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 0xe4]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [edx + 0x58], eax
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b0a99:
            fcom dword ptr [gFLOAT_0058a670]
            mov dword ptr [esi + 0xf8], 1
            fnstsw ax
            test ah, 0x41
            jne L004b0ad4
            fdivr qword ptr [gDOUBLE_0058a630]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            jmp L004b0ae8
    L004b0ad4:
            fstp st(0)
            fld dword ptr [gFLOAT_0058a638]
            fld dword ptr [gFLOAT_0058a61c]
            fld dword ptr [gFLOAT_0058a61c]
    L004b0ae8:
            fld dword ptr [esp + 0x24]
            mov ecx, dword ptr [esi + 8]
            xor eax, eax
            fmul st(0), st(3)
            mov ecx, dword ptr [ecx + 0x10]
            fld dword ptr [esp + 0x24]
            fxch st(1)
            fadd dword ptr [ecx + 0x50]
            fxch st(1)
            fmul st(0), st(3)
            fld dword ptr [esp + 0x24]
            fmul st(0), st(3)
            fxch st(2)
            fstp dword ptr [ecx + 0x50]
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 0x10]
            fadd dword ptr [ecx + 0x54]
            fstp dword ptr [ecx + 0x54]
            mov ecx, dword ptr [esi + 8]
            mov ecx, dword ptr [ecx + 0x10]
            fadd dword ptr [ecx + 0x58]
            fstp dword ptr [ecx + 0x58]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b0b39:
            mov ecx, dword ptr [eax + 0x10]
            lea edx, [eax + 0xec]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [ecx + 0x50]
            push edx
            push offset gMatchFloat_0065bba4
            fstp dword ptr [esp + 0x30]
            mov edx, dword ptr [eax + 0x10]
            fld dword ptr [edi + 4]
            fsub dword ptr [edx + 0x54]
            fld dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            mov eax, dword ptr [eax + 0x10]
            fld dword ptr [edi + 8]
            fsub dword ptr [eax + 0x58]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fst dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp dword ptr [esp + 0x50]
            call DoNotDprintf_oppoproc
            xor ebp, ebp
            add esp, 8
            cmp word ptr [esi + 0xe8], bp
            jge L004b0bac
            mov ecx, offset gMatchData_0065bb74
            call PDFatalError
    L004b0bac:
            mov dx, word ptr [esi + 0xe8]
            push 1
            mov ecx, esi
            call GetOpponentsSectionMaxSpeed
            cmp eax, 0xff
            jge L004b0bea
            mov dx, word ptr [esi + 0xe8]
            push 1
            mov ecx, esi
            call GetOpponentsSectionMaxSpeed
            mov dword ptr [esp + 0x48], eax
            fild dword ptr [esp + 0x48]
            fmul qword ptr [gMatchDouble_0058a678]
            fstp dword ptr [esp + 0x10]
            jmp L004b0c79
    L004b0bea:
            mov dx, word ptr [esi + 0xe8]
            push 1
            mov ecx, esi
            call GetOpponentsSectionMinSpeed
            test eax, eax
            jle L004b0c22
            mov dx, word ptr [esi + 0xe8]
            push 1
            mov ecx, esi
            call GetOpponentsSectionMinSpeed
            mov dword ptr [esp + 0x48], eax
            fild dword ptr [esp + 0x48]
            fmul qword ptr [gMatchDouble_0058a678]
            fstp dword ptr [esp + 0x10]
            jmp L004b0c79
    L004b0c22:
            fld dword ptr [esp + 0x48]
            fadd st(0), st(0)
            fld dword ptr [gMatchFloat_0058a684]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004b0c3f
            fld dword ptr [gMatchFloat_0058a684]
            jmp L004b0c41
    L004b0c3f:
            fld st(0)
    L004b0c41:
            fcomp dword ptr [gFLOAT_0058a638]
            fnstsw ax
            test ah, 0x41
            jne L004b0c6f
            fld dword ptr [gMatchFloat_0058a684]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004b0c69
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x40e00000
            jmp L004b0c79
    L004b0c69:
            fstp dword ptr [esp + 0x10]
            jmp L004b0c79
    L004b0c6f:
            fstp st(0)
            mov dword ptr [esp + 0x10], 0x3f800000
    L004b0c79:
            mov ecx, dword ptr [esp + 0x10]
            mov dx, word ptr [esi + 0xe8]
            push ecx
            mov ecx, esi
            call RematerialiseOpponentOnThisSection
            test eax, eax
            je L004b0cb1
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x12c0], ebp
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x12b8], ebp
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b0cb1:
            mov eax, dword ptr [esi + 0xf0]
            or ah, 4
            mov dword ptr [esi + 0xf0], eax
            jmp L004b0cc4
    L004b0cc2:
            xor ebp, ebp
    L004b0cc4:
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x18], ebp
            mov eax, dword ptr [edx + 8]
            fild qword ptr [esp + 0x14]
            mov dword ptr [eax + 0x68], ebp
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [ecx + 8]
            fmul qword ptr [gMatchDouble_0058a668]
            mov dword ptr [edx + 0x6c], 0x4225999a
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            fmul dword ptr [gMatchFloat_0058a648]
            mov dword ptr [ecx + 0x70], ebp
            mov eax, dword ptr [esi + 0xf8]
            cmp eax, ebp
            fst dword ptr [esp + 0x24]
            je L004b0ea7
            mov edx, dword ptr [esi + 8]
            fld dword ptr [esi + 0xdc]
            mov ecx, dword ptr [edx + 0x10]
            fld dword ptr [esi + 0xe0]
            fsub dword ptr [ecx + 0x54]
            fxch st(1)
            fsub dword ptr [ecx + 0x50]
            fld dword ptr [esi + 0xe4]
            fsub dword ptr [ecx + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom st(1)
            fnstsw ax
            test ah, 1
            je L004b0dda
            mov edx, dword ptr [esi + 0xdc]
            mov dword ptr [esi + 0xf8], ebp
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            mov ecx, dword ptr [eax + 0x10]
            fstp st(0)
            mov dword ptr [ecx + 0x50], edx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xe0]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ecx + 0x54], edx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 0xe4]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ecx + 0x58], edx
            mov eax, dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x23
            lea edx, [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [edi + 4]
            fsub dword ptr [ebx + 4]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [edi + 8]
            fsub dword ptr [ebx + 8]
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax + 0x10]
            call PointActorAlongThisBloodyVector
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b0dda:
            fcom dword ptr [gFLOAT_0058a670]
            fnstsw ax
            test ah, 0x41
            jne L004b0e13
            fdivr qword ptr [gDOUBLE_0058a630]
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x1c]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            fstp dword ptr [esp + 0x1c]
            jmp L004b0e29
    L004b0e13:
            fstp st(0)
            fld dword ptr [gFLOAT_0058a638]
            fld dword ptr [gFLOAT_0058a61c]
            mov dword ptr [esp + 0x1c], 0
    L004b0e29:
            fld st(2)
            fmul st(0), st(2)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(3)
            fst dword ptr [esp + 0x14]
            fadd dword ptr [ecx + 0x50]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fxch st(3)
            fstp dword ptr [ecx + 0x50]
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x34]
            fld dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 0x10]
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            fadd dword ptr [eax + 0x54]
            fld st(3)
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [ecx + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            mov eax, dword ptr [esi + 8]
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x38]
            fxch st(2)
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [eax + 0x10]
            fxch st(1)
            fstp st(0)
            fstp st(0)
            call PointActorAlongThisBloodyVector
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b0ea7:
            fcom dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x41
            jne L004b1083
    L004b0eb8:
            mov ecx, dword ptr [esi + 8]
            _emit 0xd9
        _emit 0x07
            mov edx, dword ptr [ecx + 0x10]
            fsub dword ptr [edx + 0x50]
            fstp dword ptr [esp + 0x28]
            mov eax, dword ptr [ecx + 0x10]
            fld dword ptr [edi + 4]
            fsub dword ptr [eax + 0x54]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [ecx + 0x10]
            fld dword ptr [edi + 8]
            fsub dword ptr [edx + 0x58]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            fst dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom st(1)
            fnstsw ax
            test ah, 1
            je L004b0fd2
            mov eax, dword ptr [ecx + 0x10]
            mov ecx, dword ptr [edi]
            fxch st(1)
            fsub st(0), st(1)
            mov dword ptr [eax + 0x50], ecx
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edi + 4]
            mov eax, dword ptr [edx + 0x10]
            fstp dword ptr [esp + 0x24]
            mov dword ptr [eax + 0x54], ecx
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edi + 8]
            mov eax, dword ptr [edx + 0x10]
            fstp st(0)
            mov dword ptr [eax + 0x58], ecx
            mov ecx, esi
            movsx edx, word ptr [esi + 0xe8]
            call GetOpponentsRealSection
            movsx edx, word ptr [esi + 0xe8]
            push eax
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push edx
            push eax
            push offset gMatchFloat_0065bb34
            call DoNotDprintf_oppoproc
            mov dx, word ptr [esi + 0xe8]
            add esp, 0x10
            mov ecx, esi
            call GetOpponentsNextSection
            cmp ax, 0xffff
            mov word ptr [esi + 0xe8], ax
            je L004b1048
            movsx edx, ax
            mov ecx, esi
            call GetOpponentsRealSection
            movsx ecx, word ptr [esi + 0xe8]
            mov edx, dword ptr [esi + 8]
            push eax
            add edx, 0xec
            push ecx
            push edx
            push offset gMatchFloat_0065baf8
            call DoNotDprintf_oppoproc
            mov dx, word ptr [esi + 0xe8]
            add esp, 0x10
            mov ecx, esi
            call GetOpponentsSectionStartNodePoint
            mov dx, word ptr [esi + 0xe8]
            mov ecx, esi
            call GetOpponentsSectionFinishNodePoint
            fld dword ptr [esp + 0x24]
            mov edi, eax
            jmp L004b1035
    L004b0fd2:
            fxch st(1)
            fdiv st(0), st(1)
            fxch st(1)
            fstp st(0)
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [gFLOAT_0058a61c]
            fxch st(2)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            mov ecx, dword ptr [ecx + 0x10]
            fld dword ptr [esp + 0x28]
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [esp + 0x2c]
            mov eax, dword ptr [eax + 0x10]
            fadd dword ptr [eax + 0x54]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [esp + 0x30]
            mov eax, dword ptr [ecx + 0x10]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
    L004b1035:
            fcom dword ptr [gFLOAT_0058a61c]
            fnstsw ax
            test ah, 0x41
            je L004b0eb8
            jmp L004b1083
    L004b1048:
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x12b8], ebp
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x12c0], ebp
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            push ecx
            push offset gMatchFloat_0065bab8
            call DoNotDprintf_oppoproc
            add esp, 8
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b1083:
            mov esi, dword ptr [esi + 8]
            fstp st(0)
            mov edx, dword ptr [esi + 0x10]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [edx + 0x50]
            lea edx, [esp + 0x28]
            fstp dword ptr [esp + 0x28]
            mov eax, dword ptr [esi + 0x10]
            fld dword ptr [edi + 4]
            fsub dword ptr [eax + 0x54]
            fstp dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esi + 0x10]
            fld dword ptr [edi + 8]
            fsub dword ptr [ecx + 0x58]
            fstp dword ptr [esp + 0x30]
            mov ecx, dword ptr [esi + 0x10]
            call PointActorAlongThisBloodyVector
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b10c9:
            mov ecx, esi
            call GetOpponentsFirstSection
            movsx edx, ax
            mov ecx, esi
            mov word ptr [esi + 0xea], ax
            mov word ptr [esi + 0xe8], ax
            call GetOpponentsRealSection
            mov edx, dword ptr [esi + 8]
            add edx, 0xec
            push eax
            push edx
            push offset gMatchFloat_0065ba74
            call DoNotDprintf_oppoproc
            mov edi, dword ptr [esi + 0xf0]
            mov dword ptr [esi + 0xbc], ebx
            and edi, 0xfffffeff
            add esp, 0xc
            mov dword ptr [esi + 0xf0], edi
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov eax, edi
            mov dword ptr [esi + 0xc0], ecx
            and ah, 0xf3
            mov dword ptr [esi + 0xcc], ebx
            mov dword ptr [esi + 0xd0], ebx
            mov edx, dword ptr [gTime_stamp_for_this_munging]
            or ah, 2
            mov dword ptr [esi + 0xc8], edx
            mov word ptr [esi + 0xec], 0xffff
            mov dword ptr [esi + 0xf0], eax
            test byte ptr [esi + 0xb0], 0x28
            jne L004b11b3
            mov eax, dword ptr [esi + 8]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065ba34
            call DoNotDprintf_oppoproc
            mov ebp, dword ptr [ebp + 8]
            add esp, 8
            fld dword ptr [ebp + 0x68]
            fld dword ptr [ebp + 0x6c]
            fld dword ptr [ebp + 0x70]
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
            push ecx
            mov ecx, esi
            fsqrt
            fstp st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call RematerialiseOpponentOnNearestSection
    L004b11b3:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x130
            ret 0xc
    L004b11c2:
            fstp dword ptr [esi + 0xd4]
            lea eax, [esi + 0xd4]
            jmp L004b0160
    L004b11d3:
            mov edx, dword ptr [esp + 0x5c]
            lea eax, [esp + 0x4c]
            push esi
            push eax
            push edx
            mov edx, ebx
            lea ecx, [esp + 0x8c]
            call CalcCorners
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x60]
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fsub dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fld dword ptr [esp + 0x58]
            fxch st(3)
            fst dword ptr [esp + 0x34]
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fsub dword ptr [esp + 0x4c]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(4)
            fsub dword ptr [esp + 0x50]
            fxch st(4)
            faddp st(2), st(0)
            movsx edi, word ptr [esi + 0xe8]
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fsqrt
            mov dword ptr [esp + 0x34], eax
            fxch st(3)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            mov dword ptr [esp + 0x20], 0
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x70]
            fstp st(0)
    L004b125d:
            mov edx, edi
            mov ecx, esi
            call GetOpponentsNextSection
            cmp eax, ebx
            mov dword ptr [esp + 0x6c], eax
            je L004b12c3
            mov edx, edi
            mov ecx, esi
            call GetOpponentsSectionFinishNodePoint
            mov edx, edi
            mov ecx, esi
            mov ebx, eax
            call GetOpponentsSectionStartNodePoint
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            _emit 0xd8
        _emit 0x23
            fxch st(1)
            fsub dword ptr [ebx + 8]
            fxch st(1)
            fst dword ptr [esp + 0x74]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x74]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fadd dword ptr [esp + 0x20]
            fst dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x70]
            fnstsw ax
            test ah, 1
            je L004b12c3
            mov edi, dword ptr [esp + 0x6c]
            mov ebx, dword ptr [esp + 0x40]
            jmp L004b125d
    L004b12c3:
            mov ebx, dword ptr [esp + 0x34]
            lea ecx, [esp + 0xf0]
            push ebp
            push ecx
            lea edx, [esp + 0x88]
            push esi
            push edx
            mov edx, ebx
            mov ecx, edi
            call CalcSOCs
            test ebx, ebx
            mov edx, eax
            je L004b0154
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            mov eax, dword ptr [gFrame_period_for_this_munging]
            mov dword ptr [esp + 0x38], 0
            mov dword ptr [esp + 0x34], eax
            fild qword ptr [esp + 0x34]
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fsqrt
            fxch st(1)
            fxch st(1)
            fsub dword ptr [esp + 0x8c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a624]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a620]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L004b0154
            mov ecx, dword ptr [esp + 0x90]
            mov edx, dword ptr [esi + 0xf0]
            and ecx, 1
            mov eax, dword ptr [esp + 0x80]
            shl ecx, 0xc
            and dh, 0xef
            mov dword ptr [esi + 0xfc], eax
            mov eax, dword ptr [esp + 0x8c]
            or ecx, edx
            mov edx, dword ptr [esp + 0x88]
            or ch, 8
            mov dword ptr [esi + 0xf0], ecx
            mov ecx, dword ptr [esp + 0x84]
            mov dword ptr [esi + 0x104], edx
            mov edx, dword ptr [esp + 0x94]
            mov dword ptr [esi + 0x100], ecx
            mov ecx, esi
            mov dword ptr [esi + 0x108], eax
            mov dword ptr [esi + 0x110], edx
            call GetOpponentsSectionWidth
            fstp dword ptr [esi + 0x10c]
            jmp L004b0180
            nop
            nop
            nop
    }
}
