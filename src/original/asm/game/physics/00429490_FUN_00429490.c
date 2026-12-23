/* Original assembly of FUN_00429490. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00429490
void C2_NAKED C2_HOOK_FASTCALL FUN_00429490(tPhysics_object* pObject) {
    __asm {
            sub esp, 0x150
            push ebp
            mov ebp, ecx
            test ecx, ecx
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 8], ebp
            je L004296e3
            push edi
            push esi
            push ebx
            jmp L004294b6
    L004294b2:
            mov ebp, dword ptr [esp + 0x14]
    L004294b6:
            mov esi, dword ptr [ebp + 0x220]
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            je L004296ce
            lea eax, [ebp + 0x8c]
            mov dword ptr [esp + 0x30], eax
            jmp L004294d8
    L004294d4:
            mov esi, dword ptr [esp + 0x10]
    L004294d8:
            lea ecx, [esi + 0x8c]
            lea edx, [esp + 0x70]
            push ecx
            push edx
            call BrMatrix34LPInverse
            mov ecx, dword ptr [esp + 0x38]
            add esp, 8
            lea eax, [esp + 0x70]
            lea edx, [esp + 0x40]
            push eax
            push ecx
            push edx
            call BrMatrix34Mul
            mov eax, dword ptr [ebp + 0x20]
            add esp, 0xc
            cmp dword ptr [eax], 0
            jne L004296bc
            mov ecx, dword ptr [esi + 0x20]
            cmp dword ptr [ecx], 0
            jne L004296bc
            xor esi, esi
            xor edi, edi
            jmp L00429525
    L00429521:
            mov ebp, dword ptr [esp + 0x14]
    L00429525:
            mov eax, dword ptr [ebp + 0x20]
            mov ebx, esi
            and ebx, 2
            je L00429538
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x18], edx
            jmp L0042953f
    L00429538:
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x18], ecx
    L0042953f:
            mov ecx, esi
            and ecx, 1
            mov dword ptr [esp + 0x2c], ecx
            je L00429553
            mov edx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x1c], edx
            jmp L0042955a
    L00429553:
            mov ecx, dword ptr [eax + 0x14]
            mov dword ptr [esp + 0x1c], ecx
    L0042955a:
            mov ebp, esi
            and ebp, 4
            je L0042956a
            mov edx, dword ptr [eax + 0xc]
            mov dword ptr [esp + 0x20], edx
            jmp L00429571
    L0042956a:
            mov eax, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0x20], eax
    L00429571:
            lea ecx, [esp + 0x40]
            lea edx, [esp + 0x18]
            push ecx
            lea eax, [esp + edi + 0xa4]
            push edx
            push eax
            call BrMatrix34ApplyP
            add esp, 0xc
            test ebx, ebx
            je L0042959f
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 0x20]
            mov edx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x18], edx
            jmp L004295ad
    L0042959f:
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 0x20]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [esp + 0x18], ecx
    L004295ad:
            mov ecx, dword ptr [esp + 0x2c]
            test ecx, ecx
            je L004295be
            mov edx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x1c], edx
            jmp L004295c5
    L004295be:
            mov ecx, dword ptr [eax + 0x14]
            mov dword ptr [esp + 0x1c], ecx
    L004295c5:
            test ebp, ebp
            je L004295d2
            mov edx, dword ptr [eax + 0xc]
            mov dword ptr [esp + 0x20], edx
            jmp L004295d9
    L004295d2:
            mov eax, dword ptr [eax + 0x18]
            mov dword ptr [esp + 0x20], eax
    L004295d9:
            fld dword ptr [esp + 0x18]
            fsub dword ptr [esp + 0x64]
            lea ecx, [esp + 0x40]
            lea edx, [esp + 0x34]
            push ecx
            lea eax, [esp + edi + 0x104]
            push edx
            push eax
            fstp dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x28]
            fsub dword ptr [esp + 0x74]
            fstp dword ptr [esp + 0x44]
            fld dword ptr [esp + 0x2c]
            fsub dword ptr [esp + 0x78]
            fstp dword ptr [esp + 0x48]
            call BrMatrix34TApplyV
            add esp, 0xc
            add edi, 0xc
            inc esi
            cmp edi, 0x60
            jl L00429521
            mov esi, offset gBox_edges_0058f7f0
    L00429629:
            mov eax, dword ptr [esp + 0x10]
            lea ecx, [esp + 0x28]
            push ecx
            lea edx, [esp + 0x1c]
            mov ecx, dword ptr [eax + 0x20]
            xor eax, eax
            mov al, byte ptr [esi + 1]
            push edx
            add ecx, 4
            lea edx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [esi]
            push ecx
            lea edx, [esp + edx*4 + 0xac]
            lea eax, [eax + eax*2]
            lea ecx, [esp + eax*4 + 0xac]
            call LineBoxColl
            test eax, eax
            jne L004296b0
            mov eax, dword ptr [esp + 0x14]
            lea ecx, [esp + 0x28]
            push ecx
            lea edx, [esp + 0x1c]
            mov ecx, dword ptr [eax + 0x20]
            xor eax, eax
            mov al, byte ptr [esi + 1]
            push edx
            add ecx, 4
            lea edx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [esi]
            push ecx
            lea edx, [esp + edx*4 + 0x10c]
            lea eax, [eax + eax*2]
            lea ecx, [esp + eax*4 + 0x10c]
            call LineBoxColl
            test eax, eax
            jne L004296b0
            add esi, 2
            cmp esi, offset gSoftness_names
            jl L00429629
            jmp L004296b4
    L004296b0:
            inc dword ptr [esp + 0x24]
    L004296b4:
            mov esi, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
    L004296bc:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            jne L004294d4
    L004296ce:
            mov ebp, dword ptr [ebp + 0x220]
            test ebp, ebp
            mov dword ptr [esp + 0x14], ebp
            jne L004294b2
            pop ebx
            pop esi
            pop edi
    L004296e3:
            pop ebp
            add esp, 0x150
            ret
            nop
            nop
            nop
            nop
            nop
            sub esp, 0x210
            push ebx
            mov ebx, ecx
            push ebp
            push esi
            test ebx, ebx
            push edi
            mov dword ptr [esp + 0x14], ebx
            je L004298f1
    L00429708:
            mov esi, dword ptr [ebx + 0x220]
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            je L004298d9
            lea eax, [ebx + 0xf4]
            mov dword ptr [esp + 0x3c], eax
            jmp L0042972a
    L00429726:
            mov esi, dword ptr [esp + 0x10]
    L0042972a:
            mov ecx, dword ptr [esp + 0x3c]
            mov ebp, dword ptr [ebx + 0x20]
            mov edi, dword ptr [esi + 0x20]
            lea edx, [esi + 0xf4]
            call BoundsOverlapTest__finteray
            test eax, eax
            je L004298c7
            mov ecx, dword ptr [ebx + 0x20]
            cmp dword ptr [ecx], 0
            jne L004298c7
            mov edx, dword ptr [esi + 0x20]
            cmp dword ptr [edx], 0
            jne L004298c7
            mov eax, dword ptr [ebx]
            mov esi, dword ptr [esi]
            add eax, 0x2c
            lea ecx, [esp + 0x40]
            push eax
            push ecx
            add esi, 0x2c
            call BrMatrix34LPInverse
            add esp, 8
            lea edx, [esp + 0x40]
            lea eax, [esp + 0x70]
            push edx
            push esi
            push eax
            call BrMatrix34Mul
            add esp, 0xc
            xor ebx, ebx
            lea esi, [esp + 0xa0]
    L00429793:
            test bl, 2
            je L004297a1
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esp + 0x30], ecx
            jmp L004297a8
    L004297a1:
            mov edx, dword ptr [edi + 0x10]
            mov dword ptr [esp + 0x30], edx
    L004297a8:
            test bl, 1
            je L004297b6
            mov eax, dword ptr [edi + 8]
            mov dword ptr [esp + 0x34], eax
            jmp L004297bd
    L004297b6:
            mov ecx, dword ptr [edi + 0x14]
            mov dword ptr [esp + 0x34], ecx
    L004297bd:
            test bl, 4
            je L004297cb
            mov edx, dword ptr [edi + 0xc]
            mov dword ptr [esp + 0x38], edx
            jmp L004297d2
    L004297cb:
            mov eax, dword ptr [edi + 0x18]
            mov dword ptr [esp + 0x38], eax
    L004297d2:
            lea ecx, [esp + 0x70]
            lea edx, [esp + 0x30]
            push ecx
            push edx
            push esi
            call BrMatrix34ApplyP
            add esp, 0xc
            inc ebx
            add esi, 0xc
            cmp ebx, 8
            jl L00429793
            mov edi, offset gBox_edges_0058f7f0+0x1
    L004297f3:
            mov al, byte ptr [edi - 1]
            test al, 2
            je L00429803
            mov ecx, dword ptr [ebp + 4]
            mov dword ptr [esp + 0x24], ecx
            jmp L0042980a
    L00429803:
            mov edx, dword ptr [ebp + 0x10]
            mov dword ptr [esp + 0x24], edx
    L0042980a:
            test al, 1
            je L00429817
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [esp + 0x28], ecx
            jmp L0042981e
    L00429817:
            mov edx, dword ptr [ebp + 0x14]
            mov dword ptr [esp + 0x28], edx
    L0042981e:
            test al, 4
            je L0042982b
            mov eax, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x2c], eax
            jmp L00429832
    L0042982b:
            mov ecx, dword ptr [ebp + 0x18]
            mov dword ptr [esp + 0x2c], ecx
    L00429832:
            mov al, byte ptr [edi]
            test al, 2
            je L00429841
            mov edx, dword ptr [ebp + 4]
            mov dword ptr [esp + 0x18], edx
            jmp L00429848
    L00429841:
            mov ecx, dword ptr [ebp + 0x10]
            mov dword ptr [esp + 0x18], ecx
    L00429848:
            test al, 1
            je L00429855
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [esp + 0x1c], edx
            jmp L0042985c
    L00429855:
            mov ecx, dword ptr [ebp + 0x14]
            mov dword ptr [esp + 0x1c], ecx
    L0042985c:
            test al, 4
            je L00429869
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [esp + 0x20], edx
            jmp L00429870
    L00429869:
            mov eax, dword ptr [ebp + 0x18]
            mov dword ptr [esp + 0x20], eax
    L00429870:
            mov esi, offset gBox_edges_0058f7f0
    L00429875:
            xor eax, eax
            mov al, byte ptr [esi + 1]
            lea ecx, [eax + eax*2]
            xor eax, eax
            mov al, byte ptr [esi]
            lea edx, [esp + ecx*4 + 0xa0]
            lea eax, [eax + eax*2]
            push edx
            lea edx, [esp + 0x1c]
            lea ecx, [esp + eax*4 + 0xa4]
            push ecx
            lea ecx, [esp + 0x2c]
            call L00429900
            test eax, eax
            jne L004298ec
            add esi, 2
            cmp esi, offset gSoftness_names
            jl L00429875
            add edi, 2
            cmp edi, offset gSoftness_names+0x1
            jl L004297f3
            mov esi, dword ptr [esp + 0x10]
            mov ebx, dword ptr [esp + 0x14]
    L004298c7:
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            mov dword ptr [esp + 0x10], esi
            jne L00429726
    L004298d9:
            mov ebx, dword ptr [ebx + 0x220]
            test ebx, ebx
            mov dword ptr [esp + 0x14], ebx
            je L004298f1
            jmp L00429708
    L004298ec:
            mov eax, 1
    L004298f1:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x210
            ret
            nop
            nop
            nop
            nop
    L00429900:
            sub esp, 0x30
            mov eax, dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x00
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x21
            mov edx, dword ptr [esp + 0x34]
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(4)
            _emit 0xd8
        _emit 0x22
            fxch st(3)
            fsub dword ptr [edx + 4]
            fxch st(2)
            fsub dword ptr [edx + 8]
            fxch st(4)
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            fxch st(4)
            fst dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            fstp dword ptr [esp + 8]
            fxch st(3)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x1c]
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 4]
            fxch st(1)
            faddp st(2), st(0)
            fsubp st(2), st(0)
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x38]
            fcomp qword ptr [gDouble_005899e8]
            fnstsw ax
            test ah, 0x41
            jne L00429b9d
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x02
            _emit 0xd8
        _emit 0x21
            fxch st(1)
            fsub dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x14]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdiv dword ptr [esp + 0x38]
            fabs
            fcomp qword ptr [gDouble_005899f8]
            fnstsw ax
            test ah, 1
            je L00429b9d
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fdiv dword ptr [esp + 0x38]
            fxch st(1)
            fdiv dword ptr [esp + 0x38]
            fxch st(2)
            fdiv dword ptr [esp + 0x38]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fmul dword ptr [esp + 4]
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fld dword ptr [esp + 0xc]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(4)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fxch st(3)
            fxch st(1)
            fld st(3)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(5)
            fmul dword ptr [esp + 4]
            fxch st(3)
            fsubp st(1), st(0)
            fld st(0)
            fxch st(3)
            fsubp st(5), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fld st(4)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fld st(0)
            fabs
            fcomp qword ptr [gDouble_005899e8]
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L00429b95
            fxch st(3)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fdiv st(0), st(1)
            fchs
            fstp dword ptr [esp + 0x38]
            fstp st(0)
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00429b9d
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00429b9d
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fadd dword ptr [esp + 0x28]
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 4]
            fxch st(4)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fmul dword ptr [esp + 4]
            faddp st(2), st(0)
            fxch st(2)
            fadd dword ptr [esp + 0x2c]
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 8]
            fxch st(3)
            fmul dword ptr [esp + 8]
            faddp st(2), st(0)
            fxch st(3)
            fmul dword ptr [esp + 4]
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 8]
            faddp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fcom dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            jne L00429b9b
            fcomp dword ptr [gFLOAT_0058996c]
            fnstsw ax
            test ah, 0x41
            je L00429b9d
            mov eax, 1
            add esp, 0x30
            ret 8
    L00429b95:
            fstp st(0)
            fstp st(0)
            fstp st(0)
    L00429b9b:
            fstp st(0)
    L00429b9d:
            xor eax, eax
            add esp, 0x30
            ret 8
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
