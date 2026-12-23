/* Original assembly of MoveThisDronePlane. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044d2a0
void C2_NAKED C2_HOOK_FASTCALL MoveThisDronePlane(tDrone_spec* pDrone) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            sub esp, 0x48
            push ebx
            push ebp
            push esi
            push edi
            mov esi, ecx
            push offset gMatchFloat_00594c40
            call DoNotDprintf
            mov eax, dword ptr [gDrone_delta_time]
            add esp, 4
            mov dword ptr [esp + 0x14], eax
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            jne L0044dab3
            xor ebx, ebx
    L0044d2dc:
            mov eax, dword ptr [esi + 0xdc]
            sub eax, ebx
            je L0044da00
            dec eax
            je L0044d532
            dec eax
            jne L0044da3a
            fld dword ptr [esi + 0x68]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            jne L0044d51b
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esi + 0x48]
            mov al, byte ptr [esi + 0xd8]
            mov edi, ebx
            cmp al, bl
            fdiv dword ptr [esi + 0x68]
            je L0044d35a
            fadd dword ptr [esi + 0x60]
            fcom dword ptr [esi + 0x64]
            fnstsw ax
            test ah, 1
            jne L0044d34e
            fstp st(0)
            fld dword ptr [esi + 0x64]
            fsub dword ptr [esi + 0x60]
            fmul dword ptr [esi + 0x68]
            mov ecx, dword ptr [esi + 0x64]
            mov edi, 1
            fdiv dword ptr [esi + 0x48]
            mov dword ptr [esi + 0x60], ecx
            fstp dword ptr [esp + 0x1c]
            jmp L0044d393
    L0044d34e:
            mov edx, dword ptr [gDrone_delta_time]
            mov dword ptr [esp + 0x1c], edx
            jmp L0044d390
    L0044d35a:
            fsubr dword ptr [esi + 0x60]
            fcom dword ptr [esi + 0x64]
            fnstsw ax
            test ah, 0x41
            je L0044d386
            fstp st(0)
            fld dword ptr [esi + 0x60]
            fsub dword ptr [esi + 0x64]
            fmul dword ptr [esi + 0x68]
            mov eax, dword ptr [esi + 0x64]
            mov edi, 1
            fdiv dword ptr [esi + 0x48]
            mov dword ptr [esi + 0x60], eax
            fstp dword ptr [esp + 0x1c]
            jmp L0044d393
    L0044d386:
            mov ecx, dword ptr [gDrone_delta_time]
            mov dword ptr [esp + 0x1c], ecx
    L0044d390:
            fstp dword ptr [esi + 0x60]
    L0044d393:
            fld dword ptr [esi + 0x60]
            fcos
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [esi + 0xa8]
            lea eax, [esp + 0x4c]
            push edx
            add ecx, 0x50
            push eax
            push ecx
            mov dword ptr [esp + 0x5c], 0
            fmul dword ptr [esi + 0x68]
            fadd dword ptr [esi + 0x54]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [esi + 0x60]
            fsin
            fmul dword ptr [esi + 0x68]
            fadd dword ptr [esi + 0x58]
            fstp dword ptr [esp + 0x60]
            call BrMatrix34ApplyV
            movsx eax, word ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0xec]
            add esp, 0xc
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4]
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            movsx eax, word ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 4]
            fadd dword ptr [ecx + 0x54]
            fstp dword ptr [ecx + 0x54]
            movsx eax, word ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 8]
            fadd dword ptr [ecx + 0x58]
            fstp dword ptr [ecx + 0x58]
            fld dword ptr [esi + 0x60]
            fsub dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x64]
            fsub dword ptr [esi + 0x5c]
            mov eax, dword ptr [esi + 0x14]
            mov ecx, dword ptr [esi + 0x10]
            fdivp st(1), st(0)
            fst dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esi + 0xe0]
            fstp dword ptr [esi + 0x74]
            fld dword ptr [eax + 0x10]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [ecx + 0x14]
            fld dword ptr [ecx + 0x18]
            fld dword ptr [gMatchFloat_00589dc8]
            fsub dword ptr [esp + 0x18]
            fxch st(4)
            fstp dword ptr [esp + 0x34]
            fld dword ptr [eax + 0x14]
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(3)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [eax + 0x18]
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fst dword ptr [esp + 0x40]
            fxch st(1)
            fst dword ptr [esp + 0x44]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fxch st(1)
            fadd dword ptr [esp + 0x34]
            fxch st(2)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            fstp dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [esp + 0x34]
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x3c]
            fstp st(0)
            call PointActorAlongThisBloodyVector
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x1c]
            cmp edi, ebx
            fstp dword ptr [esp + 0x14]
            je L0044d524
            mov eax, dword ptr [esi + 0x6c]
            mov ecx, dword ptr [esi + 0x48]
            mov dword ptr [esi + 0x4c], eax
            mov dword ptr [esi + 0xdc], ebx
            mov dword ptr [esi + 0xe4], ecx
            jmp L0044da3a
    L0044d51b:
            mov dword ptr [esi + 0x4c], ebx
            mov dword ptr [esi + 0xdc], ebx
    L0044d524:
            mov ecx, dword ptr [esi + 0x48]
            mov dword ptr [esi + 0xe4], ecx
            jmp L0044da3a
    L0044d532:
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esi + 0x48]
            mov edx, dword ptr [esi + 0x10]
            fadd dword ptr [esi + 0x4c]
            mov al, byte ptr [edx + 0x20]
            cmp al, 4
            fstp dword ptr [esp + 0x30]
            jb L0044d5a8
            cmp al, 5
            jbe L0044d57a
            cmp al, 6
            jne L0044d5a8
            mov eax, dword ptr [esi + 4]
            sub esp, 8
            fld dword ptr [eax + 0x1c]
            fst dword ptr [esp + 0x20]
            fstp qword ptr [esp + 0x30]
            fld dword ptr [esi + 0x48]
            mov edi, dword ptr [esp + 0x34]
            mov ebp, dword ptr [esp + 0x30]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594c14
            jmp L0044d5ce
    L0044d57a:
            mov ecx, dword ptr [esi + 4]
            sub esp, 8
            fld dword ptr [ecx + 0x20]
            fmul dword ptr [gMatchFloat_00589dcc]
            fst dword ptr [esp + 0x20]
            fstp qword ptr [esp + 0x30]
            fld dword ptr [esi + 0x48]
            mov edi, dword ptr [esp + 0x34]
            mov ebp, dword ptr [esp + 0x30]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594bec
            jmp L0044d5ce
    L0044d5a8:
            mov edx, dword ptr [esi + 4]
            sub esp, 8
            fld dword ptr [edx + 0x20]
            fst dword ptr [esp + 0x20]
            fstp qword ptr [esp + 0x30]
            fld dword ptr [esi + 0x48]
            mov edi, dword ptr [esp + 0x34]
            mov ebp, dword ptr [esp + 0x30]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594bbc
    L0044d5ce:
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x10]
            add esp, 0x14
            fld dword ptr [esi + 0x4c]
            fld dword ptr [eax + 0x1c]
            fsub dword ptr [esi + 0x6c]
            fstp dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            jne L0044d606
            fld dword ptr [gDrone_render_zero]
            mov dword ptr [esi + 0xdc], 2
            jmp L0044d8f4
    L0044d606:
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [esp + 0x20]
            fld dword ptr [esi + 0x48]
            fnstsw ax
            test ah, 0x41
            jne L0044d672
            fcomp dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x48]
            fnstsw ax
            test ah, 0x41
            jne L0044d654
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594b94
            call DoNotDprintf
            fld dword ptr [esi + 0x48]
            mov ecx, dword ptr [esi + 4]
            add esp, 0x14
            fsub dword ptr [esp + 0x18]
            fdiv dword ptr [ecx + 0x24]
            fld dword ptr [esp + 0x18]
            fstp dword ptr [esi + 0x48]
            jmp L0044d8f4
    L0044d654:
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594b6c
            call DoNotDprintf
            fld dword ptr [esp + 0x28]
            add esp, 0x14
            jmp L0044d8f4
    L0044d672:
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld st(1)
            fmulp st(2), st(0)
            sub esp, 8
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x48]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fmul dword ptr [gMatchFloat_00589dd0]
            fxch st(1)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            fsubr dword ptr [esp + 0x30]
            sub esp, 8
            fst dword ptr [esp + 0x3c]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_00594b3c
            call DoNotDprintf
            mov edx, dword ptr [esi + 0x10]
            add esp, 0x1c
            mov cl, byte ptr [edx + 0x20]
            cmp cl, 2
            je L0044d890
            cmp cl, 3
            je L0044d7dd
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L0044d7dd
            fld dword ptr [esi + 0x4c]
            fcomp dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 1
            jne L0044d7dd
            fld dword ptr [esi + 0x48]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594b14
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x10]
            add esp, 0x14
            fld dword ptr [esi + 0x48]
            fld dword ptr [eax + 0x1c]
            fsub dword ptr [esi + 0x6c]
            fld st(1)
            fxch st(1)
            fsub dword ptr [esi + 0x4c]
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [esi + 0x48]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fdivp st(1), st(0)
            sub esp, 8
            fchs
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fchs
            fdivp st(1), st(0)
            fld dword ptr [esi + 0x48]
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            fstp dword ptr [esp + 0x30]
            sub esp, 8
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fxch st(1)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push offset gMatchFloat_00594ad0
            call DoNotDprintf
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x48]
            add esp, 0x24
            fnstsw ax
            test ah, 0x41
            je L0044d7af
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594aa8
            call DoNotDprintf
            mov ecx, dword ptr [esp + 0x2c]
            add esp, 0x14
            fld dword ptr [esp + 0x20]
            mov dword ptr [esi + 0x48], ecx
            jmp L0044d8f4
    L0044d7af:
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594a80
            call DoNotDprintf
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x28]
            fxch st(1)
            fadd dword ptr [esi + 0x48]
            add esp, 0x14
            fstp dword ptr [esi + 0x48]
            jmp L0044d8f4
    L0044d7dd:
            cmp cl, 2
            je L0044d890
            cmp cl, 3
            je L0044d829
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L0044d829
            fld dword ptr [esp + 0x30]
            fcomp dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 0x41
            jne L0044d829
            fld dword ptr [esi + 0x48]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594a58
            call DoNotDprintf
            fld dword ptr [esp + 0x28]
            add esp, 0x14
            jmp L0044d8f4
    L0044d829:
            cmp cl, 2
            je L0044d890
            cmp cl, 3
            je L0044d890
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            jne L0044d890
            fld dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 4]
            fld dword ptr [esi + 0x48]
            fld dword ptr [edx + 0x24]
            fmulp st(2), st(0)
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589dd0]
            fxch st(1)
            faddp st(1), st(0)
            fadd dword ptr [esi + 0x4c]
            fcomp dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 0x41
            jne L0044d890
            fld dword ptr [esi + 0x48]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594a30
            call DoNotDprintf
            fld dword ptr [esp + 0x28]
            add esp, 0x14
            jmp L0044d8f4
    L0044d890:
            fld dword ptr [esi + 0x48]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push edi
            push ebp
            push offset gMatchFloat_00594a08
            call DoNotDprintf
            fld dword ptr [esi + 0x48]
            fcomp dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esi + 4]
            add esp, 0x14
            fld dword ptr [ecx + 0x24]
            fmul dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            jne L0044d8d8
            fsubr dword ptr [esi + 0x48]
            fst dword ptr [esi + 0x48]
            fcomp dword ptr [ecx + 0x1c]
            fnstsw ax
            test ah, 1
            je L0044d8ee
            mov eax, dword ptr [ecx + 0x1c]
            mov dword ptr [esi + 0x48], eax
            jmp L0044d8ee
    L0044d8d8:
            fadd dword ptr [esi + 0x48]
            fst dword ptr [esi + 0x48]
            fcomp dword ptr [ecx + 0x20]
            fnstsw ax
            test ah, 0x41
            jne L0044d8ee
            mov ecx, dword ptr [ecx + 0x20]
            mov dword ptr [esi + 0x48], ecx
    L0044d8ee:
            fld dword ptr [gDrone_delta_time]
    L0044d8f4:
            cmp dword ptr [esi + 0xdc], 2
            jne L0044d93f
            mov eax, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 0xec]
            fld dword ptr [eax + 0x1c]
            fsub dword ptr [esi + 0x6c]
            fst dword ptr [esi + 0x4c]
            fld dword ptr [eax + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [edx + 0x50]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 0xec]
            fstp st(0)
            fld dword ptr [eax + 0x14]
            fmul dword ptr [esi + 0x4c]
            fstp dword ptr [ecx + 0x54]
            mov edx, dword ptr [esi + 0x10]
            mov eax, dword ptr [esi + 0xec]
            fld dword ptr [edx + 0x18]
            fmul dword ptr [esi + 0x4c]
            fstp dword ptr [eax + 0x58]
            jmp L0044d981
    L0044d93f:
            fld st(0)
            fmul dword ptr [esi + 0x48]
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 0xec]
            fadd dword ptr [esi + 0x4c]
            fst dword ptr [esi + 0x4c]
            fld dword ptr [eax + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x50]
            mov edx, dword ptr [esi + 0x10]
            mov eax, dword ptr [esi + 0xec]
            fstp st(0)
            fld dword ptr [edx + 0x14]
            fmul dword ptr [esi + 0x4c]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [esi + 0x10]
            mov edx, dword ptr [esi + 0xec]
            fld dword ptr [ecx + 0x18]
            fmul dword ptr [esi + 0x4c]
            fstp dword ptr [edx + 0x58]
    L0044d981:
            movsx eax, word ptr [esi + 0xa]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4]
            fadd dword ptr [ecx + 0x50]
            fstp dword ptr [ecx + 0x50]
            movsx eax, word ptr [esi + 0xa]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 4]
            fadd dword ptr [ecx + 0x54]
            fstp dword ptr [ecx + 0x54]
            movsx eax, word ptr [esi + 0xa]
            mov ecx, dword ptr [esi + 0xec]
            lea edx, [eax + eax*8]
            lea edx, [eax + edx*2]
            lea eax, [eax + edx*4]
            mov edx, dword ptr [gDrone_path_nodes]
            fld dword ptr [edx + eax*4 + 8]
            fadd dword ptr [ecx + 0x58]
            fstp dword ptr [ecx + 0x58]
            fld dword ptr [esp + 0x14]
            mov eax, dword ptr [esi + 0x48]
            fsub st(0), st(1)
            mov dword ptr [esi + 0xe4], eax
            fstp dword ptr [esp + 0x14]
            fstp st(0)
            jmp L0044da3a
    L0044da00:
            push offset gMatchFloat_005949f4
            call DoNotDprintf
            add esp, 4
            mov ecx, esi
            call AdvanceDroneSection
            test eax, eax
            je L0044da57
            mov ecx, esi
            call CalculateDrivingInfo
            mov edx, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 0xec]
            add edx, 4
            call PointActorAlongThisBloodyVector
            mov dword ptr [esi + 0xdc], 1
    L0044da3a:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gDrone_render_zero]
            fnstsw ax
            test ah, 0x41
            je L0044d2dc
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
    L0044da57:
            mov ecx, dword ptr [esi + 0x38]
            mov edx, dword ptr [esi]
            push 4
            push ecx
            push edx
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, 4
            je L0044dab3
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            cmp eax, ebx
            je L0044da89
            mov edx, 4
            mov ecx, esi
            call eax
    L0044da89:
            mov eax, dword ptr [gTime_stamp_for_this_munging]
            mov ecx, dword ptr [esi + 0x3c]
            mov edx, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], eax
            mov dword ptr [esi + 0x40], ecx
            mov dword ptr [esi + 0x3c], edx
            mov dword ptr [esi + 0x38], 4
            mov eax, dword ptr [gDrone_state_functions+0x10]
            cmp eax, ebx
            je L0044dab3
            xor edx, edx
            mov ecx, esi
            call eax
    L0044dab3:
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
