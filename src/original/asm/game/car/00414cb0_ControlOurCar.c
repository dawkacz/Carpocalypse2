/* Original assembly of ControlOurCar. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00414cb0
void C2_NAKED C2_HOOK_FASTCALL ControlOurCar(tU32 pTime_difference) {
    __asm {
            mov eax, dword ptr [gProgram_state+0x137c]
            sub esp, 0x30
            test eax, 0x4000000
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            je L00414e5d
            _emit 0xa1
        _emit 0xd8
        _emit 0xf6
        _emit 0x58
        _emit 0x00
            xor ebx, ebx
            cmp eax, ebx
            jne L00414e65
            mov eax, dword ptr [gProgram_state+0x1394]
            _emit 0xc7
        _emit 0x05
        _emit 0xd8
        _emit 0xf6
        _emit 0x58
        _emit 0x00
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
            cmp eax, 2
            jg L00414e65
            mov ecx, dword ptr [gProgram_state+0xb4]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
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
            fcomp qword ptr [gMatchDouble_005895e0]
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L00414e65
            fld dword ptr [gProgram_state+0x1310]
            fcomp dword ptr [gProgram_state+0x12c4]
            fnstsw ax
            test ah, 0x40
            je L00414e65
            fld dword ptr [gProgram_state+0x1314]
            fcomp dword ptr [gProgram_state+0x12c4]
            fnstsw ax
            test ah, 0x40
            je L00414e65
            cmp dword ptr [gProgram_state+0x110], ebx
            jne L00414d7a
            cmp byte ptr [ecx + 0xec], bl
            je L00414e65
    L00414d7a:
            fld dword ptr [ecx + 0xa0]
            fchs
            fst dword ptr [esp + 0x1c]
            mov dword ptr [esp + 0x20], 0
            fld dword ptr [ecx + 0x98]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld st(1)
            fmul st(0), st(2)
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fcom dword ptr [gFloat_005895e8]
            fnstsw ax
            test ah, 0x41
            jne L00414ded
            fdivr qword ptr [gZero]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L00414e09
    L00414ded:
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f800000
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L00414e09:
            add ecx, 0x8c
            lea eax, [esp + 0x1c]
            push ecx
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            call BrMatrix34TApplyV
            mov eax, dword ptr [gProgram_state+0xb4]
            add esp, 0xc
            fld dword ptr [esp + 0x28]
            fadd dword ptr [eax + 0x74]
            fstp dword ptr [eax + 0x74]
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [esp + 0x2c]
            fadd dword ptr [eax + 0x78]
            fstp dword ptr [eax + 0x78]
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [esp + 0x30]
            fadd dword ptr [eax + 0x7c]
            fstp dword ptr [eax + 0x7c]
            mov edx, dword ptr [gProgram_state+0xb4]
            mov byte ptr [edx + 0xec], bl
            jmp L00414e65
    L00414e5d:
            xor ebx, ebx
            _emit 0x89
        _emit 0x1d
        _emit 0xd8
        _emit 0xf6
        _emit 0x58
        _emit 0x00
    L00414e65:
            cmp dword ptr [gNet_mode], ebx
            je L00414eb9
            mov eax, dword ptr [gNumber_of_net_players]
            xor edi, edi
            cmp eax, ebx
            jle L00414eb9
            mov esi, offset gNet_players+0xc8
    L00414e7d:
            cmp edi, dword ptr [gThis_net_player_index]
            je L00414ea9
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            fild qword ptr [esp + 0x10]
            mov eax, dword ptr [gControl__car]
            push ecx
            mov ecx, dword ptr [esi]
            fmul dword ptr [gMatchFloat_005895fc]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call dword ptr [eax*4 + ControlCar]
    L00414ea9:
            mov eax, dword ptr [gNumber_of_net_players]
            inc edi
            add esi, 0xd4
            cmp edi, eax
            jl L00414e7d
    L00414eb9:
            cmp dword ptr [gCar_flying], ebx
            je L00414eea
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            fild qword ptr [esp + 0x10]
            push ecx
            mov ecx, dword ptr [gCar_to_view]
            fmul dword ptr [gMatchFloat_005895fc]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call FlyCar
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret
    L00414eea:
            call GetTotalTime
            mov esi, eax
            mov eax, dword ptr [gProgram_state+0x610]
            cmp eax, 0x28
            jle L00415022
            mov ecx, dword ptr [gProgram_state+0x15f8]
            cmp ecx, ebx
            je L00414f54
            cmp ecx, esi
            ja L00414f1d
            cmp eax, 0x63
            je L00414f1d
            mov dword ptr [gProgram_state+0x15f8], ebx
            jmp L00415022
    L00414f1d:
            mov eax, dword ptr [gProgram_state+0x1600]
            mov ecx, dword ptr [gProgram_state+0x137c]
            mov edx, dword ptr [gProgram_state+0x1604]
            and eax, 1
            shl eax, 0x10
            and ecx, 0xfffeffff
            and edx, 1
            or eax, ecx
            shl edx, 0x11
            and eax, 0xfffdffff
            or edx, eax
            mov dword ptr [gProgram_state+0x137c], edx
            jmp L00415022
    L00414f54:
            add eax, -0x28
            mov dword ptr [esp + 0x14], ebx
            imul eax, ebp
            mov dword ptr [esp + 0x10], eax
            fild qword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589600]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L00415022
            mov eax, dword ptr [gProgram_state+0xb4]
            fld dword ptr [eax + 0x1b0]
            fabs
            fcomp qword ptr [gMatchDouble_00589608]
            fnstsw ax
            test ah, 0x41
            jne L00415022
            mov eax, dword ptr [gProgram_state+0x137c]
            test eax, 0x30000
            jne L00414fd0
            mov ecx, 0x32
            call PercentageChance
            test eax, eax
            je L00414fc4
            mov dword ptr [gProgram_state+0x1600], 1
            jmp L00414feb
    L00414fc4:
            mov dword ptr [gProgram_state+0x1604], 1
            jmp L00414feb
    L00414fd0:
            not eax
            mov ecx, eax
            shr ecx, 0x10
            shr eax, 0x11
            and ecx, 1
            and eax, 1
            mov dword ptr [gProgram_state+0x1600], ecx
            mov dword ptr [gProgram_state+0x1604], eax
    L00414feb:
            mov edx, dword ptr [gProgram_state+0x610]
            push ecx
            lea eax, [edx - 0x28]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x14], eax
            fild dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ebx
            call FRandomBetween
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], ebx
            fiadd dword ptr [esp + 0x10]
            call _ftol
            mov dword ptr [gProgram_state+0x15f8], eax
    L00415022:
            mov eax, dword ptr [gProgram_state+0x5b8]
            cmp eax, 0x28
            jle L004150be
            mov ecx, dword ptr [gProgram_state+0x15fc]
            cmp ecx, ebx
            je L0041505d
            cmp ecx, esi
            ja L0041504b
            cmp eax, 0x63
            je L0041504b
            mov dword ptr [gProgram_state+0x15fc], ebx
            jmp L004150be
    L0041504b:
            mov dword ptr [gProgram_state+0x1408], ebx
            mov dword ptr [gProgram_state+0x140c], 1
            jmp L004150be
    L0041505d:
            add eax, -0x28
            mov dword ptr [esp + 0x14], ebx
            imul eax, ebp
            mov dword ptr [esp + 0x10], eax
            fild qword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589610]
            call _ftol
            mov ecx, eax
            call PercentageChance
            test eax, eax
            je L004150be
            mov ecx, dword ptr [gProgram_state+0x5b8]
            push ecx
            lea eax, [ecx - 0x28]
            lea eax, [eax + eax*4]
            lea edx, [eax + eax*4]
            shl edx, 1
            mov dword ptr [esp + 0x14], edx
            fild dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ebx
            call FRandomBetween
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x14], ebx
            fiadd dword ptr [esp + 0x10]
            call _ftol
            mov dword ptr [gProgram_state+0x15fc], eax
    L004150be:
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], ebx
            fild qword ptr [esp + 0x10]
            mov eax, dword ptr [gControl__car]
            push ecx
            mov ecx, offset gProgram_state+0xac
            fmul dword ptr [gMatchFloat_005895fc]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call dword ptr [eax*4 + ControlCar]
            _emit 0xa1
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
            add eax, ebp
            cmp eax, 0x1388
            _emit 0xa3
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
            jb L004152ae
            mov eax, dword ptr [gProgram_state+0xb0]
            _emit 0xc7
        _emit 0x05
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
        _emit 0xa0
        _emit 0x0f
        _emit 0x00
        _emit 0x00
            cmp eax, ebx
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x1980]
            cmp eax, ebx
            je L00415128
            cmp byte ptr [eax + 0x4b8], bl
            jne L004152ae
    L00415128:
            xor edx, edx
            mov ecx, offset gProgram_state+0x1310
    L0041512f:
            _emit 0xd9
        _emit 0x01
            mov eax, edx
            sar eax, 1
            fcomp dword ptr [eax*4 + gProgram_state+0x12c4]
            fnstsw ax
            test ah, 1
            je L004152ae
            add ecx, 4
            inc edx
            cmp ecx, offset gProgram_state+0x1320
            jl L0041512f
            mov ecx, dword ptr [gProgram_state+0xb4]
            mov eax, dword ptr [ecx + 0x258]
            cmp eax, ebx
            je L0041517a
            fld dword ptr [eax + 0x88]
            fcomp qword ptr [gZero]
            fnstsw ax
            test ah, 0x40
            je L004152ae
    L0041517a:
            mov eax, dword ptr [gProgram_state+0x1320]
            lea edx, [eax + eax*4]
            fld dword ptr [edx*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x1324]
            lea eax, [eax + eax*4]
            fld dword ptr [eax*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x1328]
            lea ecx, [eax + eax*4]
            fld dword ptr [ecx*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov eax, dword ptr [gProgram_state+0x132c]
            lea edx, [eax + eax*4]
            fld dword ptr [edx*8 + gCurrent_race+0xf0c]
            fcomp qword ptr [gDouble_00589618]
            fnstsw ax
            test ah, 1
            jne L004152ae
            cmp dword ptr [gProgram_state+0x1a08], ebx
            jne L004152ae
            mov edx, dword ptr [gProgram_state+0xbc]
            fld dword ptr [edx + 0x3c]
            fcomp dword ptr [gMatchFloat_00589620]
            fnstsw ax
            test ah, 1
            jne L004152ae
            mov ecx, offset gProgram_state+0xf0c
    L00415225:
            fld dword ptr [edx + 0x54]
            fld dword ptr [edx + 0x50]
            fsub dword ptr [ecx - 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x21
            fld dword ptr [edx + 0x58]
            fsub dword ptr [ecx + 4]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr [gMatchFloat_00589624]
            fnstsw ax
            test ah, 1
            fstp st(0)
            jne L004152ae
            add ecx, 0x30
            cmp ecx, offset gProgram_state+0xfcc
            jl L00415225
            mov esi, offset gProgram_state+0x1244
    L00415279:
            lea eax, [esi - 0x30]
            push eax
            push esi
            call BrMatrix34Copy
            sub esi, 0x30
            add esp, 8
            cmp esi, offset gProgram_state+0xee4
            jg L00415279
            mov ecx, dword ptr [gProgram_state+0xbc]
            add ecx, 0x2c
            push ecx
            push offset gProgram_state+0xee4
            call BrMatrix34Copy
            add esp, 8
            _emit 0x89
        _emit 0x1d
        _emit 0xec
        _emit 0x93
        _emit 0x67
        _emit 0x00
    L004152ae:
            cmp dword ptr [gCamera_reset], ebx
            je L004152eb
            push 0xbf800000
            push ebx
            lea edx, [esp + 0x3c]
            push ebx
            push edx
            call BrVector3SetFloat
            mov eax, dword ptr [gProgram_state+0xbc]
            add esp, 0x10
            add eax, 0x2c
            lea ecx, [esp + 0x34]
            push eax
            push ecx
            push offset gProgram_state+0x11c
            mov dword ptr [gCamera_sign], ebx
            call BrMatrix34ApplyV
            add esp, 0xc
    L004152eb:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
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
