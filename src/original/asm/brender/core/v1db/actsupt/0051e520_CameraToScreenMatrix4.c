/* Original assembly of CameraToScreenMatrix4. actsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051e520
br_token C2_NAKED C2_HOOK_STDCALL CameraToScreenMatrix4(br_matrix4* mat, br_actor* camera) {
    __asm {
            mov eax, dword ptr [esp + 8]
            sub esp, 0x30
            push esi
            mov esi, dword ptr [eax + 0x5c]
            xor eax, eax
            mov al, byte ptr [esi + 4]
            cmp eax, 4
            ja L0051e7a6
            jmp dword ptr [eax*4 + 0x51e7b0]
            mov ecx, dword ptr [v1db+0x4e8]
            mov edx, dword ptr [v1db+0x4e4]
            fld dword ptr [esi + 0xc]
            push ecx
            push edx
            push ecx
            mov eax, dword ptr [esi + 0x10]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 8]
            mov edx, dword ptr [esp + 0x44]
            push ecx
            mov cx, word ptr [esi + 6]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            push ecx
            push edx
            call Matrix4PerspectiveNew
            mov eax, 0xf1
            pop esi
            add esp, 0x30
            ret 8
            fld dword ptr [esi + 0xc]
            push ecx
            mov eax, dword ptr [esi + 0x10]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fld dword ptr [esi + 8]
            mov edx, dword ptr [esp + 0x3c]
            push ecx
            mov cx, word ptr [esi + 6]
            fchs
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            push ecx
            push edx
            call BrMatrix4Perspective
            add esp, 0x14
            mov eax, 0xf1
            pop esi
            add esp, 0x30
            ret 8
            mov eax, 0xf1
            pop esi
            add esp, 0x30
            ret 8
            fld dword ptr [esi + 0x14]
            fcomp dword ptr [gMatchData_0058b764]
            fnstsw ax
            test ah, 0x40
            je L0051e5dc
            push offset gMatchFloat_00663204
            call BrFailure
            add esp, 4
    L0051e5dc:
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gMatchData_0058b764]
            fnstsw ax
            test ah, 0x40
            je L0051e5f9
            push offset gMatchFloat_00663224
            call BrFailure
            add esp, 4
    L0051e5f9:
            fld dword ptr [esi + 0xc]
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x41
            je L0051e613
            push offset gMatchFloat_00663244
            call BrFailure
            add esp, 4
    L0051e613:
            fld dword ptr [esi + 0xc]
            fsub dword ptr [esi + 8]
            fld dword ptr [esi + 0x10]
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(3)
            fdivr qword ptr [gMatchDouble_0058b768]
            fxch st(3)
            push ecx
            lea eax, [esp + 8]
            fdivr qword ptr [gMatchDouble_0058b768]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fdivr qword ptr [gMatchDouble_0058b768]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x40]
            fxch st(2)
            fst dword ptr [esp + 0x40]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fxch st(1)
            push ecx
            fadd st(0), st(0)
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push eax
            call BrMatrix34Scale
            fld dword ptr [esi + 8]
            fadd dword ptr [esi + 0xc]
            add esp, 0x10
            lea ecx, [esp + 4]
            fmul dword ptr [gMatchFloat_0058b774]
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push 0
            push 0
            push ecx
            call BrMatrix34PreTranslate
            mov edx, dword ptr [v1db+0x4e8]
            mov eax, dword ptr [v1db+0x4e4]
            add esp, 0x10
            lea ecx, [esp + 4]
            push 0
            push edx
            push eax
            push ecx
            call BrMatrix34PostTranslate
            add esp, 0x10
            mov eax, dword ptr [esp + 0x38]
            lea edx, [esp + 4]
            push edx
            push eax
            call BrMatrix4Copy34
            add esp, 8
            mov eax, 0xf2
            pop esi
            add esp, 0x30
            ret 8
            fld dword ptr [esi + 0x14]
            fcomp dword ptr [gMatchData_0058b764]
            fnstsw ax
            test ah, 0x40
            je L0051e6eb
            push offset gMatchFloat_00663270
            call BrFailure
            add esp, 4
    L0051e6eb:
            fld dword ptr [esi + 0x18]
            fcomp dword ptr [gMatchData_0058b764]
            fnstsw ax
            test ah, 0x40
            je L0051e708
            push offset gMatchFloat_00663290
            call BrFailure
            add esp, 4
    L0051e708:
            fld dword ptr [esi + 0xc]
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x41
            je L0051e722
            push offset gMatchFloat_006632b0
            call BrFailure
            add esp, 4
    L0051e722:
            fld dword ptr [esi + 0xc]
            fsub dword ptr [esi + 8]
            fld dword ptr [esi + 0x18]
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fdivr qword ptr [gMatchDouble_0058b768]
            fxch st(1)
            push ecx
            lea ecx, [esp + 8]
            fdivr qword ptr [gMatchDouble_0058b768]
            fxch st(2)
            fdivr qword ptr [gMatchDouble_0058b768]
            fld st(1)
            fxch st(3)
            fst dword ptr [esp + 0x40]
            fxch st(3)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            fst dword ptr [esp + 0x44]
            fxch st(2)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            fxch st(1)
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            fstp st(0)
            call BrMatrix34Scale
            mov edx, dword ptr [esi + 8]
            add esp, 0x10
            lea eax, [esp + 4]
            push edx
            push 0
            push 0
            push eax
            call BrMatrix34PreTranslate
            mov edx, dword ptr [esp + 0x48]
            add esp, 0x10
            lea ecx, [esp + 4]
            push ecx
            push edx
            call BrMatrix4Copy34
            add esp, 8
            mov eax, 0xf2
            pop esi
            add esp, 0x30
            ret 8
    L0051e7a6:
            xor eax, eax
            pop esi
            add esp, 0x30
            ret 8
            nop
            _emit 0xbf
            _emit 0xe5
            _emit 0x51
            _emit 0x00
            _emit 0x40
            _emit 0xe5
            _emit 0x51
            _emit 0x00
            _emit 0xb3
            _emit 0xe5
            _emit 0x51
            _emit 0x00
            _emit 0xce
            _emit 0xe6
            _emit 0x51
            _emit 0x00
            _emit 0x7f
            _emit 0xe5
            _emit 0x51
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
