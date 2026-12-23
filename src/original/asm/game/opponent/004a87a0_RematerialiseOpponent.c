/* Original assembly of RematerialiseOpponent. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a87a0
int C2_NAKED C2_HOOK_FASTCALL RematerialiseOpponent(tOpponent_spec* pOpponent_spec, br_scalar pSpeed) {
    __asm {
            sub esp, 0x90
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            xor ebp, ebp
            mov eax, dword ptr [esi + 8]
            mov dword ptr [esp + 0x18], ebp
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x50], ebp
            mov edi, dword ptr [eax + 0x10]
            add edi, 0x2c
            fld dword ptr [edi + 0x20]
            fld dword ptr [edi + 0x18]
            fpatan
            fmul qword ptr [DAT_0058a4a8]
            call _ftol
            mov ebx, 0x3ffc
            sub ebx, eax
            mov al, byte ptr [esi + 0xb0]
            test al, 8
            mov dword ptr [esp + 0x54], ebx
            je L004a8814
            mov eax, dword ptr [esp + 0x10]
            add eax, 0xec
            push eax
            push offset gMatchFloat_0065a4d8
            call DoNotDprintf_opponent
            add esp, 8
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 4
    L004a8814:
            mov ecx, dword ptr [gRematerialisation_count]
            push edi
            inc ecx
            mov dword ptr [gRematerialisation_count], ecx
            lea ecx, [esp + 0x68]
            push ecx
            call BrMatrix34Copy
            mov edx, dword ptr [esi + 8]
            add esp, 8
            mov eax, dword ptr [edx + 8]
            mov edx, dword ptr [eax + 0x19c]
            or dh, 1
            mov dword ptr [eax + 0x19c], edx
            mov eax, dword ptr [esi + 8]
            mov edx, 1
            mov ecx, dword ptr [eax + 0x10]
            mov byte ptr [ecx + 0x20], 0
            mov ecx, esi
            call PipeSingleOppoRenderage
            mov eax, dword ptr [esi + 0xb0]
            test al, 8
            jne L004a886c
            or al, 8
            mov dword ptr [esi + 0xb0], eax
    L004a886c:
            mov dword ptr [gActive_car_list_rebuild_required], 1
            call RebuildActiveCarList
            jmp L004a8883
    L004a887d:
            mov ebx, dword ptr [esp + 0x54]
            xor ebp, ebp
    L004a8883:
            mov ecx, dword ptr [gRematerialisation_extra_attempts]
            push ebx
            inc ecx
            push edi
            mov dword ptr [gRematerialisation_extra_attempts], ecx
            mov ecx, dword ptr [esp + 0x20]
            fld dword ptr [edi + 0x24]
            fld dword ptr [edi + 0x28]
            fld dword ptr [edi + 0x2c]
            fxch st(2)
            fmul qword ptr [DAT_0058a4b0]
            fxch st(1)
            fmul qword ptr [DAT_0058a4b0]
            fxch st(2)
            fmul qword ptr [DAT_0058a4b0]
            fld st(1)
            fld st(2)
            fxch st(1)
            fstp dword ptr [edi + 0x24]
            fxch st(3)
            fstp dword ptr [edi + 0x28]
            inc ecx
            fstp dword ptr [edi + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            mov edx, dword ptr [edi + 0x28]
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x38], edx
            mov eax, dword ptr [edi + 0x2c]
            fstp st(0)
            mov dword ptr [esp + 0x3c], eax
            call BrMatrix34RotateY
            fld dword ptr [esp + 0x34]
            add esp, 8
            lea ecx, [esp + 0x2c]
            fstp dword ptr [edi + 0x24]
            fld dword ptr [esp + 0x30]
            push ebp
            push 0xc2c80000
            fstp dword ptr [edi + 0x28]
            fld dword ptr [esp + 0x3c]
            push ebp
            push ecx
            fstp dword ptr [edi + 0x2c]
            call BrVector3SetFloat
            mov edx, dword ptr [edi + 0x24]
            add esp, 0x10
            mov dword ptr [esp + 0x20], edx
            mov ecx, dword ptr [edi + 0x28]
            mov dword ptr [esp + 0x24], ecx
            lea eax, [esp + 0x1c]
            fld dword ptr [esp + 0x24]
            fsub dword ptr [DAT_0058a4b8]
            lea edx, [esp + 0x38]
            push eax
            mov eax, dword ptr [edi + 0x2c]
            push edx
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x30], eax
            call FUN_0041e360
            fld dword ptr [esp + 0x24]
            fsub dword ptr [DAT_0058a4bc]
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x58]
            push ecx
            push edx
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            call FUN_0041e360
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            je L004a8a0b
            push ebp
            push 0xc0a051ec
            lea eax, [esp + 0x34]
            push ebp
            push eax
            call BrVector3SetFloat
            fld dword ptr [esp + 0x34]
            fsub dword ptr [DAT_0058a47c]
            add esp, 0x10
            xor ebx, ebx
            fstp dword ptr [esp + 0x24]
    L004a89ac:
            fld dword ptr [esp + 0x24]
            fsub dword ptr [DAT_0058a4c0]
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x58]
            push ecx
            push edx
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            call FUN_0041e360
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            jne L004a89e8
            inc ebx
            cmp ebx, 0x14
            jl L004a89ac
    L004a89e8:
            fld dword ptr [esp + 0x14]
            inc ebx
            mov dword ptr [esp + 0x10], ebx
            fild dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [DAT_0058a4c4]
            fxch st(1)
            fmul dword ptr [DAT_0058a4c8]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x14]
    L004a8a0b:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L004a8a3c
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x58]
            mov ecx, dword ptr [esp + 0x5c]
            mov edx, dword ptr [esp + 0x60]
            mov dword ptr [esp + 0x38], eax
            fchs
            fstp dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x3c], ecx
            mov dword ptr [esp + 0x40], edx
    L004a8a3c:
            fld dword ptr [esp + 0x1c]
            fabs
            fcomp dword ptr [gOppo_pursuit_one]
            fnstsw ax
            test ah, 0x41
            je L004a8ae4
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [DAT_0058a47c]
            fld dword ptr [edi + 0x20]
            fxch st(1)
            fsub dword ptr [gOppo_pursuit_minimum_velocity_ratio]
            fld dword ptr [edi + 0x18]
            fld dword ptr [edi + 0x1c]
            fxch st(2)
            fsubr dword ptr [edi + 0x28]
            fstp dword ptr [edi + 0x28]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xe8
        _emit 0x2d
        _emit 0xd9
        _emit 0x0c
        _emit 0x00
            fmul qword ptr [DAT_0058a4a8]
            call _ftol
            push eax
            push edi
            call BrMatrix34PreRotateX
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul dword ptr [esp + 0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 8
            faddp st(1), st(0)
            _emit 0xe8
        _emit 0xf1
        _emit 0xd8
        _emit 0x0c
        _emit 0x00
            fmul qword ptr [DAT_0058a4d0]
            call _ftol
            push eax
            push edi
            call BrMatrix34PreRotateZ
            add esp, 8
    L004a8ae4:
            fld dword ptr [edi + 0x18]
            mov eax, dword ptr [esi + 8]
            push edi
            fchs
            fstp dword ptr [eax + 0x70]
            fld dword ptr [edi + 0x1c]
            mov ecx, dword ptr [esi + 8]
            fchs
            fstp dword ptr [ecx + 0x74]
            fld dword ptr [edi + 0x20]
            mov edx, dword ptr [esi + 8]
            fchs
            fstp dword ptr [edx + 0x78]
            mov eax, dword ptr [esi + 8]
            lea ecx, [eax + 0x58]
            add eax, 0x4c
            push ecx
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 8]
            add esp, 0xc
            fld dword ptr [eax + 0x4c]
            fmul dword ptr [DAT_0058a4d8]
            fstp dword ptr [eax + 0x4c]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [DAT_0058a4d8]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x54]
            fmul dword ptr [DAT_0058a4d8]
            fstp dword ptr [eax + 0x54]
            fld dword ptr [edi + 0x24]
            fld dword ptr [edi + 0x28]
            fld dword ptr [edi + 0x2c]
            fxch st(2)
            fmul qword ptr [DAT_0058a4e0]
            fxch st(1)
            fmul qword ptr [DAT_0058a4e0]
            fxch st(2)
            fmul qword ptr [DAT_0058a4e0]
            fxch st(1)
            fstp dword ptr [edi + 0x24]
            fxch st(1)
            fstp dword ptr [edi + 0x28]
            fstp dword ptr [edi + 0x2c]
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [edx + 0x44]
            mov dword ptr [eax + 0x68], ecx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [edx + 0x48]
            mov dword ptr [eax + 0x6c], ecx
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 0x10]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [edx + 0x4c]
            mov dword ptr [eax + 0x70], ecx
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 8]
            fld dword ptr [eax + 0x68]
            fchs
            fstp dword ptr [eax + 0x68]
            mov eax, dword ptr [esi + 8]
            mov eax, dword ptr [eax + 8]
            fld dword ptr [eax + 0x6c]
            fchs
            fstp dword ptr [eax + 0x6c]
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x70]
            fchs
            fstp dword ptr [eax + 0x70]
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [edx + 8]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fld dword ptr [ecx + 0x68]
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [DAT_0058a4e8]
            fnstsw ax
            test ah, 0x41
            jne L004a8c3b
            fdivr qword ptr [DAT_0058a4a0]
            fld dword ptr [ecx + 0x68]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x68]
            mov eax, dword ptr [esi + 8]
            mov eax, dword ptr [eax + 8]
            fld dword ptr [eax + 0x6c]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x6c]
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x70]
            fstp st(0)
            jmp L004a8c56
    L004a8c3b:
            mov dword ptr [ecx + 0x68], 0x3f800000
            mov edx, dword ptr [esi + 8]
            fstp st(0)
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x6c], ebp
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x70], ebp
    L004a8c56:
            fld dword ptr [DAT_0058a4ec]
            fcomp dword ptr [esp + 0xa4]
            fnstsw ax
            test ah, 1
            je L004a8c72
            fld dword ptr [DAT_0058a4ec]
            jmp L004a8c79
    L004a8c72:
            fld dword ptr [esp + 0xa4]
    L004a8c79:
            mov eax, dword ptr [esi + 8]
            fld dword ptr [DAT_0058a4ec]
            mov ecx, dword ptr [eax + 8]
            fcomp dword ptr [esp + 0xa4]
            fld dword ptr [ecx + 0x68]
            fmul st(0), st(1)
            fnstsw ax
            fstp dword ptr [ecx + 0x68]
            test ah, 1
            fstp st(0)
            je L004a8ca5
            fld dword ptr [DAT_0058a4ec]
            jmp L004a8cac
    L004a8ca5:
            fld dword ptr [esp + 0xa4]
    L004a8cac:
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [DAT_0058a4ec]
            mov ecx, dword ptr [ecx + 8]
            fcomp dword ptr [esp + 0xa4]
            fld dword ptr [ecx + 0x6c]
            fmul st(0), st(1)
            fnstsw ax
            fstp dword ptr [ecx + 0x6c]
            test ah, 1
            fstp st(0)
            je L004a8cd8
            fld dword ptr [DAT_0058a4ec]
            jmp L004a8cdf
    L004a8cd8:
            fld dword ptr [esp + 0xa4]
    L004a8cdf:
            mov edx, dword ptr [esi + 8]
            push edi
            mov eax, dword ptr [edx + 8]
            fld dword ptr [eax + 0x70]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0x70]
            mov eax, dword ptr [esi + 8]
            fstp st(0)
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x74], ebp
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [eax + 0x78], ebp
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [edx + 0x7c], ebp
            mov eax, dword ptr [esi + 8]
            mov dword ptr [eax + 0x1254], ebp
            mov ecx, dword ptr [esi + 8]
            mov edx, dword ptr [ecx + 8]
            add edx, 0x8c
            push edx
            call BrMatrix34Copy
            mov eax, dword ptr [esi + 8]
            add esp, 8
            add eax, 0x1c
            push edi
            push eax
            call BrMatrix34Copy
            add esp, 8
            mov eax, 0x1264
    L004a8d3e:
            mov ecx, dword ptr [esi + 8]
            add eax, 4
            cmp eax, 0x1274
            mov edx, dword ptr [ecx + 0x1220]
            mov dword ptr [eax + ecx - 4], edx
            jl L004a8d3e
            mov eax, dword ptr [esi + 8]
            push edi
            mov dword ptr [eax + 0x135c], ebp
            mov ecx, dword ptr [esi + 8]
            mov dword ptr [ecx + 0x1340], ebp
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx + 0x12c4], 1
            mov eax, dword ptr [esi + 8]
            lea ecx, [eax + 0x58]
            add eax, 0x4c
            push ecx
            push eax
            call BrMatrix34ApplyP
            mov eax, dword ptr [esi + 8]
            add esp, 0xc
            fld dword ptr [eax + 0x4c]
            fmul dword ptr [DAT_0058a4d8]
            fstp dword ptr [eax + 0x4c]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x50]
            fmul dword ptr [DAT_0058a4d8]
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi + 8]
            fld dword ptr [eax + 0x54]
            fmul dword ptr [DAT_0058a4d8]
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 8]
            fld dword ptr [edx + 0xb0]
            fchs
            fstp dword ptr [eax + 0x70]
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [eax + 8]
            fld dword ptr [ecx + 0xb4]
            fchs
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [eax + 8]
            fld dword ptr [edx + 0xb8]
            fchs
            fstp dword ptr [eax + 0x78]
            mov ecx, dword ptr [esi + 8]
            mov eax, dword ptr [gFace_num__car]
            add eax, -2
            mov edx, dword ptr [ecx + 8]
            mov word ptr [edx + 0x178], ax
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x94]
            mov ecx, dword ptr [eax + 8]
            mov byte ptr [ecx + 0xec], 0
            mov ecx, dword ptr [esi + 8]
            call TestForCarInSensiblePlace
            mov ebx, eax
            cmp ebx, ebp
            jne L004a9019
            lea edx, [esp + 0x64]
            push edx
            push edi
            call BrMatrix34Copy
            add esp, 8
            cmp ebx, ebp
            jne L004a9019
            mov eax, dword ptr [esp + 0x50]
            mov ecx, eax
            inc eax
            mov dword ptr [esp + 0x50], eax
            mov eax, dword ptr [esi + 8]
            cmp ecx, 0x16
            mov ebp, dword ptr [eax + 0x10]
            jle L004a8e56
            xor eax, eax
            jmp L004a900f
    L004a8e56:
            cmp ecx, 0x14
            jle L004a8e73
            add ecx, -0x14
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fadd dword ptr [ebp + 0x54]
            fstp dword ptr [ebp + 0x54]
            jmp L004a900a
    L004a8e73:
            fld dword ptr [ebp + 0x44]
            mov eax, ecx
            cdq
            fchs
            fstp dword ptr [esp + 0x44]
            fld dword ptr [ebp + 0x48]
            xor eax, edx
            sub eax, edx
            and eax, 3
            fchs
            fstp dword ptr [esp + 0x48]
            fld dword ptr [ebp + 0x4c]
            xor eax, edx
            sub eax, edx
            cmp eax, 2
            fchs
            jge L004a8f28
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x44]
            fmul dword ptr [esp + 0x44]
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [DAT_0058a4e8]
            fnstsw ax
            test ah, 0x41
            jne L004a8ef0
            fdivr qword ptr [DAT_0058a4a0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp st(3)
            jmp L004a8f06
    L004a8ef0:
            fstp st(0)
            fstp st(0)
            fld dword ptr [gOppo_pursuit_one]
            fld dword ptr [gOppo_render_zero]
            fld dword ptr [gOppo_render_zero]
    L004a8f06:
            mov eax, ecx
            cdq
            and edx, 3
            add eax, edx
            sar eax, 2
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [gOppo_pursuit_velocity_scale]
            jmp L004a8fbc
    L004a8f28:
            fld dword ptr [gOppo_render_zero]
            fxch st(1)
            fld dword ptr [gOppo_render_zero]
            fld dword ptr [esp + 0x44]
            fxch st(2)
            fsub st(0), st(3)
            fxch st(2)
            fsubr st(0), st(3)
            fxch st(1)
            fstp st(3)
            fld st(2)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [DAT_0058a4e8]
            fnstsw ax
            test ah, 0x41
            jne L004a8f85
            fdivr qword ptr [DAT_0058a4a0]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(2)
            fmulp st(3), st(0)
            fstp st(4)
            fstp st(2)
            jmp L004a8f9f
    L004a8f85:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fld dword ptr [gOppo_pursuit_one]
            fld dword ptr [gOppo_render_zero]
            fld dword ptr [gOppo_render_zero]
    L004a8f9f:
            mov eax, ecx
            cdq
            and edx, 3
            add eax, edx
            sar eax, 2
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [DAT_0058a4f0]
    L004a8fbc:
            fxch st(4)
            fmul st(0), st(4)
            fxch st(3)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(3)
            fstp st(4)
            mov eax, ecx
            cdq
            fxch st(2)
            fstp st(1)
            xor eax, edx
            sub eax, edx
            and eax, 1
            xor eax, edx
            sub eax, edx
            je L004a8fee
            fxch st(2)
            fchs
            fxch st(2)
            fxch st(1)
            fchs
            fxch st(1)
            fchs
    L004a8fee:
            fld dword ptr [ebp + 0x50]
            fadd st(0), st(3)
            fxch st(2)
            fadd dword ptr [ebp + 0x54]
            fxch st(1)
            fadd dword ptr [ebp + 0x58]
            fxch st(2)
            fstp dword ptr [ebp + 0x50]
            fstp dword ptr [ebp + 0x54]
            fstp dword ptr [ebp + 0x58]
            fstp st(0)
    L004a900a:
            mov eax, 1
    L004a900f:
            test eax, eax
            jne L004a887d
            xor ebp, ebp
    L004a9019:
            mov eax, dword ptr [gRematerialisation_extra_attempts]
            dec eax
            mov dword ptr [gRematerialisation_extra_attempts], eax
            mov eax, dword ptr [esp + 0x18]
            dec eax
            cmp ebx, ebp
            mov dword ptr [esp + 0x18], eax
            je L004a9090
            fld dword ptr [edi + 0x2c]
            sub esp, 8
            mov ecx, dword ptr [esi + 8]
            add ecx, 0xec
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 0x28]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [edi + 0x24]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0xa8]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0xac]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esp + 0xb0]
            sub esp, 8
            inc eax
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push eax
            push ecx
            push offset gMatchFloat_0065a55c
            call DoNotDprintf_opponent
            mov eax, dword ptr [esp + 0x54]
            add esp, 0x3c
    L004a9090:
            mov ecx, dword ptr [gRematerialisation_max_extra_attempts]
            cmp eax, ecx
            jle L004a90a2
            mov ecx, eax
            mov dword ptr [gRematerialisation_max_extra_attempts], ecx
    L004a90a2:
            cmp dword ptr [gRematerialisation_extra_attempts], ebp
            je L004a90ca
            fild dword ptr [gRematerialisation_extra_attempts]
            push ecx
            sub esp, 8
            fidiv dword ptr [gRematerialisation_count]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchData_0065a504
            call DoNotDprintf_opponent
            add esp, 0x10
    L004a90ca:
            mov eax, dword ptr [esi + 8]
            cmp ebx, ebp
            jne L004a9164
            mov edx, dword ptr [eax + 8]
            mov dword ptr [eax + 0x12b8], ebp
            mov dword ptr [eax + 0x12c0], ebp
            mov dword ptr [eax + 0x1254], ebp
            mov dword ptr [eax + 0x135c], ebp
            mov dword ptr [eax + 0x1340], ebp
            mov dword ptr [edx + 0x74], ebp
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x78], ebp
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x7c], ebp
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [ecx + 0x68], ebp
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx + 0x6c], ebp
            mov eax, dword ptr [eax + 8]
            mov dword ptr [eax + 0x70], ebp
            mov eax, dword ptr [esi + 0xb0]
            test al, 8
            je L004a913c
            mov ecx, dword ptr [esi + 8]
            and al, 0xf7
            mov dword ptr [esi + 0xb0], eax
            mov edx, dword ptr [ecx + 0x10]
            mov ecx, esi
            mov byte ptr [edx + 0x20], 1
            xor edx, edx
            call PipeSingleOppoRenderage
    L004a913c:
            mov dword ptr [gActive_car_list_rebuild_required], 1
            call RebuildActiveCarList
            mov ecx, esi
            call TeleportOpponentToNearestSafeLocation
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 4
    L004a9164:
            mov ecx, dword ptr [eax + 8]
            call ResetCarSpecialVolume
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x90
            ret 4
            nop
            nop
    }
}
