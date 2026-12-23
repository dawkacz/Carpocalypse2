/* Original assembly of DamageCarInDirection. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0043fb70
void C2_NAKED C2_HOOK_FASTCALL DamageCarInDirection(tCar_spec* pCar, float* pPosition, float* pImpulse, int pCollision_with_car) {
    __asm {
            sub esp, 0x30
            mov eax, dword ptr [esp + 0x34]
            push ebx
            mov ebx, dword ptr [esp + 0x3c]
            push ebp
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x3c]
            fxch st(1)
            fst dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            push esi
            push edi
            mov ebp, ecx
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            je L0043fbc4
            test ebx, ebx
            je L004401e2
    L0043fbc4:
            mov esi, dword ptr [ebp + 8]
            mov ecx, 6
            _emit 0xd9
        _emit 0x02
            add esi, 0x24
            lea edi, [esp + 0x28]
            rep movsd
            fsub dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x34]
            _emit 0xd8
        _emit 0x22
            fld dword ptr [ebp + 0x18d0]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fxch st(1)
            fcomp dword ptr [esp + 0x20]
            fmul qword ptr [gDouble_00589b68]
            fnstsw ax
            test ah, 1
            fstp dword ptr [esp + 0x44]
            fstp st(0)
            je L0043fc1a
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x48], eax
            jmp L0043fc22
    L0043fc1a:
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x48], ecx
    L0043fc22:
            fld dword ptr [edx + 4]
            fsub dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x38]
            fsub dword ptr [edx + 4]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fcomp dword ptr [esp + 0x24]
            fnstsw ax
            test ah, 1
            je L0043fc51
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x18], eax
            jmp L0043fc59
    L0043fc51:
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], ecx
    L0043fc59:
            fld dword ptr [edx + 8]
            fsub dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x3c]
            fsub dword ptr [edx + 8]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fcomp dword ptr [esp + 0x1c]
            fnstsw ax
            test ah, 1
            je L0043fc7e
            fld st(0)
            jmp L0043fc82
    L0043fc7e:
            fld dword ptr [esp + 0x1c]
    L0043fc82:
            fcom dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 0x41
            je L0043fce2
            fcom dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            je L0043fce2
            fstp st(0)
            fcomp dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x48], 4
            fnstsw ax
            test ah, 1
            jne L0043fcb5
            mov dword ptr [esp + 0x48], 5
    L0043fcb5:
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fdivr dword ptr [esp + 0x14]
            fxch st(1)
            fdivr dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x10]
            jmp L0043fd8c
    L0043fce2:
            fld dword ptr [esp + 0x48]
            fcomp dword ptr [esp + 0x18]
            fnstsw ax
            test ah, 0x41
            je L0043fd43
            fld dword ptr [esp + 0x48]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L0043fd45
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x48], 2
            fnstsw ax
            test ah, 1
            jne L0043fd1f
            mov dword ptr [esp + 0x48], 3
    L0043fd1f:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fsub dword ptr [esp + 0x2c]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fdivr dword ptr [esp + 0x10]
            fxch st(1)
            fdivr st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            jmp L0043fd86
    L0043fd43:
            fstp st(0)
    L0043fd45:
            fld dword ptr [esp + 0x10]
            fcomp dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x48], 1
            fnstsw ax
            test ah, 1
            jne L0043fd64
            mov dword ptr [esp + 0x48], 0
    L0043fd64:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x34]
            fsub dword ptr [esp + 0x28]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fdivr dword ptr [esp + 0x14]
            fxch st(1)
            fdivr st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
    L0043fd86:
            fstp dword ptr [esp + 0x14]
            fstp st(0)
    L0043fd8c:
            test ebx, ebx
            je L0043fdc5
            mov eax, dword ptr [ebp + 0x6f4]
            mov edx, dword ptr [esp + 0x48]
            cmp eax, 7
            jne L0043fdc9
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [ebp + 0x13d8], eax
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [ebp + 0x6f4], edx
            mov dword ptr [ebp + 0x13dc], ecx
            mov dword ptr [ebp + 0x13e0], eax
            jmp L0043fdc9
    L0043fdc5:
            mov edx, dword ptr [esp + 0x48]
    L0043fdc9:
            fld dword ptr [esp + 0x44]
            fcomp dword ptr [gFloat_00589b64]
            fnstsw ax
            test ah, 0x40
            jne L004401e4
            mov eax, dword ptr [ebp + 0x1b8]
            test eax, eax
            jne L004401e4
            test ebx, ebx
            jne L0043fe03
            cmp edx, 1
            jne L0043fe03
            fld dword ptr [esp + 0x44]
            fmul dword ptr [gFloat_00589b70]
            fstp dword ptr [esp + 0x44]
    L0043fe03:
            mov ecx, dword ptr [ebp + edx*8 + 0x6f8]
            mov eax, dword ptr [ebp + edx*8 + 0x6fc]
            test ecx, ecx
            mov dword ptr [esp + 0x20], 0
            jle L0043ffca
            add eax, 0x1c
            mov dword ptr [esp + 0x1c], eax
    L0043fe28:
            mov edi, dword ptr [eax]
            xor esi, esi
            test edi, edi
            mov edx, 1
            jle L0043fed7
            lea ecx, [eax - 0x14]
    L0043fe3c:
            test edx, edx
            je L0043ffa3
            mov eax, dword ptr [ecx - 8]
            sub eax, 0
            je L0043fea0
            dec eax
            je L0043fe79
            dec eax
            jne L0043fecb
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x19
            mov eax, dword ptr [ecx - 4]
            test eax, eax
            fnstsw ax
            jne L0043fe6d
            test ah, 1
            je L0043fec7
            mov eax, 1
            jmp L0043fec9
    L0043fe6d:
            test ah, 0x41
            jne L0043fec7
            mov eax, 1
            jmp L0043fec9
    L0043fe79:
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x19
            mov eax, dword ptr [ecx - 4]
            test eax, eax
            fnstsw ax
            jne L0043fe94
            test ah, 1
            je L0043fec7
            mov eax, 1
            jmp L0043fec9
    L0043fe94:
            test ah, 0x41
            jne L0043fec7
            mov eax, 1
            jmp L0043fec9
    L0043fea0:
            fld dword ptr [esp + 0x18]
            _emit 0xd8
        _emit 0x19
            mov eax, dword ptr [ecx - 4]
            test eax, eax
            fnstsw ax
            jne L0043febb
            test ah, 1
            je L0043fec7
            mov eax, 1
            jmp L0043fec9
    L0043febb:
            test ah, 0x41
            jne L0043fec7
            mov eax, 1
            jmp L0043fec9
    L0043fec7:
            xor eax, eax
    L0043fec9:
            and edx, eax
    L0043fecb:
            inc esi
            add ecx, 0xc
            cmp esi, edi
            jl L0043fe3c
    L0043fed7:
            test edx, edx
            je L0043ffa3
            mov eax, dword ptr [esp + 0x1c]
            xor ebx, ebx
            mov ecx, dword ptr [eax - 4]
            lea esi, [eax + 4]
            test ecx, ecx
            jle L0043ffa3
    L0043fef3:
            fld dword ptr [esi + 4]
            mov edi, dword ptr [esi]
            test ebp, ebp
            je L0043ff47
            cmp dword ptr [ebp + 0xc], 7
            jl L0043ff47
            mov eax, dword ptr [gNet_mode]
            fmul dword ptr [esp + 0x44]
            test eax, eax
            je L0043ff1c
            fmul dword ptr [gFloat_00589b74]
            call _ftol
            jmp L0043ff88
    L0043ff1c:
            fst dword ptr [esp + 0x24]
            fmul dword ptr [gFloat_00589b78]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L0043ff92
            fld dword ptr [esp + 0x24]
            fmul dword ptr [gFloat_00589b7c]
            call _ftol
            jmp L0043ff88
    L0043ff47:
            fild dword ptr [gCurrent_race]
            fild dword ptr [gNumber_of_races]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fdivp st(1), st(0)
            fsubr qword ptr [gDouble_00589b80]
            fxch st(1)
            fmul dword ptr [gFloat_00589b98]
            fxch st(1)
            fmul qword ptr [gDouble_00589b88]
            fmul qword ptr [gDouble_00589b90]
            fsubr qword ptr [gDouble_00589b80]
            fxch st(1)
            fmulp st(1), st(0)
            call _ftol
    L0043ff88:
            push eax
            mov edx, edi
            mov ecx, ebp
            call DoDamage
    L0043ff92:
            mov ecx, dword ptr [esp + 0x1c]
            inc ebx
            add esi, 8
            cmp ebx, dword ptr [ecx - 4]
            jl L0043fef3
    L0043ffa3:
            mov edx, dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x1c]
            inc ecx
            mov esi, dword ptr [ebp + edx*8 + 0x6f8]
            add eax, 0x40
            cmp ecx, esi
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x1c], eax
            jl L0043fe28
    L0043ffca:
            test ebp, ebp
            je L004401e4
            cmp dword ptr [ebp + 0xc], 8
            jne L004401e4
            cmp edx, 5
            ja L004401e4
            jmp dword ptr [edx*4 + 0x4401f0]
            fld dword ptr [gFloat_00589b9c]
            fdiv dword ptr [esp + 0x44]
            push ecx
            fld dword ptr [gFloat_00589ba0]
            fdiv dword ptr [esp + 0x48]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589ba4]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589ba8]
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFloat_00589bac]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFloat_00589bb0]
            jmp L004401bb
            fld dword ptr [gFloat_00589b9c]
            fdiv dword ptr [esp + 0x44]
            push ecx
            fld dword ptr [gFloat_00589ba0]
            fdiv dword ptr [esp + 0x48]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589ba4]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589ba8]
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFloat_00589bac]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFloat_00589bb0]
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fchs
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call NewScreenWobble
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
            fld dword ptr [gFloat_00589ba8]
            fdiv dword ptr [esp + 0x44]
            push ecx
            fld dword ptr [gFloat_00589bb4]
            fdiv dword ptr [esp + 0x48]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589bb8]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589b7c]
            jmp L00440192
            fld dword ptr [gFloat_00589bbc]
            fdiv dword ptr [esp + 0x44]
            push ecx
            fld dword ptr [gFloat_00589b9c]
            fdiv dword ptr [esp + 0x48]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589bc0]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589bb0]
            jmp L00440192
            fld dword ptr [gFloat_00589bbc]
            fdiv dword ptr [esp + 0x44]
            push ecx
            fld dword ptr [gFloat_00589b9c]
            fdiv dword ptr [esp + 0x48]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589bc0]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [gFloat_00589bc4]
    L00440192:
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFloat_00589ba4]
            fld dword ptr [esp + 0x54]
            fmul dword ptr [gFloat_00589ba8]
    L004401bb:
            fxch st(2)
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FRandomBetween
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call NewScreenWobble
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
    L004401e2:
            fstp st(0)
    L004401e4:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
            mov edi, edi
            _emit 0xe0
            _emit 0x00
            _emit 0x44
            _emit 0x00
            _emit 0xe0
            _emit 0x00
            _emit 0x44
            _emit 0x00
            _emit 0xec
            _emit 0xff
            _emit 0x43
            _emit 0x00
            _emit 0x54
            _emit 0x00
            _emit 0x44
            _emit 0x00
            _emit 0x1c
            _emit 0x01
            _emit 0x44
            _emit 0x00
            _emit 0x58
            _emit 0x01
            _emit 0x44
            _emit 0x00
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
