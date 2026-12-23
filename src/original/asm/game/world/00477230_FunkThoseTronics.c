/* Original assembly of FunkThoseTronics. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00477230
void C2_NAKED C2_HOOK_FASTCALL FunkThoseTronics(void) {
    __asm {
            push ebp
            mov ebp, esp
            and esp, 0xfffffff8
            mov eax, dword ptr ds:[gFunkotronics_array]
            sub esp, 0x50
            push ebx
            push ebp
            push esi
            push edi
            xor edi, edi
            cmp eax, edi
            je L00478bc5
            call DontLetFlicFuckWithPalettes
            call GetTotalTime
            mov esi, dword ptr ds:[gFunkotronics_array]
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x24], eax
            fild qword ptr [esp + 0x30]
            mov eax, dword ptr ds:[gFunkotronics_array_size]
            mov dword ptr [esp + 0x2c], edi
            cmp eax, edi
            fstp dword ptr [esp + 0x14]
            jle L00478bc0
    L00477281:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr ds:[gLap]
            mov edx, dword ptr ds:[gTotal_laps]
            cmp eax, 0xfffffc19
            je L00478ba3
            mov eax, dword ptr [esi + 4]
            test eax, eax
            jne L00478ba3
            mov eax, dword ptr [esi + 0xc]
            cmp eax, 1
            jne L004773d1
            mov edi, dword ptr [esi + 0x154]
            test edi, edi
            je L004773d1
            mov ebp, dword ptr [esi + 0x150]
            xor ebx, ebx
            test ebp, ebp
            jle L004773c7
            add edi, 0x28
    L004772d2:
            test ebx, ebx
            jl L004773eb
            xor edx, edx
            lea ecx, [edi - 0x20]
    L004772df:
            _emit 0xd9
        _emit 0x01
            mov eax, dword ptr ds:[gOur_pos]
            fld dword ptr [ecx - 4]
            fsub dword ptr [eax + 4]
            fxch st(1)
            fsub dword ptr [eax + 8]
            fld dword ptr [ecx - 8]
            _emit 0xd8
        _emit 0x20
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
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr ds:[gSight_distance_squared]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004773a7
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx - 8]
            fsub dword ptr ds:[0x74d484]
            fxch st(1)
            fsub dword ptr ds:[0x74d48c]
            fld dword ptr [ecx - 4]
            fld dword ptr [edi + 4]
            fld dword ptr [edi - 4]
            fxch st(2)
            fsub dword ptr ds:[0x74d488]
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fmul st(0), st(4)
            fxch st(3)
            fmul st(0), st(5)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 1
            je L004773a1
            fxch st(2)
            fmul dword ptr ds:[0x74d478]
            fxch st(2)
            fmul dword ptr ds:[0x74d47c]
            fxch st(1)
            fmul dword ptr ds:[0x74d480]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 1
            jne L004773b6
            jmp L004773a7
    L004773a1:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L004773a7:
            inc edx
            add ecx, 0xc
            cmp edx, 3
            jl L004772df
            jmp L004773bb
    L004773b6:
            mov ebx, 0xfffffc19
    L004773bb:
            inc ebx
            add edi, 0x34
            cmp ebx, ebp
            jl L004772d2
    L004773c7:
            test ebx, ebx
            jge L00478ba3
            jmp L004773eb
    L004773d1:
            cmp eax, 2
            jne L004773de
            cmp ecx, edx
            jl L00478ba3
    L004773de:
            cmp eax, 3
            jne L004773eb
            cmp ecx, edx
            jge L00478ba3
    L004773eb:
            mov ebx, dword ptr [esi + 8]
            mov eax, dword ptr ds:[gPed_676914]
            xor ebp, ebp
            mov dword ptr [esp + 0x1c], ebx
            cmp eax, ebp
            lea edi, [ebx + 0x24]
            je L0047741a
            call ARReplayIsReallyPaused
            test eax, eax
            je L0047741a
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 3
            je L0047741a
            cmp eax, 4
            jne L004781cb
    L0047741a:
            mov eax, dword ptr [esi + 0x10]
            cmp eax, 4
            ja L004781b5
            jmp dword ptr [eax*4 + 0x478bd0]
            push edi
            call BrMatrix23Identity
            fld dword ptr [edi + 0x10]
            fsub dword ptr ds:[0x58a13c]
            add esp, 4
            fstp dword ptr [edi + 0x10]
            fld dword ptr [edi + 0x14]
            fsub dword ptr ds:[0x58a13c]
            fstp dword ptr [edi + 0x14]
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x41
            jne L00477474
            fld dword ptr [esi + 0x18]
            fld qword ptr ds:[0x58a120]
            _emit 0xe8
        _emit 0x5e
        _emit 0xf7
        _emit 0x0f
        _emit 0x00
            fsubr qword ptr ds:[0x58a120]
            jmp L00477484
    L00477474:
            fld dword ptr [esi + 0x18]
            fchs
            fld qword ptr ds:[0x58a120]
            _emit 0xe8
        _emit 0x46
        _emit 0xf7
        _emit 0x0f
        _emit 0x00
    L00477484:
            mov eax, dword ptr [esi + 0x14]
            fstp dword ptr [esp + 0x18]
            cmp eax, 5
            jne L004774c1
            fld dword ptr [esp + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477616
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            _emit 0xe8
        _emit 0x18
        _emit 0xf7
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esp + 0x18]
            fmul qword ptr ds:[0x58a160]
            jmp L0047761c
    L004774c1:
            cmp eax, 3
            jne L004774d5
            fld dword ptr [esp + 0x18]
            fmul qword ptr ds:[0x58a160]
            jmp L0047761c
    L004774d5:
            cmp eax, 4
            jne L004774e3
            fld dword ptr [esp + 0x18]
            jmp L0047761c
    L004774e3:
            cmp eax, ebp
            jne L00477542
            fld dword ptr [esp + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477616
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            _emit 0xe8
        _emit 0xc1
        _emit 0xf6
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esp + 0x18]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477531
            fsub dword ptr ds:[0x58a150]
            fmul qword ptr ds:[0x58a160]
            jmp L0047761c
    L00477531:
            fsubr dword ptr ds:[0x58a174]
            fmul qword ptr ds:[0x58a160]
            jmp L0047761c
    L00477542:
            cmp eax, 2
            jne L00477579
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            _emit 0xe8
        _emit 0x76
        _emit 0xf6
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esp + 0x18]
            fcompp
            fnstsw ax
            test ah, 1
            je L0047756e
            fld qword ptr ds:[0x58a180]
            jmp L0047761c
    L0047756e:
            fld qword ptr ds:[0x58a160]
            jmp L0047761c
    L00477579:
            cmp eax, 6
            jne L004775c6
            mov edx, dword ptr [esp + 0x18]
            xor ecx, ecx
            xor eax, eax
            mov dword ptr [esp + 0x20], ebp
            mov cl, byte ptr [edx]
            mov edi, ecx
            cmp edi, ebp
            jle L004775bc
            mov ecx, dword ptr [edx + 0x24]
            mov ebx, dword ptr [ecx + 0x18cc]
    L0047759b:
            mov cl, byte ptr [eax + edx + 1]
            mov ebp, 1
            shl ebp, cl
            test ebp, ebx
            je L004775b7
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add dword ptr [esp + 0x20], ebp
    L004775b7:
            inc eax
            cmp eax, edi
            jl L0047759b
    L004775bc:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L0047761c
    L004775c6:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477616
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x18]
            _emit 0xe8
        _emit 0xe6
        _emit 0xf5
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esp + 0x18]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fmul qword ptr ds:[0x58a160]
            jmp L0047761c
    L00477616:
            fld qword ptr ds:[0x58a130]
    L0047761c:
            call _ftol
            lea edi, [ebx + 0x24]
            mov edx, eax
            mov ecx, edi
            call DRMatrix23PostRotate
            fld dword ptr [edi + 0x14]
            fld dword ptr [edi + 0x10]
            fsub dword ptr ds:[0x58a198]
            fxch st(1)
            fsub dword ptr ds:[0x58a198]
            fxch st(1)
            fstp dword ptr [edi + 0x10]
            fstp dword ptr [edi + 0x14]
            jmp L004781b5
            push edi
            call BrMatrix23Identity
            fld dword ptr [edi + 0x10]
            fsub dword ptr [esi + 0x1c]
            add esp, 4
            fstp dword ptr [edi + 0x10]
            fld dword ptr [edi + 0x14]
            fsub dword ptr [esi + 0x20]
            fstp dword ptr [edi + 0x14]
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 5
            jne L004776a3
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477698
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x3d
        _emit 0xf5
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x24]
            jmp L004777ef
    L00477698:
            fld qword ptr ds:[0x58a130]
            jmp L004777ef
    L004776a3:
            cmp eax, 3
            jne L004776b3
            fld dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x24]
            jmp L004777ef
    L004776b3:
            cmp eax, 4
            jne L004776c0
            fld dword ptr [esi + 0x18]
            jmp L004777ef
    L004776c0:
            cmp eax, ebp
            jne L00477716
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004777e9
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xe6
        _emit 0xf4
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477708
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x24]
            jmp L004777ef
    L00477708:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x24]
            jmp L004777ef
    L00477716:
            cmp eax, 2
            jne L00477743
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xa3
        _emit 0xf4
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x18]
            fcompp
            fld dword ptr [esi + 0x24]
            fnstsw ax
            test ah, 1
            je L004777ef
            fchs
            jmp L004777ef
    L00477743:
            cmp eax, 6
            jne L0047779b
            mov edx, dword ptr [esi + 0x18]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L00477791
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L0047776a:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00477788
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00477788:
            inc eax
            cmp eax, edi
            jl L0047776a
            mov dword ptr [esp + 0x20], ebp
    L00477791:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L004777ef
    L0047779b:
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004777e9
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x13
        _emit 0xf4
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x24]
            jmp L004777ef
    L004777e9:
            fld dword ptr ds:[0x58a118]
    L004777ef:
            fcom dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 1
            je L0047780f
    L004777fc:
            fsub dword ptr ds:[0x58a19c]
            fcom dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 1
            jne L004777fc
    L0047780f:
            fmul qword ptr ds:[0x58a140]
            call _ftol
            lea edi, [ebx + 0x24]
            mov edx, eax
            mov ecx, edi
            call DRMatrix23PostRotate
            fld dword ptr [edi + 0x10]
            fadd dword ptr [esi + 0x1c]
            fld dword ptr [edi + 0x14]
            fxch st(1)
            fstp dword ptr [edi + 0x10]
            fadd dword ptr [esi + 0x20]
            fstp dword ptr [edi + 0x14]
            jmp L004781b5
            push edi
            call BrMatrix23Identity
            fld dword ptr [edi + 0x10]
            fsub dword ptr [esi + 0x20]
            add esp, 4
            fstp dword ptr [edi + 0x10]
            fld dword ptr [edi + 0x14]
            fsub dword ptr [esi + 0x24]
            fstp dword ptr [edi + 0x14]
            mov edi, dword ptr [esi + 0x14]
            cmp edi, 5
            jne L004778a2
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L0047788d
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x4c
        _emit 0xf3
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fmul dword ptr [esi + 0x2c]
            fstp qword ptr [esp + 0x30]
            jmp L004779ec
    L0047788d:
            mov dword ptr [esp + 0x30], 0
            mov dword ptr [esp + 0x34], 0
            jmp L004779ec
    L004778a2:
            cmp edi, 3
            jne L004778b2
            fld dword ptr [esi + 0x1c]
            fmul dword ptr [esi + 0x2c]
            jmp L004779e8
    L004778b2:
            cmp edi, 4
            jne L004778bf
            fld dword ptr [esi + 0x1c]
            jmp L004779e8
    L004778bf:
            cmp edi, ebp
            jne L00477915
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004779e2
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0xe7
        _emit 0xf2
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477907
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x2c]
            jmp L004779e8
    L00477907:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x2c]
            jmp L004779e8
    L00477915:
            cmp edi, 2
            jne L00477942
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0xa4
        _emit 0xf2
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x1c]
            fcompp
            fld dword ptr [esi + 0x2c]
            fnstsw ax
            test ah, 1
            je L004779e8
            fchs
            jmp L004779e8
    L00477942:
            cmp edi, 6
            jne L00477994
            mov edx, dword ptr [esi + 0x1c]
            xor ebx, ebx
            xor eax, eax
            mov dword ptr [esp + 0x20], ebp
            mov bl, byte ptr [edx]
            cmp ebx, ebp
            jle L0047798a
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x18], ecx
    L00477965:
            mov cl, byte ptr [eax + edx + 1]
            mov ebp, 1
            shl ebp, cl
            mov ecx, dword ptr [esp + 0x18]
            test ebp, ecx
            je L00477985
            mov ebp, 1
            mov ecx, eax
            shl ebp, cl
            add dword ptr [esp + 0x20], ebp
    L00477985:
            inc eax
            cmp eax, ebx
            jl L00477965
    L0047798a:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L004779e8
    L00477994:
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004779e2
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x1a
        _emit 0xf2
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x2c]
            jmp L004779e8
    L004779e2:
            fld dword ptr ds:[0x58a118]
    L004779e8:
            fstp qword ptr [esp + 0x30]
    L004779ec:
            cmp edi, 5
            jne L00477a23
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477a18
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xbd
        _emit 0xf1
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x28]
            jmp L00477b6f
    L00477a18:
            fld qword ptr ds:[0x58a130]
            jmp L00477b6f
    L00477a23:
            cmp edi, 3
            jne L00477a33
            fld dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x28]
            jmp L00477b6f
    L00477a33:
            cmp edi, 4
            jne L00477a40
            fld dword ptr [esi + 0x18]
            jmp L00477b6f
    L00477a40:
            test edi, edi
            jne L00477a96
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477b69
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x66
        _emit 0xf1
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477a88
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x28]
            jmp L00477b6f
    L00477a88:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x28]
            jmp L00477b6f
    L00477a96:
            cmp edi, 2
            jne L00477ac3
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x23
        _emit 0xf1
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x18]
            fcompp
            fld dword ptr [esi + 0x28]
            fnstsw ax
            test ah, 1
            je L00477b6f
            fchs
            jmp L00477b6f
    L00477ac3:
            cmp edi, 6
            jne L00477b1b
            mov edx, dword ptr [esi + 0x18]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L00477b11
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L00477aea:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00477b08
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00477b08:
            inc eax
            cmp eax, edi
            jl L00477aea
            mov dword ptr [esp + 0x20], ebp
    L00477b11:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L00477b6f
    L00477b1b:
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477b69
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x93
        _emit 0xf0
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x28]
            jmp L00477b6f
    L00477b69:
            fld dword ptr ds:[0x58a118]
    L00477b6f:
            fld qword ptr [esp + 0x30]
            fsub qword ptr ds:[0x58a1a0]
            fxch st(1)
            fsub qword ptr ds:[0x58a1a0]
            push ecx
            lea edi, [ebx + 0x24]
            fst dword ptr [esp + 0x24]
            fxch st(1)
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push ecx
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            push edi
            call BrMatrix23PostScale
            fld dword ptr [edi + 0x10]
            fadd dword ptr [esi + 0x20]
            fld dword ptr [edi + 0x14]
            fxch st(1)
            add esp, 0xc
            fstp dword ptr [edi + 0x10]
            fadd dword ptr [esi + 0x24]
            fstp dword ptr [edi + 0x14]
            jmp L004781b5
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 5
            jne L00477bee
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477be3
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xf2
        _emit 0xef
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x20]
            jmp L00477d3a
    L00477be3:
            fld qword ptr ds:[0x58a130]
            jmp L00477d3a
    L00477bee:
            cmp eax, 3
            jne L00477bfe
            fld dword ptr [esi + 0x18]
            fmul dword ptr [esi + 0x20]
            jmp L00477d3a
    L00477bfe:
            cmp eax, 4
            jne L00477c0b
            fld dword ptr [esi + 0x18]
            jmp L00477d3a
    L00477c0b:
            cmp eax, ebp
            jne L00477c61
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477d34
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x9b
        _emit 0xef
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477c53
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x20]
            jmp L00477d3a
    L00477c53:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x20]
            jmp L00477d3a
    L00477c61:
            cmp eax, 2
            jne L00477c8e
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x58
        _emit 0xef
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x18]
            fcompp
            fld dword ptr [esi + 0x20]
            fnstsw ax
            test ah, 1
            je L00477d3a
            fchs
            jmp L00477d3a
    L00477c8e:
            cmp eax, 6
            jne L00477ce6
            mov edx, dword ptr [esi + 0x18]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L00477cdc
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L00477cb5:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00477cd3
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00477cd3:
            inc eax
            cmp eax, edi
            jl L00477cb5
            mov dword ptr [esp + 0x20], ebp
    L00477cdc:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L00477d3a
    L00477ce6:
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477d34
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xc8
        _emit 0xee
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x20]
            jmp L00477d3a
    L00477d34:
            fld dword ptr ds:[0x58a118]
    L00477d3a:
            fstp dword ptr [ebx + 0x34]
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 5
            jne L00477d70
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004781ac
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x65
        _emit 0xee
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fmul dword ptr [esi + 0x24]
            jmp L004781b2
    L00477d70:
            cmp eax, 3
            jne L00477d80
            fld dword ptr [esi + 0x1c]
            fmul dword ptr [esi + 0x24]
            jmp L004781b2
    L00477d80:
            cmp eax, 4
            jne L00477d8d
            fld dword ptr [esi + 0x1c]
            jmp L004781b2
    L00477d8d:
            test eax, eax
            jne L00477de3
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477ebc
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x19
        _emit 0xee
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477dd5
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x24]
            jmp L004781b2
    L00477dd5:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x24]
            jmp L004781b2
    L00477de3:
            cmp eax, 2
            jne L00477e10
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0xd6
        _emit 0xed
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x1c]
            fcompp
            fld dword ptr [esi + 0x24]
            fnstsw ax
            test ah, 1
            je L004781b2
            fchs
            jmp L004781b2
    L00477e10:
            cmp eax, 6
            jne L00477e6b
            mov edx, dword ptr [esi + 0x1c]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L00477e5e
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L00477e37:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00477e55
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00477e55:
            inc eax
            cmp eax, edi
            jl L00477e37
            mov dword ptr [esp + 0x20], ebp
    L00477e5e:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L004781b2
    L00477e6b:
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00477ebc
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x43
        _emit 0xed
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x24]
            jmp L004781b2
    L00477ebc:
            fld dword ptr ds:[0x58a118]
            jmp L004781b2
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 5
            jne L00477ef7
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478035
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xdb
        _emit 0xec
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            jmp L0047803b
    L00477ef7:
            cmp eax, 3
            jne L00477f04
            fld dword ptr [esi + 0x18]
            jmp L0047803b
    L00477f04:
            cmp eax, 4
            jne L00477f11
            fld dword ptr [esi + 0x18]
            jmp L0047803b
    L00477f11:
            cmp eax, ebp
            jne L00477f61
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478035
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x95
        _emit 0xec
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00477f56
            fsub dword ptr ds:[0x58a150]
            jmp L0047803b
    L00477f56:
            fsubr dword ptr ds:[0x58a174]
            jmp L0047803b
    L00477f61:
            cmp eax, 2
            jne L00477f96
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0x58
        _emit 0xec
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x18]
            fcompp
            fnstsw ax
            test ah, 1
            je L00477f8b
            fld qword ptr ds:[0x58a1a0]
            jmp L0047803b
    L00477f8b:
            fld qword ptr ds:[0x58a120]
            jmp L0047803b
    L00477f96:
            cmp eax, 6
            jne L00477fee
            mov edx, dword ptr [esi + 0x18]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L00477fe4
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L00477fbd:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00477fdb
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00477fdb:
            inc eax
            cmp eax, edi
            jl L00477fbd
            mov dword ptr [esp + 0x20], ebp
    L00477fe4:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L0047803b
    L00477fee:
            fld dword ptr [esi + 0x18]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478035
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x18]
            _emit 0xe8
        _emit 0xc0
        _emit 0xeb
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x18]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            jmp L0047803b
    L00478035:
            fld qword ptr ds:[0x58a130]
    L0047803b:
            fstp dword ptr [ebx + 0x34]
            mov eax, dword ptr [esi + 0x14]
            cmp eax, 5
            jne L0047806e
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004781ac
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x64
        _emit 0xeb
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            jmp L004781b2
    L0047806e:
            cmp eax, 3
            jne L0047807b
            fld dword ptr [esi + 0x1c]
            jmp L004781b2
    L0047807b:
            cmp eax, 4
            jne L00478088
            fld dword ptr [esi + 0x1c]
            jmp L004781b2
    L00478088:
            test eax, eax
            jne L004780d8
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004781ac
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x1e
        _emit 0xeb
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L004780cd
            fsub dword ptr ds:[0x58a150]
            jmp L004781b2
    L004780cd:
            fsubr dword ptr ds:[0x58a174]
            jmp L004781b2
    L004780d8:
            cmp eax, 2
            jne L0047810d
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0xe1
        _emit 0xea
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x1c]
            fcompp
            fnstsw ax
            test ah, 1
            je L00478102
            fld qword ptr ds:[0x58a1a0]
            jmp L004781b2
    L00478102:
            fld qword ptr ds:[0x58a120]
            jmp L004781b2
    L0047810d:
            cmp eax, 6
            jne L00478165
            mov edx, dword ptr [esi + 0x1c]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L0047815b
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L00478134:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00478152
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00478152:
            inc eax
            cmp eax, edi
            jl L00478134
            mov dword ptr [esp + 0x20], ebp
    L0047815b:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L004781b2
    L00478165:
            fld dword ptr [esi + 0x1c]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004781ac
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x1c]
            _emit 0xe8
        _emit 0x49
        _emit 0xea
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x1c]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            jmp L004781b2
    L004781ac:
            fld qword ptr ds:[0x58a130]
    L004781b2:
            fstp dword ptr [ebx + 0x38]
    L004781b5:
            cmp dword ptr [esi + 0x10], -1
            je L004781c9
            mov edx, dword ptr [esi + 8]
            push 1
            push edx
            call BrMaterialUpdate
            add esp, 8
    L004781c9:
            xor ebp, ebp
    L004781cb:
            mov eax, dword ptr [esi + 0x30]
            cmp eax, -1
            je L00478686
            cmp eax, 5
            jne L0047820e
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478203
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0xd2
        _emit 0xe9
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fmul dword ptr [esi + 0x3c]
            jmp L0047835a
    L00478203:
            fld qword ptr ds:[0x58a130]
            jmp L0047835a
    L0047820e:
            cmp eax, 3
            jne L0047821e
            fld dword ptr [esi + 0x3c]
            fmul dword ptr [esi + 0x34]
            jmp L0047835a
    L0047821e:
            cmp eax, 4
            jne L0047822b
            fld dword ptr [esi + 0x34]
            jmp L0047835a
    L0047822b:
            cmp eax, ebp
            jne L00478281
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478354
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x7b
        _emit 0xe9
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00478273
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x3c]
            jmp L0047835a
    L00478273:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x3c]
            jmp L0047835a
    L00478281:
            cmp eax, 2
            jne L004782ae
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x38
        _emit 0xe9
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x34]
            fcompp
            fld dword ptr [esi + 0x3c]
            fnstsw ax
            test ah, 1
            je L0047835a
            fchs
            jmp L0047835a
    L004782ae:
            cmp eax, 6
            jne L00478306
            mov edx, dword ptr [esi + 0x34]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L004782fc
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L004782d5:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L004782f3
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L004782f3:
            inc eax
            cmp eax, edi
            jl L004782d5
            mov dword ptr [esp + 0x20], ebp
    L004782fc:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L0047835a
    L00478306:
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478354
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0xa8
        _emit 0xe8
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x3c]
            jmp L0047835a
    L00478354:
            fld dword ptr ds:[0x58a118]
    L0047835a:
            fld dword ptr [esi + 0x38]
            fadd st(0), st(1)
            fstp dword ptr [ebx + 0x10]
            mov eax, dword ptr [esi + 0x30]
            cmp eax, 5
            fstp st(0)
            jne L0047839e
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478393
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x42
        _emit 0xe8
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fmul dword ptr [esi + 0x44]
            jmp L004784ea
    L00478393:
            fld qword ptr ds:[0x58a130]
            jmp L004784ea
    L0047839e:
            cmp eax, 3
            jne L004783ae
            fld dword ptr [esi + 0x44]
            fmul dword ptr [esi + 0x34]
            jmp L004784ea
    L004783ae:
            cmp eax, 4
            jne L004783bb
            fld dword ptr [esi + 0x34]
            jmp L004784ea
    L004783bb:
            test eax, eax
            jne L00478411
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004784e4
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0xeb
        _emit 0xe7
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00478403
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x44]
            jmp L004784ea
    L00478403:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x44]
            jmp L004784ea
    L00478411:
            cmp eax, 2
            jne L0047843e
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0xa8
        _emit 0xe7
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x34]
            fcompp
            fld dword ptr [esi + 0x44]
            fnstsw ax
            test ah, 1
            je L004784ea
            fchs
            jmp L004784ea
    L0047843e:
            cmp eax, 6
            jne L00478496
            mov edx, dword ptr [esi + 0x34]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L0047848c
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L00478465:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00478483
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00478483:
            inc eax
            cmp eax, edi
            jl L00478465
            mov dword ptr [esp + 0x20], ebp
    L0047848c:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L004784ea
    L00478496:
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004784e4
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x18
        _emit 0xe7
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x44]
            jmp L004784ea
    L004784e4:
            fld dword ptr ds:[0x58a118]
    L004784ea:
            fld dword ptr [esi + 0x40]
            fadd st(0), st(1)
            fstp dword ptr [ebx + 0x14]
            mov eax, dword ptr [esi + 0x30]
            cmp eax, 5
            fstp st(0)
            jne L0047852e
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478523
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0xb2
        _emit 0xe6
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fmul dword ptr [esi + 0x4c]
            jmp L0047867a
    L00478523:
            fld qword ptr ds:[0x58a130]
            jmp L0047867a
    L0047852e:
            cmp eax, 3
            jne L0047853e
            fld dword ptr [esi + 0x4c]
            fmul dword ptr [esi + 0x34]
            jmp L0047867a
    L0047853e:
            cmp eax, 4
            jne L0047854b
            fld dword ptr [esi + 0x34]
            jmp L0047867a
    L0047854b:
            test eax, eax
            jne L004785a1
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478674
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x5b
        _emit 0xe6
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00478593
            fsub dword ptr ds:[0x58a150]
            fmul dword ptr [esi + 0x4c]
            jmp L0047867a
    L00478593:
            fsubr dword ptr ds:[0x58a174]
            fmul dword ptr [esi + 0x4c]
            jmp L0047867a
    L004785a1:
            cmp eax, 2
            jne L004785ce
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x18
        _emit 0xe6
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x34]
            fcompp
            fld dword ptr [esi + 0x4c]
            fnstsw ax
            test ah, 1
            je L0047867a
            fchs
            jmp L0047867a
    L004785ce:
            cmp eax, 6
            jne L00478626
            mov edx, dword ptr [esi + 0x34]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L0047861c
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L004785f5:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00478613
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00478613:
            inc eax
            cmp eax, edi
            jl L004785f5
            mov dword ptr [esp + 0x20], ebp
    L0047861c:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            jmp L0047867a
    L00478626:
            fld dword ptr [esi + 0x34]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L00478674
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x34]
            _emit 0xe8
        _emit 0x88
        _emit 0xe5
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x34]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fsin
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esi + 0x4c]
            jmp L0047867a
    L00478674:
            fld dword ptr ds:[0x58a118]
    L0047867a:
            fld dword ptr [esi + 0x48]
            fadd st(0), st(1)
            fstp dword ptr [ebx + 0x18]
            xor ebp, ebp
            fstp st(0)
    L00478686:
            mov eax, dword ptr [esi + 0x50]
            cmp eax, 3
            ja L00478ba3
            jmp dword ptr [eax*4 + 0x478be4]
            cmp dword ptr ds:[gPed_676914], ebp
            je L004786bb
            call ARReplayIsReallyPaused
            test eax, eax
            je L004786bb
            mov eax, dword ptr [esi + 0xc]
            cmp eax, 3
            je L004786bb
            cmp eax, 4
            jne L00478ba3
    L004786bb:
            cmp dword ptr [esi + 0x54], 1
            jne L004788da
            mov eax, dword ptr [esi + 0x5c]
            cmp eax, 5
            jne L00478713
            fld dword ptr [esi + 0x60]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004786fe
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x60]
            _emit 0xe8
        _emit 0xe1
        _emit 0xe4
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x60]
            fimul dword ptr [esi + 0x64]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L004786fe:
            fld qword ptr ds:[0x58a130]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L00478713:
            cmp eax, 3
            jne L0047872d
            fild dword ptr [esi + 0x64]
            fmul dword ptr [esi + 0x60]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L0047872d:
            cmp eax, 4
            jne L00478744
            fld dword ptr [esi + 0x60]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L00478744:
            cmp eax, ebp
            jne L004787ae
            fld dword ptr [esi + 0x60]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004788c8
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x60]
            _emit 0xe8
        _emit 0x62
        _emit 0xe4
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x60]
            fcom qword ptr ds:[0x58a168]
            fmul dword ptr ds:[0x58a170]
            fnstsw ax
            test ah, 1
            je L00478796
            fsub dword ptr ds:[0x58a150]
            fimul dword ptr [esi + 0x64]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L00478796:
            fsubr dword ptr ds:[0x58a174]
            fimul dword ptr [esi + 0x64]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L004787ae:
            cmp eax, 2
            jne L00478803
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x60]
            _emit 0xe8
        _emit 0x0b
        _emit 0xe4
        _emit 0x0f
        _emit 0x00
            fadd st(0), st(0)
            fld dword ptr [esi + 0x60]
            fcompp
            fnstsw ax
            test ah, 1
            je L004787e9
            mov edx, dword ptr [esi + 0x64]
            neg edx
            mov dword ptr [esp + 0x20], edx
            fild dword ptr [esp + 0x20]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L004787e9:
            mov eax, dword ptr [esi + 0x64]
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L00478803:
            cmp eax, 6
            jne L00478868
            mov edx, dword ptr [esi + 0x60]
            xor ecx, ecx
            xor ebp, ebp
            xor eax, eax
            mov cl, byte ptr [edx]
            mov dword ptr [esp + 0x20], ebp
            mov edi, ecx
            test edi, edi
            jle L00478851
            mov ecx, dword ptr [edx + 0x24]
            mov ecx, dword ptr [ecx + 0x18cc]
            mov dword ptr [esp + 0x20], ecx
    L0047882a:
            mov cl, byte ptr [eax + edx + 1]
            mov ebx, 1
            shl ebx, cl
            mov ecx, dword ptr [esp + 0x20]
            test ebx, ecx
            je L00478848
            mov ebx, 1
            mov ecx, eax
            shl ebx, cl
            add ebp, ebx
    L00478848:
            inc eax
            cmp eax, edi
            jl L0047882a
            mov dword ptr [esp + 0x20], ebp
    L00478851:
            fild dword ptr [esp + 0x20]
            mov ebx, dword ptr [esp + 0x1c]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L00478868:
            fld dword ptr [esi + 0x60]
            fcomp dword ptr ds:[0x58a118]
            fnstsw ax
            test ah, 0x40
            jne L004788c8
            fld dword ptr [esp + 0x14]
            fld dword ptr [esi + 0x60]
            _emit 0xe8
        _emit 0x46
        _emit 0xe3
        _emit 0x0f
        _emit 0x00
            fdiv dword ptr [esi + 0x60]
            fmul qword ptr ds:[0x58a188]
            fmul qword ptr ds:[0x58a140]
            call _ftol
            fild dword ptr [esi + 0x64]
            and eax, 0xffff
            mov dword ptr [esp + 0x20], eax
            fild dword ptr [esp + 0x20]
            fmul qword ptr ds:[0x58a190]
            fxch st(1)
            fxch st(1)
            fsin
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fmulp st(1), st(0)
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L004788c8:
            fld dword ptr ds:[0x58a118]
            call _ftol
            mov dword ptr [esi + 0x68], eax
            xor ebp, ebp
            jmp L00478905
    L004788da:
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esi + 0x58]
            fcomp dword ptr [esi + 0x60]
            fnstsw ax
            test ah, 1
            jne L00478905
            mov edx, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0x64]
            mov dword ptr [esi + 0x58], edx
            mov edx, dword ptr [esi + 0x68]
            inc edx
            mov eax, edx
            mov dword ptr [esi + 0x68], edx
            cmp eax, ecx
            jl L00478905
            mov dword ptr [esi + 0x68], ebp
    L00478905:
            mov eax, dword ptr [esi + 0x68]
            mov ecx, dword ptr [ebx + 0x40]
            xor edi, edi
            mov eax, dword ptr [esi + eax*4 + 0x70]
            cmp ecx, eax
            je L00478923
            mov dword ptr [ebx + 0x40], eax
            mov dword ptr [ebx + 0x94], eax
            mov edi, 8
    L00478923:
            cmp dword ptr [esi + 0x6c], ebp
            je L0047897a
            mov eax, dword ptr [esi + 0x68]
            mov edx, dword ptr [esi + 8]
            add eax, 6
            lea ebx, [edx + 0x24]
            lea ecx, [eax + eax*2]
            fld dword ptr [esi + ecx*8]
            _emit 0xd8
        _emit 0x1b
            lea ecx, [esi + ecx*8]
            fnstsw ax
            test ah, 0x40
            je L0047896d
            fld dword ptr [ecx + 0xc]
            fcomp dword ptr [edx + 0x30]
            fnstsw ax
            test ah, 0x40
            je L0047896d
            fld dword ptr [ecx + 0x10]
            fcomp dword ptr [edx + 0x34]
            fnstsw ax
            test ah, 0x40
            je L0047896d
            fld dword ptr [ecx + 0x14]
            fcomp dword ptr [edx + 0x38]
            fnstsw ax
            test ah, 0x40
            jne L0047897a
    L0047896d:
            push ecx
            push ebx
            call BrMatrix23Copy
            add esp, 8
            or edi, 1
    L0047897a:
            cmp edi, ebp
            je L00478ba3
            mov edx, dword ptr [esi + 8]
            push edi
            push edx
            call BrMaterialUpdate
            add esp, 8
            jmp L00478ba3
            cmp dword ptr ds:[gPed_676914], ebp
            je L004789a9
            call ARReplayIsReallyPaused
            test eax, eax
            jne L00478ba3
    L004789a9:
            fld dword ptr [esi + 0x58]
            call _ftol
            mov ecx, eax
            mov eax, dword ptr [esp + 0x24]
            cmp eax, ecx
            jae L004789c6
            lea edx, [ecx + ecx]
            sub edx, eax
            mov eax, edx
            mov dword ptr [esp + 0x24], eax
    L004789c6:
            cmp dword ptr [esi + 0x54], 1
            jne L004789dc
            cmp ecx, ebp
            je L00478a06
            sub eax, ecx
            xor edx, edx
            div dword ptr [esi + 0x94]
            jmp L00478a0f
    L004789dc:
            mov dword ptr [esp + 0x38], eax
            mov eax, dword ptr [esi + 0x94]
            mov dword ptr [esp + 0x3c], ebp
            mov dword ptr [esp + 0x40], eax
            fild qword ptr [esp + 0x38]
            mov dword ptr [esp + 0x44], ebp
            fsub dword ptr [esi + 0x58]
            fild qword ptr [esp + 0x40]
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00478a0d
    L00478a06:
            mov eax, 1
            jmp L00478a0f
    L00478a0d:
            xor eax, eax
    L00478a0f:
            cmp eax, ebp
            jle L00478ba3
            lea edi, [esi + 0x64]
            mov ebp, eax
    L00478a1c:
            mov ecx, edi
            call PlayNextFlicFrame
            mov ecx, dword ptr [esi + 8]
            mov ebx, eax
            push 0xfff
            mov edx, dword ptr [ecx + 0x40]
            push edx
            call BrMapUpdate
            mov eax, dword ptr [esi + 8]
            add esp, 8
            push 8
            push eax
            call BrMaterialUpdate
            add esp, 8
            test ebx, ebx
            je L00478a74
            mov ecx, edi
            call EndFlic
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esi + 0x5c]
            push 0
            push 0
            mov edx, dword ptr [ecx + 0x40]
            mov ecx, dword ptr [esi + 0x60]
            push 0
            push edx
            push eax
            push ecx
            push edi
            or edx, 0xffffffff
            lea ecx, [esi + 0x6c]
            call StartFlic
    L00478a74:
            mov edx, dword ptr [esp + 0x14]
            dec ebp
            mov dword ptr [esi + 0x58], edx
            jne L00478a1c
            jmp L00478ba3
            cmp dword ptr ds:[gPed_676914], ebp
            je L00478a98
            call ARReplayIsReallyPaused
            test eax, eax
            jne L00478ba3
    L00478a98:
            mov eax, dword ptr [esi + 0x64]
            cmp eax, 1
            jne L00478aa8
            mov ecx, dword ptr [esi + 0x68]
            jmp L00478b33
    L00478aa8:
            xor ecx, ecx
            cmp eax, ebp
            mov dword ptr [esp + 0x28], 0x4f000000
            jle L00478b33
            lea edi, [esi + 0x68]
            mov ebx, eax
    L00478abb:
            fld dword ptr ds:[0x75bc7c]
            mov edx, dword ptr [edi]
            fld dword ptr ds:[0x75bc78]
            fsub dword ptr [edx + 0x50]
            fxch st(1)
            fsub dword ptr [edx + 0x54]
            fld dword ptr ds:[0x75bc80]
            fsub dword ptr [edx + 0x58]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fst dword ptr [esp + 0x4c]
            fmul dword ptr [esp + 0x4c]
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fmul dword ptr [esp + 0x50]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcom dword ptr [esp + 0x28]
            fnstsw ax
            test ah, 1
            je L00478b2b
            mov eax, dword ptr [esp + 0x48]
            mov ecx, edx
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x54], eax
            mov eax, dword ptr [esp + 0x50]
            mov dword ptr [esp + 0x58], edx
            fstp dword ptr [esp + 0x28]
            mov dword ptr [esp + 0x5c], eax
            jmp L00478b2d
    L00478b2b:
            fstp st(0)
    L00478b2d:
            add edi, 4
            dec ebx
            jne L00478abb
    L00478b33:
            cmp ecx, ebp
            je L00478ba3
            cmp dword ptr [esi + 0x5c], 1
            jne L00478b67
            mov eax, dword ptr [esp + 0x54]
            lea edx, [ecx + 0x2c]
            mov word ptr [ecx + 0x28], 4
            mov dword ptr [edx], eax
            mov eax, dword ptr [esp + 0x58]
            mov dword ptr [edx + 4], eax
            mov eax, dword ptr [esp + 0x5c]
            mov dword ptr [edx + 8], eax
            mov dword ptr [ecx + 0x38], ebp
            mov dword ptr [ecx + 0x3c], 0x3f800000
            mov dword ptr [ecx + 0x40], ebp
    L00478b67:
            mov edx, dword ptr [esi + 8]
            jmp L00478b9e
            cmp dword ptr ds:[gPed_676914], ebp
            je L00478b7d
            call ARReplayIsReallyPaused
            test eax, eax
            jne L00478ba3
    L00478b7d:
            mov edi, dword ptr [esi + 0x64]
            cmp edi, ebp
            je L00478ba3
            lea ecx, [esi + 0x68]
            lea edx, [edi + 0x2c]
            push ecx
            push offset gCamera_to_world
            push edx
            call BrMatrix34Mul
            mov edx, dword ptr [esi + 8]
            add esp, 0xc
            mov ecx, edi
    L00478b9e:
            call AddExtraRender
    L00478ba3:
            mov eax, dword ptr [esp + 0x2c]
            mov ecx, dword ptr ds:[gFunkotronics_array_size]
            inc eax
            add esi, 0x158
            cmp eax, ecx
            mov dword ptr [esp + 0x2c], eax
            jl L00477281
    L00478bc0:
            call LetFlicFuckWithPalettes
    L00478bc5:
            pop edi
            pop esi
            pop ebp
            pop ebx
            mov esp, ebp
            pop ebp
            ret
            lea ecx, [ecx]
            _emit 0x2d
            _emit 0x74
            _emit 0x47
            _emit 0x00
            _emit 0x4e
            _emit 0x76
            _emit 0x47
            _emit 0x00
            _emit 0x3f
            _emit 0x78
            _emit 0x47
            _emit 0x00
            _emit 0xb4
            _emit 0x7b
            _emit 0x47
            _emit 0x00
            _emit 0xc7
            _emit 0x7e
            _emit 0x47
            _emit 0x00
            _emit 0x99
            _emit 0x86
            _emit 0x47
            _emit 0x00
            _emit 0x94
            _emit 0x89
            _emit 0x47
            _emit 0x00
            _emit 0x83
            _emit 0x8a
            _emit 0x47
            _emit 0x00
            _emit 0x6c
            _emit 0x8b
            _emit 0x47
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
