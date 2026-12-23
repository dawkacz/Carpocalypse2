/* Original assembly of FillInBounds. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045f690
void C2_NAKED C2_HOOK_FASTCALL FillInBounds(tBounds* pBounds) {
    __asm {
            sub esp, 0x3c
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            lea eax, [esp + 0x1c]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 0xc]
            fxch st(2)
            fadd dword ptr [esi + 0x10]
            fxch st(1)
            fadd dword ptr [esi + 0x14]
            fxch st(2)
            fadd dword ptr [esi + 0x18]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589fd4]
            fxch st(2)
            fmul dword ptr [gMatchFloat_00589fd4]
            fxch st(1)
            fmul dword ptr [gMatchFloat_00589fd4]
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            lea edi, [esi + 4]
            mov ecx, dword ptr [esi]
            fstp dword ptr [esp + 0x20]
            lea edx, [esi + 0x1c]
            push ecx
            push eax
            push edx
            fstp dword ptr [esp + 0x30]
            call BrMatrix34ApplyP
            fld dword ptr [esi + 0x14]
            fld dword ptr [esi + 0x10]
            _emit 0xd8
        _emit 0x27
            fxch st(1)
            fsub dword ptr [esi + 8]
            fld dword ptr [esi + 0x18]
            fsub dword ptr [esi + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fmul dword ptr [esp + 0x30]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            mov eax, dword ptr [esi]
            add esp, 0xc
            lea ebx, [esi + 0x2c]
            fsqrt
            push eax
            push edi
            push ebx
            fmul dword ptr [gMatchFloat_00589fd4]
            fstp dword ptr [esi + 0x28]
            call BrMatrix34ApplyP
            mov ecx, dword ptr [ebx]
            mov eax, dword ptr [esi]
            mov ebp, dword ptr [esi + 0x34]
            mov edi, dword ptr [esi + 0x30]
            lea ebx, [esi + 0x38]
            mov dword ptr [esi + 0x40], ebp
            lea edx, [eax + 8]
            mov dword ptr [esp + 0x24], eax
            lea ebp, [esp + 0x38]
            add esp, 0xc
            mov dword ptr [ebx], ecx
            mov dword ptr [esi + 0x3c], edi
            mov edi, dword ptr [esp + 0x18]
            lea ecx, [esp + 0x1c]
            lea eax, [esp + 0x2c]
            sub edi, ebp
            mov esi, 3
    L0045f775:
            _emit 0xd9
        _emit 0x01
            fld dword ptr [edi + eax]
            fld dword ptr [edx - 4]
            _emit 0xd9
        _emit 0x01
            fxch st(3)
            fmulp st(2), st(0)
            add ecx, 4
            add edx, 0xc
            add eax, 0xc
            dec esi
            fmul dword ptr [ecx - 4]
            fxch st(1)
            fstp dword ptr [eax - 0x10]
            fstp dword ptr [eax - 0xc]
            fmul dword ptr [edx - 0xc]
            fstp dword ptr [eax - 8]
            jne L0045f775
            mov ecx, ebx
            lea edx, [esp + 0x34]
            mov ebx, 3
            xor ebp, ebp
    L0045f7ad:
            fld dword ptr [edx - 0xc]
            fcomp dword ptr [gUNK_00589fac]
            lea edi, [edx - 0xc]
            mov dword ptr [esp + 0x14], 1
            fnstsw ax
            test ah, 1
            jne L0045f7cc
            mov dword ptr [esp + 0x14], ebp
    L0045f7cc:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gUNK_00589fac]
            mov dword ptr [esp + 0x18], 1
            fnstsw ax
            test ah, 1
            jne L0045f7e7
            mov dword ptr [esp + 0x18], ebp
    L0045f7e7:
            fld dword ptr [edx + 0xc]
            fcomp dword ptr [gUNK_00589fac]
            lea esi, [edx + 0xc]
            mov dword ptr [esp + 0x10], 1
            fnstsw ax
            test ah, 1
            jne L0045f806
            mov dword ptr [esp + 0x10], ebp
    L0045f806:
            fild dword ptr [esp + 0x10]
            fild dword ptr [esp + 0x14]
            fild dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            _emit 0xd8
        _emit 0x0f
            fxch st(2)
            fcomp dword ptr [gUNK_00589fac]
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            mov dword ptr [esp + 0x14], 1
            fnstsw ax
            faddp st(1), st(0)
            test ah, 0x41
            fadd dword ptr [ecx - 0xc]
            fstp dword ptr [ecx - 0xc]
            je L0045f847
            mov dword ptr [esp + 0x14], ebp
    L0045f847:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [gUNK_00589fac]
            mov dword ptr [esp + 0x18], 1
            fnstsw ax
            test ah, 0x41
            je L0045f862
            mov dword ptr [esp + 0x18], ebp
    L0045f862:
            _emit 0xd9
        _emit 0x06
            fcomp dword ptr [gUNK_00589fac]
            mov dword ptr [esp + 0x10], 1
            fnstsw ax
            test ah, 0x41
            je L0045f87d
            mov dword ptr [esp + 0x10], ebp
    L0045f87d:
            fild dword ptr [esp + 0x18]
            fild dword ptr [esp + 0x14]
            fild dword ptr [esp + 0x10]
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            _emit 0xd8
        _emit 0x0f
            fxch st(2)
            _emit 0xd8
        _emit 0x0e
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add edx, 4
            add ecx, 4
            dec ebx
            faddp st(1), st(0)
            fadd dword ptr [ecx - 4]
            fstp dword ptr [ecx - 4]
            jne L0045f7ad
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret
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
