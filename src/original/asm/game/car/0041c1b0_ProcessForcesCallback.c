/* Original assembly of ProcessForcesCallback. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041c1b0
int C2_NAKED C2_HOOK_FASTCALL ProcessForcesCallback(tCollision_contact* pContacts, float* pImpulses, int pCount) {
    __asm {
            sub esp, 0x1a0
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x1b4]
            xor ebp, ebp
            mov ebx, edx
            mov esi, ecx
            cmp edi, ebp
            mov dword ptr [esp + 0xb0], ebx
            mov dword ptr [esp + 0xcc], esi
            mov dword ptr [esp + 0x14], 0xbf800000
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x40], ebp
            jle L0041cb63
            lea eax, [esp + 0x160]
            mov dword ptr [esp + 0x94], ebx
            mov dword ptr [esp + 0x44], eax
            add esi, 0xc
    L0041c202:
            _emit 0xd9
        _emit 0x03
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041cb2a
            mov eax, dword ptr [esi - 4]
            test eax, eax
            jne L0041c87c
            mov edx, dword ptr [esi]
            test edx, edx
            je L0041c87c
            mov eax, dword ptr [edx]
            test eax, eax
            je L0041c24e
            mov ebp, dword ptr [eax + 4]
            test ebp, ebp
            je L0041c24e
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L0041c24e
            cmp byte ptr [ebp + 5], 0x7c
            je L0041c285
    L0041c24e:
            mov eax, dword ptr [edx + 0x48]
            test eax, eax
            je L0041c87c
            mov ebp, dword ptr [eax + 0x14]
            test ebp, ebp
            je L0041c87c
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            cmp ecx, 0xb
            jne L0041c27b
            cmp byte ptr [ebp + 5], 0x7c
            je L0041c285
    L0041c27b:
            cmp byte ptr [ebp + 1], 0xa3
            jne L0041c87c
    L0041c285:
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov eax, dword ptr [esi + 0x50]
            test eax, eax
            fstp dword ptr [esp + 0xd0]
            mov eax, dword ptr [esi - 8]
            fstp dword ptr [esp + 0xd4]
            _emit 0xd8
        _emit 0x0b
            fstp dword ptr [esp + 0xd8]
            fld dword ptr [eax + 0x14]
            fadd dword ptr [esi + 8]
            fstp dword ptr [esp + 0x78]
            fld dword ptr [eax + 0x18]
            fadd dword ptr [esi + 0xc]
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [esi + 0x10]
            fstp dword ptr [esp + 0x80]
            jne L0041dd9e
            mov ecx, dword ptr [esi + 0x14]
            mov eax, dword ptr [esi + 0x18]
            mov dword ptr [esp + 0x84], ecx
            mov ecx, dword ptr [esi + 0x1c]
            mov dword ptr [esp + 0x88], eax
            mov dword ptr [esp + 0x8c], ecx
            fld dword ptr [edx + 0x44]
            lea edi, [edx + 0x34]
            lea ebp, [edx + 0x1c]
            lea ebx, [edx + 0x10]
            push ecx
            add edx, 4
            lea ecx, [esp + 0x88]
            mov dword ptr [esp + 0x1c], edx
            mov edx, edi
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call DistanceFromFaceND
            fld st(0)
            fabs
            fcomp qword ptr [gDouble_00589638]
            fnstsw ax
            test ah, 0x41
            je L0041c548
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fxch st(4)
            fchs
            fxch st(2)
            fabs
            fxch st(3)
            fabs
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(3)
            fxch st(4)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x20]
            fxch st(4)
            fxch st(1)
            fxch st(2)
            fcompp
            xor edx, edx
            xor ecx, ecx
            fadd dword ptr [esp + 0x84]
            fxch st(1)
            fadd dword ptr [esp + 0x88]
            fxch st(2)
            fadd dword ptr [esp + 0x8c]
            fxch st(1)
            fstp dword ptr [esp + 0xf4]
            fxch st(1)
            fstp dword ptr [esp + 0xf8]
            fnstsw ax
            fstp dword ptr [esp + 0xfc]
            test ah, 1
            je L0041c3bf
            mov ecx, 1
    L0041c3bf:
            fld dword ptr [edi + ecx*4]
            fld dword ptr [edi + 8]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x10]
            fcompp
            fnstsw ax
            test ah, 1
            je L0041c3dd
            mov ecx, 2
    L0041c3dd:
            sub ecx, edx
            je L0041c3fb
            dec ecx
            je L0041c3f5
            dec ecx
            jne L0041c40b
            mov dword ptr [esp + 0x5c], edx
            mov dword ptr [esp + 0x58], 1
            jmp L0041c40b
    L0041c3f5:
            mov dword ptr [esp + 0x5c], edx
            jmp L0041c403
    L0041c3fb:
            mov dword ptr [esp + 0x5c], 1
    L0041c403:
            mov dword ptr [esp + 0x58], 2
    L0041c40b:
            mov edx, dword ptr [esp + 0x5c]
            mov eax, dword ptr [esp + 0x58]
            lea ecx, [edx*4]
            lea edx, [eax*4]
            mov eax, dword ptr [esp + 0x18]
            fld dword ptr [ecx + ebx]
            fld dword ptr [ecx + eax]
            fstp dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [edx + eax]
            fld dword ptr [edx + ebx]
            fxch st(2)
            fst dword ptr [esp + 0x48]
            fld dword ptr [ecx + ebp]
            fld dword ptr [edx + ebp]
            fld dword ptr [esp + ecx + 0xf4]
            fxch st(4)
            fstp dword ptr [esp + 0x30]
            fxch st(4)
            fsub dword ptr [esp + 0x30]
            fxch st(4)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fstp dword ptr [esp + 0x90]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            fld dword ptr [esp + edx + 0xf4]
            fxch st(2)
            fabs
            fcomp qword ptr [gDouble_00589810]
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fnstsw ax
            fstp dword ptr [esp + 0x30]
            test ah, 0x41
            je L0041c4c0
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x18]
            fld st(0)
            fmul dword ptr [esp + 0x10]
            fsubr dword ptr [esp + 0x30]
            fdiv dword ptr [esp + 0x90]
            jmp L0041c513
    L0041c4c0:
            fld dword ptr [esp + 0x90]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x20]
            fxch st(3)
            fmul dword ptr [esp + 0x48]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x90]
            fld st(1)
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            fsubp st(2), st(0)
            fxch st(1)
            test ah, 0x40
            jne L0041c546
            fdivrp st(1), st(0)
            fld st(0)
            fmul dword ptr [esp + 0x18]
            fsubr dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x48]
    L0041c513:
            fcom qword ptr [gDouble_00589818]
            fnstsw ax
            test ah, 1
            jne L0041c546
            fld st(1)
            fcomp qword ptr [gDouble_00589818]
            fnstsw ax
            test ah, 1
            jne L0041c546
            fadd st(0), st(1)
            fcomp qword ptr [gDouble_00589820]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0041c727
            jmp L0041c54a
    L0041c546:
            fstp st(0)
    L0041c548:
            fstp st(0)
    L0041c54a:
            fld dword ptr [esp + 0x88]
            mov ecx, dword ptr [esi]
            fld dword ptr [esp + 0x84]
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 8]
            fld dword ptr [esp + 0x84]
            fld dword ptr [esp + 0x88]
            fld dword ptr [esp + 0x8c]
            fxch st(2)
            fsub dword ptr [ecx + 0x10]
            fxch st(1)
            fsub dword ptr [ecx + 0x14]
            fxch st(2)
            fsub dword ptr [ecx + 0xc]
            fld dword ptr [esp + 0x8c]
            fxch st(5)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x90]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fxch st(4)
            fsub dword ptr [ecx + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x84]
            fxch st(4)
            fmul dword ptr [esp + 0x90]
            faddp st(5), st(0)
            fld st(1)
            fmul st(0), st(2)
            fxch st(5)
            fstp st(2)
            fld st(1)
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x88]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(4)
            fsub dword ptr [ecx + 0x1c]
            fxch st(4)
            fsub dword ptr [ecx + 0x20]
            fxch st(5)
            faddp st(1), st(0)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fxch st(4)
            fst dword ptr [esp + 0x18]
            fxch st(4)
            fmul dword ptr [esp + 0x10]
            fxch st(4)
            fmul dword ptr [esp + 0x18]
            fxch st(3)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fcomp dword ptr [esp + 0x18]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 0x8c]
            fsub dword ptr [ecx + 0x24]
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fnstsw ax
            faddp st(2), st(0)
            fxch st(1)
            test ah, 1
            fstp dword ptr [esp + 0x10]
            je L0041c666
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0041c666
            fstp st(0)
            xor eax, eax
            mov edx, 1
            mov edi, 2
            jmp L0041c69e
    L0041c666:
            fld dword ptr [esp + 0x18]
            fcomp st(1)
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L0041c692
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 1
            je L0041c692
            mov eax, 1
            xor edx, edx
            mov edi, 2
            jmp L0041c69e
    L0041c692:
            mov eax, 2
            mov edx, 1
            xor edi, edi
    L0041c69e:
            lea ebx, [eax + eax*2]
            inc eax
            lea ebp, [ecx + ebx*4]
            lea ebx, [edi + edi*2]
            lea eax, [eax + eax*2]
            inc edi
            fld dword ptr [ebp + 4]
            fmul qword ptr [gDouble_00589828]
            lea ebx, [ecx + ebx*4]
            mov dword ptr [esp + 0x10], ebx
            lea ebx, [edx + edx*2]
            inc edx
            fld dword ptr [ecx + ebx*4 + 4]
            lea ebx, [ecx + ebx*4]
            lea edx, [edx + edx*2]
            mov dword ptr [esp + 0x18], ebx
            mov ebx, dword ptr [esp + 0x10]
            fadd dword ptr [ebx + 4]
            fmul qword ptr [gDouble_00589740]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x84]
            fld dword ptr [ebp + 8]
            fmul qword ptr [gDouble_00589828]
            fld dword ptr [ebx + 8]
            mov ebx, dword ptr [esp + 0x18]
            fadd dword ptr [ebx + 8]
            fmul qword ptr [gDouble_00589740]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x88]
            fld dword ptr [ecx + eax*4]
            fmul qword ptr [gDouble_00589828]
            lea eax, [edi + edi*2]
            fld dword ptr [ecx + eax*4]
            fadd dword ptr [ecx + edx*4]
            fmul qword ptr [gDouble_00589740]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x8c]
    L0041c727:
            mov ebx, dword ptr [esp + 0x94]
    L0041c72e:
            mov eax, dword ptr [esi - 8]
            lea edx, [esp + 0x98]
            fld dword ptr [eax + 0x7c]
            fld dword ptr [eax + 0x78]
            fmul dword ptr [esp + 0x80]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            lea ecx, [eax + 0x8c]
            fsubp st(1), st(0)
            push ecx
            lea ecx, [esp + 0xec]
            push edx
            push ecx
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [eax + 0x74]
            fld dword ptr [eax + 0x7c]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul dword ptr [esp + 0x8c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [eax + 0x78]
            fld dword ptr [eax + 0x74]
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            fmul dword ptr [esp + 0x84]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xac]
            fld dword ptr [eax + 0x1a8]
            fadd dword ptr [esp + 0xa4]
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [eax + 0x1ac]
            fadd dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [eax + 0x1b0]
            fadd dword ptr [esp + 0xac]
            fstp dword ptr [esp + 0xac]
            call BrMatrix34ApplyV
            mov edx, dword ptr [esi - 8]
            add esp, 0xc
            add edx, 0x8c
            lea eax, [esp + 0xd0]
            push edx
            lea ecx, [esp + 0xe0]
            push eax
            push ecx
            call BrMatrix34ApplyV
            mov eax, dword ptr [ebx]
            add esp, 0xc
            mov edx, dword ptr [esi]
            mov ecx, dword ptr [esi - 8]
            lea edi, [esp + 0xdc]
            push 0
            push 1
            lea ebp, [esp + 0xf0]
            push edi
            lea edi, [esp + 0x90]
            push ebp
            push edi
            push eax
            call SmashEnvironment
            fcom dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041c855
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            je L0041c855
            fstp dword ptr [esp + 0x14]
            jmp L0041c857
    L0041c855:
            fstp st(0)
    L0041c857:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041cb2a
            cmp dword ptr [esp + 0x1c], 0x14
            jge L0041cb2a
            jmp L0041cb10
    L0041c87c:
            mov eax, dword ptr [esi - 4]
            test eax, eax
            je L0041cb2a
            mov ecx, dword ptr [esi - 8]
            xor edi, edi
            mov eax, dword ptr [ecx]
            test eax, eax
            je L0041c8f5
            mov eax, dword ptr [eax + 0x14]
            test eax, eax
            je L0041c8f5
            cmp byte ptr [eax], 0x26
            jne L0041c8f5
            movsx edx, byte ptr [eax + 1]
            movsx eax, byte ptr [eax + 2]
            lea edx, [edx + edx*4]
            lea edx, [eax + edx*2]
            mov eax, dword ptr [edx*4 + gSmashable_triggers_by_identifier]
            test eax, eax
            je L0041c8f5
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x20]
            fld dword ptr [esi + 0x24]
            fld dword ptr [esi + 0x28]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov edi, ecx
            fstp dword ptr [esp + 0xd0]
            fstp dword ptr [esp + 0xd4]
            _emit 0xd8
        _emit 0x0b
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fxch st(2)
            fstp dword ptr [esp + 0xd8]
            fadd dword ptr [edi + 0x14]
            fld dword ptr [esi + 0x10]
            jmp L0041c95f
    L0041c8f5:
            mov edx, dword ptr [esi - 4]
            mov eax, dword ptr [edx]
            test eax, eax
            je L0041c978
            mov eax, dword ptr [eax + 0x14]
            test eax, eax
            je L0041c978
            cmp byte ptr [eax], 0x26
            jne L0041c978
            movsx ecx, byte ptr [eax + 1]
            movsx eax, byte ptr [eax + 2]
            lea ecx, [ecx + ecx*4]
            lea ecx, [eax + ecx*2]
            mov eax, dword ptr [ecx*4 + gSmashable_triggers_by_identifier]
            test eax, eax
            je L0041c978
            _emit 0xd9
        _emit 0x03
            _emit 0xd9
        _emit 0x03
            fld dword ptr [esi + 0x2c]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(4)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov edi, edx
            fstp dword ptr [esp + 0xd0]
            fstp dword ptr [esp + 0xd4]
            _emit 0xd8
        _emit 0x0b
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fstp dword ptr [esp + 0xd8]
            fadd dword ptr [edi + 0x14]
            fld dword ptr [esi + 0x1c]
    L0041c95f:
            fxch st(1)
            fstp dword ptr [esp + 0x78]
            fxch st(1)
            fadd dword ptr [edi + 0x18]
            fstp dword ptr [esp + 0x7c]
            fadd dword ptr [edi + 0x1c]
            fstp dword ptr [esp + 0x80]
    L0041c978:
            test edi, edi
            je L0041cb2a
            fld dword ptr [edi + 0x7c]
            fld dword ptr [edi + 0x78]
            fmul dword ptr [esp + 0x80]
            fxch st(1)
            fmul dword ptr [esp + 0x7c]
            lea ebp, [edi + 0x8c]
            lea edx, [esp + 0x98]
            fsubp st(1), st(0)
            push ebp
            lea eax, [esp + 0xec]
            push edx
            push eax
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [edi + 0x74]
            fld dword ptr [edi + 0x7c]
            fmul dword ptr [esp + 0x84]
            fxch st(1)
            fmul dword ptr [esp + 0x8c]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [edi + 0x78]
            fld dword ptr [edi + 0x74]
            fmul dword ptr [esp + 0x88]
            fxch st(1)
            fmul dword ptr [esp + 0x84]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0xac]
            fld dword ptr [edi + 0x1a8]
            fadd dword ptr [esp + 0xa4]
            fstp dword ptr [esp + 0xa4]
            fld dword ptr [edi + 0x1ac]
            fadd dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0xa8]
            fld dword ptr [edi + 0x1b0]
            fadd dword ptr [esp + 0xac]
            fstp dword ptr [esp + 0xac]
            call BrMatrix34ApplyV
            add esp, 0xc
            lea ecx, [esp + 0xd0]
            lea edx, [esp + 0xdc]
            push ebp
            push ecx
            push edx
            call BrMatrix34ApplyV
            add esp, 0xc
            lea eax, [esp + 0x78]
            lea ecx, [esp + 0x84]
            push ebp
            push eax
            push ecx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0xe8]
            fld dword ptr [esp + 0xec]
            fld dword ptr [esp + 0xf0]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fstp dword ptr [esp + 0xe8]
            add esp, 0xc
            lea edx, [esp + 0xdc]
            push 0
            push 0
            fxch st(1)
            fstp dword ptr [esp + 0xe8]
            lea eax, [esp + 0xf0]
            push edx
            mov edx, dword ptr [ebx]
            lea ecx, [esp + 0x90]
            fstp dword ptr [esp + 0xf0]
            push eax
            push ecx
            push edx
            mov edx, dword ptr [edi]
            mov ecx, edi
            call BashObject
            fcom dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041caf6
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            je L0041caf6
            fstp dword ptr [esp + 0x14]
            jmp L0041caf8
    L0041caf6:
            fstp st(0)
    L0041caf8:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589668]
            fnstsw ax
            test ah, 0x40
            jne L0041cb2a
            cmp dword ptr [esp + 0x1c], 0x14
            jge L0041cb2a
    L0041cb10:
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x1c]
            mov dword ptr [eax], ecx
            inc edx
            add eax, 4
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x44], eax
    L0041cb2a:
            mov eax, dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x1b4]
            inc eax
            add esi, 0x60
            add ebx, 4
            cmp eax, ecx
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x94], ebx
            jl L0041c202
            mov ebp, dword ptr [esp + 0x1c]
            mov ebx, dword ptr [esp + 0xb0]
            mov esi, dword ptr [esp + 0xcc]
            mov edi, ecx
    L0041cb63:
            mov ecx, 1
            call FlushSmashQueue
            test ebp, ebp
            je L0041cb98
            mov edx, dword ptr [esp + 0x14]
            lea eax, [esp + 0x160]
            push edx
            push ebp
            push eax
            push edi
            mov edx, ebx
            mov ecx, esi
            call ScaleCollisionImpulses
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1a0
            ret 4
    L0041cb98:
            push edi
            mov edx, ebx
            mov ecx, esi
            call TrySplitCarOnVerticalForce
            test eax, eax
            jne L0041dd8f
            push edi
            mov edx, ebx
            mov ecx, esi
            call FullyDetachSnappedBits
            test eax, eax
            jne L0041dd8f
            test edi, edi
            jle L0041cbdc
            mov ecx, dword ptr [esp + 0x1b4]
            lea edi, [esp + 0x160]
            mov edx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, edx
            and ecx, 3
            rep stosb
    L0041cbdc:
            mov eax, dword ptr [esp + 0x1b4]
            xor edi, edi
            test eax, eax
            mov dword ptr [esp + 0x20], edi
            jle L0041dd8f
    L0041cbf1:
            mov al, byte ptr [esp + edi + 0x160]
            test al, al
            jne L0041dd7b
            mov edx, dword ptr [esp + 0xb0]
            mov ecx, dword ptr [esp + 0xcc]
            lea eax, [edi + edi*2]
            mov dword ptr [esp + 0x94], 0
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            shl eax, 5
            fld dword ptr [eax + ecx + 0x14]
            fxch st(4)
            fmulp st(4), st(0)
            fxch st(3)
            lea esi, [eax + ecx]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esi + 0x18]
            fxch st(2)
            fmulp st(2), st(0)
            fld dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fld dword ptr [esi + 0x2c]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [esi + 8]
            test ecx, ecx
            fstp dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x60]
            fld dword ptr [esi + 0x30]
            fld dword ptr [esi + 0x34]
            fxch st(1)
            fmul dword ptr [edx + edi*4]
            fxch st(1)
            fmul dword ptr [edx + edi*4]
            fld dword ptr [esi + 0x14]
            fxch st(2)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
            fadd dword ptr [eax + 0x14]
            fld dword ptr [esi + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x100]
            fadd dword ptr [eax + 0x18]
            fstp dword ptr [esp + 0x104]
            fld dword ptr [eax + 0x1c]
            fadd dword ptr [esi + 0x1c]
            fstp dword ptr [esp + 0x108]
            je L0041cd3e
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [edx + edi*4]
            fld dword ptr [esi + 0x38]
            fld dword ptr [esi + 0x3c]
            fld dword ptr [esi + 0x20]
            fxch st(5)
            fmulp st(5), st(0)
            fxch st(4)
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [esi + 0x24]
            fxch st(3)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 0x50]
            fld dword ptr [esi + 0x40]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(4)
            fchs
            fxch st(2)
            fstp dword ptr [esp + 0x54]
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fstp dword ptr [esp + 0xa4]
            fxch st(2)
            fstp dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0xac]
            fstp st(0)
            fld dword ptr [ecx + 0x14]
            fadd dword ptr [esi + 0x20]
            fstp dword ptr [esp + 0x130]
            fld dword ptr [ecx + 0x18]
            fadd dword ptr [esi + 0x24]
            fstp dword ptr [esp + 0x134]
            fld dword ptr [ecx + 0x1c]
            fadd dword ptr [esi + 0x28]
            fstp dword ptr [esp + 0x138]
    L0041cd3e:
            fld dword ptr [edx + edi*4]
            mov eax, dword ptr [esp + 0x1b4]
            mov byte ptr [esp + edi + 0x160], 1
            fstp dword ptr [esp + 0x14]
            inc edi
            mov dword ptr [esp + 0x1c], 1
            cmp edi, eax
            mov dword ptr [esp + 0x30], edi
            jge L0041d234
            lea eax, [esp + 0x140]
            lea edx, [esp + 0x144]
            mov dword ptr [esp + 0x44], eax
            lea eax, [esp + 0x110]
            lea ecx, [esp + 0x13c]
            mov dword ptr [esp + 0x48], edx
            mov dword ptr [esp + 0x58], eax
            mov dword ptr [esp + 0x40], ecx
            mov ecx, dword ptr [esp + 0xb0]
            lea edx, [esp + 0x114]
            mov eax, edi
            mov dword ptr [esp + 0x5c], edx
            lea ebx, [esp + 0x10c]
            lea edx, [eax + eax*2]
            lea ebp, [ecx + eax*4]
            mov eax, dword ptr [esp + 0xcc]
            shl edx, 5
            lea ecx, [edx + eax + 0x3c]
    L0041cdc4:
            cmp dword ptr [esp + 0x1c], 4
            je L0041d234
            mov edx, dword ptr [esp + 0x30]
            mov al, byte ptr [esp + edx + 0x160]
            test al, al
            jne L0041d216
            mov edx, dword ptr [ecx - 0x38]
            mov eax, dword ptr [esi + 4]
            cmp edx, eax
            jne L0041d00c
            mov edi, dword ptr [ecx - 0x34]
            mov eax, dword ptr [esi + 8]
            cmp edi, eax
            jne L0041d00c
            fld dword ptr [esi + 0x2c]
            fld dword ptr [ecx - 0x10]
            fld dword ptr [ecx - 0xc]
            fld dword ptr [esi + 0x34]
            fld dword ptr [ecx - 8]
            fxch st(4)
            fmulp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esi + 0x30]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589830]
            fnstsw ax
            test ah, 0x41
            jne L0041d00c
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041cec4
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x10]
            fld dword ptr [ecx - 0xc]
            fld dword ptr [ecx - 8]
            fld dword ptr [ecx - 0x28]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [ecx - 0x24]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [ecx - 0x20]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fadd dword ptr [esp + 0x3c]
            fstp dword ptr [esp + 0x3c]
            fxch st(5)
            fmulp st(2), st(0)
            fxch st(3)
            fmulp st(3), st(0)
            fst dword ptr [esp + 0x6c]
            fadd dword ptr [esp + 0x60]
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fadd dword ptr [esp + 0x64]
            fxch st(2)
            fstp dword ptr [esp + 0x60]
            fmulp st(2), st(0)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fst dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0x68]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0x68]
    L0041cec4:
            fld dword ptr [edx + 0x14]
            fadd dword ptr [ecx - 0x28]
            mov eax, dword ptr [esp + 0x58]
            test edi, edi
            _emit 0xd9
        _emit 0x1b
            fld dword ptr [edx + 0x18]
            fadd dword ptr [ecx - 0x24]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [edx + 0x1c]
            fadd dword ptr [ecx - 0x20]
            mov edx, dword ptr [esp + 0x5c]
            _emit 0xd9
        _emit 0x1a
            je L0041cfb9
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041cf95
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 4]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x1c]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [ecx - 0x18]
            fxch st(1)
            fmulp st(1), st(0)
            fadd dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [ecx - 0x14]
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(4)
            fchs
            fxch st(4)
            fadd dword ptr [esp + 0x54]
            fxch st(3)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(2)
            fst dword ptr [esp + 0x6c]
            fadd dword ptr [esp + 0xa4]
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fadd dword ptr [esp + 0xa8]
            fxch st(3)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0xa4]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0x74]
            fstp st(0)
            fld dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0xac]
            fstp dword ptr [esp + 0xac]
    L0041cf95:
            fld dword ptr [edi + 0x14]
            fadd dword ptr [ecx - 0x1c]
            mov eax, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x44]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [edi + 0x18]
            fadd dword ptr [ecx - 0x18]
            mov eax, dword ptr [esp + 0x48]
            _emit 0xd9
        _emit 0x1a
            fld dword ptr [edi + 0x1c]
            fadd dword ptr [ecx - 0x14]
            _emit 0xd9
        _emit 0x18
    L0041cfb9:
            mov eax, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x58]
            mov edi, dword ptr [esp + 0x5c]
            inc eax
            mov dword ptr [esp + 0x1c], eax
            mov eax, 0xc
            add edx, eax
            add edi, eax
            mov dword ptr [esp + 0x58], edx
            mov edx, dword ptr [esp + 0x40]
            add edx, eax
            mov dword ptr [esp + 0x5c], edi
            mov edi, dword ptr [esp + 0x44]
            mov dword ptr [esp + 0x40], edx
            mov edx, dword ptr [esp + 0x48]
            add ebx, eax
            add edi, eax
            add edx, eax
            mov dword ptr [esp + 0x48], edx
            mov edx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x44], edi
            mov byte ptr [esp + edx + 0x160], 1
            jmp L0041d216
    L0041d00c:
            mov edi, dword ptr [ecx - 0x34]
            mov eax, dword ptr [esi + 4]
            cmp edi, eax
            jne L0041d216
            cmp edx, dword ptr [esi + 8]
            jne L0041d216
            fld dword ptr [esi + 0x34]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx - 4]
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(2), st(0)
            fmul dword ptr [esi + 0x2c]
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esi + 0x30]
            faddp st(1), st(0)
            fcomp dword ptr [gFloat_00589834]
            fnstsw ax
            test ah, 1
            je L0041d216
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041d191
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x1c]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fadd dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0x18]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x38]
            fld dword ptr [ecx - 0x14]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(2)
            fchs
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fld dword ptr [ecx - 4]
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            _emit 0xd9
        _emit 0x01
            fmul st(0), st(2)
            fxch st(1)
            fadd dword ptr [esp + 0x60]
            fxch st(1)
            fadd dword ptr [esp + 0x64]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fstp dword ptr [esp + 0x60]
            fld dword ptr [ecx - 0x28]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fld dword ptr [ecx - 0x24]
            fxch st(2)
            fmul st(0), st(3)
            fadd dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0x68]
            fld dword ptr [ecx - 0x20]
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(4)
            fxch st(2)
            fxch st(3)
            fxch st(1)
            fxch st(3)
            fadd dword ptr [esp + 0x4c]
            fxch st(3)
            fadd dword ptr [esp + 0x50]
            fxch st(3)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fmulp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fld dword ptr [ecx - 0x10]
            fxch st(2)
            fadd dword ptr [esp + 0x54]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fmulp st(3), st(0)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x6c]
            fstp st(0)
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            fld dword ptr [ecx - 0xc]
            fld dword ptr [ecx - 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x6c]
            fadd dword ptr [esp + 0xa4]
            fxch st(1)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fxch st(2)
            fst dword ptr [esp + 0x70]
            fadd dword ptr [esp + 0xa8]
            fxch st(3)
            fst dword ptr [esp + 0x74]
            fadd dword ptr [esp + 0xac]
            fxch st(1)
            fstp dword ptr [esp + 0xa4]
            fxch st(2)
            fstp dword ptr [esp + 0xa8]
            fstp dword ptr [esp + 0x14]
            fstp dword ptr [esp + 0xac]
    L0041d191:
            fld dword ptr [edi + 0x14]
            fadd dword ptr [ecx - 0x1c]
            mov eax, dword ptr [esp + 0x1c]
            add ebx, 0xc
            inc eax
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x30]
            fstp dword ptr [ebx - 0xc]
            fld dword ptr [edi + 0x18]
            fadd dword ptr [ecx - 0x18]
            mov byte ptr [esp + eax + 0x160], 1
            mov eax, dword ptr [esp + 0x58]
            add eax, 0xc
            mov dword ptr [esp + 0x58], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edi + 0x1c]
            fadd dword ptr [ecx - 0x14]
            mov eax, dword ptr [esp + 0x5c]
            add eax, 0xc
            mov dword ptr [esp + 0x5c], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edx + 0x14]
            fadd dword ptr [ecx - 0x28]
            mov eax, dword ptr [esp + 0x40]
            add eax, 0xc
            mov dword ptr [esp + 0x40], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edx + 0x18]
            fadd dword ptr [ecx - 0x24]
            mov eax, dword ptr [esp + 0x44]
            add eax, 0xc
            mov dword ptr [esp + 0x44], eax
            fstp dword ptr [eax - 0xc]
            fld dword ptr [edx + 0x1c]
            fadd dword ptr [ecx - 0x20]
            mov eax, dword ptr [esp + 0x48]
            add eax, 0xc
            mov dword ptr [esp + 0x48], eax
            fstp dword ptr [eax - 0xc]
    L0041d216:
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x1b4]
            inc eax
            add ebp, 4
            add ecx, 0x60
            cmp eax, edx
            mov dword ptr [esp + 0x30], eax
            jl L0041cdc4
    L0041d234:
            fld dword ptr [esp + 0x34]
            fdiv dword ptr [esp + 0x14]
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [esi + 8]
            test edx, edx
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x38]
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fdiv dword ptr [esp + 0x14]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            fadd dword ptr [eax + 0x14]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x34]
            fadd dword ptr [eax + 0x18]
            fstp dword ptr [esp + 0x38]
            fadd dword ptr [eax + 0x1c]
            fstp dword ptr [esp + 0x3c]
            je L0041d2d8
            fld dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x50]
            fld dword ptr [esp + 0x54]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fdiv dword ptr [esp + 0x14]
            fxch st(2)
            fdiv dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x54]
            fld dword ptr [edx + 0x14]
            fadd dword ptr [esp + 0x4c]
            fstp dword ptr [esp + 0x4c]
            fld dword ptr [edx + 0x18]
            fadd dword ptr [esp + 0x50]
            fstp dword ptr [esp + 0x50]
            fld dword ptr [edx + 0x1c]
            fadd dword ptr [esp + 0x54]
            fstp dword ptr [esp + 0x54]
    L0041d2d8:
            mov edi, dword ptr [esp + 0x14]
            test eax, eax
            je L0041d316
            mov ecx, dword ptr [eax + 0x23c]
            test ecx, ecx
            je L0041d316
            cmp byte ptr [eax + 0x238], 1
            jne L0041d316
            cmp dword ptr [ecx + 0xc], 8
            jne L0041d316
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041d356
            lea edx, [esp + 0x60]
            push edi
            push edx
            lea edx, [esp + 0x3c]
            jmp L0041d351
    L0041d316:
            test edx, edx
            je L0041d356
            mov ecx, dword ptr [edx + 0x23c]
            test ecx, ecx
            je L0041d356
            cmp byte ptr [edx + 0x238], 1
            jne L0041d356
            cmp dword ptr [ecx + 0xc], 8
            jne L0041d356
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041d356
            lea eax, [esp + 0xa4]
            push edi
            push eax
            lea edx, [esp + 0x54]
    L0041d351:
            call FUN_0045c910
    L0041d356:
            mov edx, dword ptr [esi + 4]
            test edx, edx
            je L0041d8da
            mov ecx, dword ptr [edx + 0x23c]
            test ecx, ecx
            je L0041d8da
            cmp byte ptr [edx + 0x238], 1
            jne L0041d8da
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589808]
            fnstsw ax
            test ah, 0x41
            jne L0041d8da
            mov edi, dword ptr [esi + 8]
            test edi, edi
            je L0041d58f
            mov eax, dword ptr [edi + 0x23c]
            test eax, eax
            je L0041d58f
            cmp byte ptr [edi + 0x238], 1
            jne L0041d58f
            mov edx, dword ptr [edx]
            mov edi, dword ptr [esp + 0x1c]
            push edx
            lea edx, [esp + 0x104]
            push edx
            push edi
            push eax
            lea eax, [esp + 0x70]
            push eax
            lea edx, [esp + 0x48]
            call FUN_0041deb0
            mov eax, dword ptr [esi + 8]
            lea edx, [esp + 0x130]
            mov ecx, dword ptr [eax]
            push ecx
            mov ecx, dword ptr [esi + 4]
            push edx
            push edi
            mov edx, dword ptr [ecx + 0x23c]
            lea ecx, [esp + 0xb0]
            push edx
            push ecx
            mov ecx, dword ptr [eax + 0x23c]
            lea edx, [esp + 0x60]
            call FUN_0041deb0
            mov edx, dword ptr [esi + 8]
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [edx + 0x23c]
            mov ecx, dword ptr [eax + 0x23c]
            call CrashEarnings
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 0x68]
            fld dword ptr [ecx + 0x6c]
            fld dword ptr [ecx + 0x70]
            fld st(2)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fcomp qword ptr [gDouble_00589838]
            fstp st(0)
            fnstsw ax
            fstp st(0)
            test ah, 0x41
            fstp st(0)
            je L0041d491
            mov eax, dword ptr [esi + 8]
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
            fcomp qword ptr [gDouble_00589838]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0041d8da
    L0041d491:
            mov eax, dword ptr [esi + 8]
            add ecx, 0x8c
            push ecx
            lea ecx, [esp + 0x64]
            fld dword ptr [eax + 0x68]
            fadd st(0), st(0)
            lea edx, [esp + 0x28]
            push ecx
            push edx
            fstp dword ptr [esp + 0xc0]
            fld dword ptr [eax + 0x6c]
            fadd st(0), st(0)
            fstp dword ptr [esp + 0xc4]
            fld dword ptr [eax + 0x70]
            fadd st(0), st(0)
            fld dword ptr [esp + 0xc0]
            fmul dword ptr [gFloat_00589650]
            fstp dword ptr [esp + 0xc0]
            fld dword ptr [esp + 0xc4]
            fmul dword ptr [gFloat_00589650]
            fstp dword ptr [esp + 0xc4]
            fmul dword ptr [gFloat_00589650]
            fstp dword ptr [esp + 0xc8]
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            mov eax, dword ptr [esi + 8]
            mov edx, dword ptr [esi + 4]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x38]
            mov ecx, dword ptr [eax + 0x23c]
            mov eax, dword ptr [edx + 0x23c]
            add esp, 0xc
            lea edx, [esp + 0xb4]
            mov ebp, 1
            push ecx
            lea ecx, [esp + 0x28]
            push eax
            push ecx
            lea ecx, [esp + 0xcc]
            call CreateSparkShower
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x24]
            push 0
            call CrashNoise
            jmp L0041d8e1
    L0041d58f:
            mov edx, dword ptr [edx]
            lea eax, [esp + 0x100]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            push edx
            lea eax, [esp + 0x6c]
            push 0
            push eax
            lea edx, [esp + 0x48]
            call FUN_0041deb0
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L0041d8da
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            je L0041d8da
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 0x6c]
            fcomp dword ptr [gFloat_00589840]
            fnstsw ax
            test ah, 1
            je L0041d600
            fld dword ptr [esp + 0x60]
            fld dword ptr [esp + 0x64]
            fld dword ptr [esp + 0x68]
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fadd st(0), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x60]
            fxch st(1)
            fstp dword ptr [esp + 0x64]
            fstp dword ptr [esp + 0x68]
    L0041d600:
            mov ecx, dword ptr [ecx + 0x23c]
            xor edx, edx
            call CrashEarnings
            mov ecx, dword ptr [esi + 4]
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
            fcomp qword ptr [gDouble_00589838]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0041d8da
            fld dword ptr [ecx + 0x7c]
            fld dword ptr [ecx + 0x78]
            fmul dword ptr [esp + 0x3c]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            lea edx, [ecx + 0x8c]
            lea eax, [esp + 0x6c]
            fsubp st(1), st(0)
            push edx
            lea edx, [esp + 0xb8]
            push eax
            push edx
            fstp dword ptr [esp + 0x78]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x7c]
            fmul dword ptr [esp + 0x40]
            fxch st(1)
            fmul dword ptr [esp + 0x48]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x74]
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [esp + 0x40]
            fsubp st(1), st(0)
            fstp dword ptr [esp + 0x80]
            fld dword ptr [ecx + 0x1a8]
            fadd dword ptr [esp + 0x78]
            fstp dword ptr [esp + 0x78]
            fld dword ptr [ecx + 0x1ac]
            fadd dword ptr [esp + 0x7c]
            fstp dword ptr [esp + 0x7c]
            fld dword ptr [ecx + 0x1b0]
            fadd dword ptr [esp + 0x80]
            fstp dword ptr [esp + 0x80]
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x60]
            push eax
            lea edx, [esp + 0x28]
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            add esp, 0xc
            mov eax, dword ptr [esi + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x2c]
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [ecx + 4]
            movsx edi, byte ptr [edx]
            sub edi, 0x2f
            js L0041d765
            cmp edi, 9
            jle L0041d767
    L0041d765:
            xor edi, edi
    L0041d767:
            mov ecx, dword ptr [esi + 4]
            lea ebx, [edi + edi*4]
            shl ebx, 3
            mov ebp, 1
            mov eax, dword ptr [ebx + gCurrent_race+0xf24]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [ecx + 0x23c]
            test eax, eax
            je L0041d78f
            cmp dword ptr [eax + 0xc], 5
            jg L0041d79b
    L0041d78f:
            test dword ptr [eax + 0x100], 0x200000
            je L0041d7b9
    L0041d79b:
            mov edx, dword ptr [esp + 0x18]
            push eax
            lea eax, [esp + 0x28]
            push edx
            push eax
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0xcc]
            call CreateSparks
    L0041d7b9:
            push edi
            lea edx, [esp + 0xc4]
            lea ecx, [esp + 0x28]
            call CrashNoise
            fld dword ptr [esp + 0xb8]
            fld dword ptr [esp + 0xb4]
            fmul dword ptr [esp + 0xb4]
            fld dword ptr [esp + 0xbc]
            fxch st(2)
            fmul dword ptr [esp + 0xb8]
            fxch st(2)
            fmul dword ptr [esp + 0xbc]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fsqrt
            fmul dword ptr [gFloat_005896d8]
            call _ftol
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gDouble_00589628]
            call _ftol
            mov ecx, dword ptr [ebx + gCurrent_race+0xf20]
            mov edi, eax
            cmp ecx, -1
            je L0041d8e1
            mov ecx, dword ptr [gINT_00679400]
            test ecx, ecx
            je L0041d844
            call DRS3SoundStillPlaying
            test eax, eax
            jne L0041d8bd
    L0041d844:
            cmp edi, 0x1e
            jle L0041d8bd
            push 0x10000
            mov edx, 0x14000
            mov ecx, 0xc000
            mov dword ptr [esp + 0xec], 0
            mov dword ptr [esp + 0xf0], 0
            mov dword ptr [esp + 0xf4], 0
            call IRandomBetween
            lea ecx, [esp + 0xec]
            lea edx, [esp + 0xc4]
            push eax
            push edi
            push 1
            push ecx
            push edx
            mov edx, 2
            xor ecx, ecx
            call IRandomBetween
            mov edx, dword ptr [eax*4 + gScrape_sound_id]
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
            mov dword ptr [gINT_00679400], eax
            mov dword ptr [gINT_00679404], edi
            jmp L0041d8e1
    L0041d8bd:
            cmp edi, dword ptr [gINT_00679404]
            jle L0041d8e1
            mov ecx, dword ptr [gINT_00679400]
            mov edx, edi
            call DRS3ChangeVolume
            mov dword ptr [gINT_00679404], edi
            jmp L0041d8e1
    L0041d8da:
            mov ebp, dword ptr [esp + 0x94]
    L0041d8e1:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_0058969c]
            fnstsw ax
            test ah, 0x41
            jne L0041d9fd
            mov ecx, dword ptr [esi + 4]
            test ecx, ecx
            je L0041d97b
            mov eax, dword ptr [ecx + 0x23c]
            test eax, eax
            je L0041d97b
            mov al, byte ptr [ecx + 0x238]
            cmp al, 2
            jb L0041d97b
            cmp al, 4
            ja L0041d97b
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L0041d934
            mov edx, dword ptr [eax + 0x23c]
            test edx, edx
            je L0041d934
            mov al, byte ptr [eax + 0x238]
            cmp al, 2
            jb L0041d934
            cmp al, 4
            jbe L0041d97b
    L0041d934:
            add ecx, 0x8c
            lea eax, [esp + 0x34]
            push ecx
            lea ecx, [esp + 0xc4]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edi, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0xbc]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            mov ecx, dword ptr [eax + edi*4]
            push edx
            mov edx, dword ptr [esi + 0xc]
            push ecx
            mov ecx, dword ptr [esi + 4]
            push edx
            mov edx, dword ptr [esi + 8]
            call FUN_004d2320
            jmp L0041da01
    L0041d97b:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L0041d9fd
            mov edx, dword ptr [eax + 0x23c]
            test edx, edx
            je L0041d9fd
            mov dl, byte ptr [eax + 0x238]
            cmp dl, 2
            jb L0041d9fd
            cmp dl, 4
            ja L0041d9fd
            test ecx, ecx
            je L0041d9ba
            mov edx, dword ptr [ecx + 0x23c]
            test edx, edx
            je L0041d9ba
            mov cl, byte ptr [ecx + 0x238]
            cmp cl, 2
            jb L0041d9ba
            cmp cl, 4
            jbe L0041d9fd
    L0041d9ba:
            add eax, 0x8c
            lea ecx, [esp + 0xc0]
            push eax
            lea eax, [esp + 0x50]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edi, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0xbc]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            mov ecx, dword ptr [eax + edi*4]
            push edx
            mov edx, dword ptr [esi + 0xc]
            push ecx
            mov ecx, dword ptr [esi + 8]
            push edx
            mov edx, dword ptr [esi + 4]
            call FUN_004d2320
            jmp L0041da01
    L0041d9fd:
            mov edi, dword ptr [esp + 0x20]
    L0041da01:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589844]
            fnstsw ax
            test ah, 0x41
            jne L0041db6c
            mov ecx, dword ptr [esi + 4]
            test ecx, ecx
            je L0041dabe
            cmp byte ptr [ecx + 0x238], 0x10
            jne L0041dabe
            lea eax, [esp + 0x60]
            lea edx, [esp + 0x100]
            push eax
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_0042d1e0
            mov eax, dword ptr [esi + 4]
            lea ecx, [esp + 0x60]
            add eax, 0x8c
            lea edx, [esp + 0x24]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 4]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x34]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x38]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x24]
            mov ebp, 1
            push 0
            call CrashNoise
    L0041dabe:
            mov ecx, dword ptr [esi + 8]
            test ecx, ecx
            je L0041db6c
            cmp byte ptr [ecx + 0x238], 0x10
            jne L0041db6c
            lea eax, [esp + 0xa4]
            lea edx, [esp + 0x130]
            push eax
            push edx
            mov edx, dword ptr [esp + 0x24]
            call FUN_0042d1e0
            mov eax, dword ptr [esi + 8]
            lea ecx, [esp + 0xa4]
            add eax, 0x8c
            lea edx, [esp + 0x24]
            push eax
            push ecx
            push edx
            call BrMatrix34ApplyV
            mov eax, dword ptr [esi + 8]
            add esp, 0xc
            add eax, 0x8c
            lea ecx, [esp + 0x4c]
            push eax
            lea edx, [esp + 0xc4]
            push ecx
            push edx
            call BrMatrix34ApplyP
            fld dword ptr [esp + 0x30]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fmul qword ptr [gDouble_00589628]
            fstp dword ptr [esp + 0x38]
            add esp, 0xc
            lea edx, [esp + 0xc0]
            lea ecx, [esp + 0x24]
            mov ebp, 1
            push 0
            call CrashNoise
    L0041db6c:
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_00589848]
            fnstsw ax
            test ah, 0x41
            jne L0041dbaa
            mov ecx, dword ptr [esi + 4]
            test ecx, ecx
            je L0041db8d
            cmp byte ptr [ecx + 0x238], 0x40
            je L0041db9d
    L0041db8d:
            mov eax, dword ptr [esi + 8]
            test eax, eax
            je L0041dbaa
            cmp byte ptr [eax + 0x238], 0x40
            jne L0041dbaa
    L0041db9d:
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esi + 8]
            push eax
            call CollideShitMine
    L0041dbaa:
            fld dword ptr [gPinball_factor]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            jne L0041dd7b
            mov eax, dword ptr [esi + 8]
            test eax, eax
            jne L0041dd7b
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_0058984c]
            fnstsw ax
            test ah, 0x41
            jne L0041dd7b
            test ebp, ebp
            jne L0041dc35
            mov ecx, dword ptr [esi + 4]
            lea edx, [esp + 0x60]
            add ecx, 0x8c
            lea eax, [esp + 0x24]
            push ecx
            push edx
            push eax
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fxch st(2)
            fmul qword ptr [gDouble_00589628]
            fxch st(1)
            fstp dword ptr [esp + 0x30]
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            add esp, 0xc
            fstp dword ptr [esp + 0x2c]
    L0041dc35:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x24]
            fmul dword ptr [gPinball_factor]
            fld dword ptr [esp + 0x2c]
            fxch st(2)
            fmul dword ptr [gPinball_factor]
            mov ecx, dword ptr [esi + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 4]
            fxch st(4)
            fmul dword ptr [gPinball_factor]
            fld dword ptr [ecx + 4]
            fxch st(2)
            fdivp st(4), st(0)
            fxch st(4)
            fdivp st(2), st(0)
            fdivp st(3), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_0058f6a8]
            fxch st(1)
            fmul dword ptr [gFloat_0058f6a8]
            fxch st(2)
            fmul dword ptr [gFloat_0058f6a8]
            fld st(1)
            fld st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fld st(0)
            fcomp dword ptr [gFloat_005895b0]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fnstsw ax
            test ah, 0x41
            jne L0041dccc
            fdivr dword ptr [gFloat_005895b0]
            fld st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(4)
            fmul st(0), st(1)
            fxch st(3)
            fxch st(4)
            fxch st(3)
            fstp st(2)
    L0041dccc:
            fstp st(0)
            fld st(2)
            fadd dword ptr [ecx + 0x68]
            fld st(3)
            fld st(3)
            fxch st(1)
            fmul st(0), st(5)
            fld st(3)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(3)
            fstp dword ptr [ecx + 0x68]
            mov eax, dword ptr [esi + 4]
            fxch st(1)
            fmul st(0), st(3)
            fxch st(4)
            fadd dword ptr [eax + 0x6c]
            fxch st(2)
            faddp st(1), st(0)
            fld st(2)
            fxch st(4)
            faddp st(1), st(0)
            fxch st(1)
            fstp dword ptr [eax + 0x6c]
            mov ecx, dword ptr [esi + 4]
            fcomp dword ptr [gOne]
            fxch st(1)
            fadd dword ptr [ecx + 0x70]
            fnstsw ax
            fstp dword ptr [ecx + 0x70]
            test ah, 0x41
            fstp st(0)
            fstp st(0)
            jne L0041dd7b
            mov esi, dword ptr [esi + 4]
            test esi, esi
            je L0041dd4f
            mov eax, dword ptr [esi + 0x23c]
            test eax, eax
            je L0041dd4f
            cmp byte ptr [esi + 0x238], 1
            jne L0041dd4f
            cmp dword ptr [eax + 0xc], 8
            jne L0041dd4f
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x2333
            call DRS3StartSound
            jmp L0041dd7b
    L0041dd4f:
            mov ecx, dword ptr [esi]
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            add ecx, 0x50
            push offset gZero_v__car
            push ecx
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x2333
            call DRS3StartSound3D
    L0041dd7b:
            mov eax, dword ptr [esp + 0x1b4]
            inc edi
            cmp edi, eax
            mov dword ptr [esp + 0x20], edi
            jl L0041cbf1
    L0041dd8f:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x1a0
            ret 4
    L0041dd9e:
            add eax, 0x8c
            lea ecx, [esp + 0x84]
            push eax
            lea eax, [esp + 0x7c]
            push eax
            push ecx
            call BrMatrix34ApplyP
            add esp, 0xc
            jmp L0041c72e
            nop
            nop
    }
}
