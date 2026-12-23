/* Original assembly of FUN_0045e4e0. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045e4e0
void C2_NAKED C2_HOOK_FASTCALL FUN_0045e4e0(float* param_1, float* param_2, float* param_3, float* param_4, float* param_5, float* param_6, float* param_7) {
    __asm {
            sub esp, 0x1c
            mov eax, dword ptr [esp + 0x30]
            push ebx
            push ebp
            push esi
            mov dword ptr [esp + 0x18], edx
            lea esi, [edx + 4]
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [eax], 0x42c80000
            mov ecx, dword ptr [ecx]
            push edi
            mov edi, dword ptr [esp + 0x34]
            mov ebx, edx
            mov dword ptr [esp + 0x10], ecx
            xor ebp, ebp
            mov ecx, edi
            sub ebx, edi
    L0045e50e:
            fld dword ptr [esi + 0xc]
            fadd dword ptr [esp + 0x10]
            fld dword ptr [ebx + ecx]
            fxch st(1)
            fsub qword ptr [gDouble_00589fe0]
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0045e53a
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 1
            jne L0045e83b
            jmp L0045e53c
    L0045e53a:
            fstp st(0)
    L0045e53c:
            _emit 0xd9
        _emit 0x06
            fsub dword ptr [esp + 0x10]
            fld dword ptr [ebx + ecx]
            fxch st(1)
            fsub qword ptr [gDouble_0058a000]
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0045e567
            _emit 0xd8
        _emit 0x19
            fnstsw ax
            test ah, 0x41
            je L0045e83b
            jmp L0045e569
    L0045e567:
            fstp st(0)
    L0045e569:
            inc ebp
            add esi, 4
            add ecx, 4
            cmp ebp, 3
            jl L0045e50e
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x38]
            mov ebx, edi
            xor ebp, ebp
            add eax, 0x10
            sub ebx, edx
            mov esi, edx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x1c], ebx
    L0045e594:
            mov eax, dword ptr [esp + 0x14]
            fld dword ptr [eax - 0xc]
            fsub dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fcomp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 1
            je L0045e6bb
            fld dword ptr [esp + 0x38]
            fsub qword ptr [gDouble_0058a000]
            fld dword ptr [ebx + esi]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L0045e6bb
            fld dword ptr [ebx + esi]
            fcomp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            je L0045e5f8
            mov edx, dword ptr [edi]
            fld dword ptr [gUNK_00589fb0]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [edi + 4]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [edi + 8]
            mov dword ptr [ecx + 8], edx
            jmp L0045e675
    L0045e5f8:
            fld dword ptr [ebx + esi]
            fld dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x26
            fxch st(1)
            _emit 0xd8
        _emit 0x26
            fld dword ptr [gUNK_00589fb0]
            fxch st(1)
            fdivp st(2), st(0)
            fsub st(0), st(1)
            _emit 0xd9
        _emit 0x02
            fld dword ptr [esp + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edx + 4]
            fmul dword ptr [esp + 0x38]
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fmul dword ptr [esp + 0x38]
            fstp dword ptr [ecx + 8]
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(4)
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [ecx + 4]
            fxch st(2)
            fadd dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x01
            fxch st(2)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x19
            fadd dword ptr [ecx + ebp*4]
            fstp dword ptr [ecx + ebp*4]
    L0045e675:
            mov ebx, dword ptr [esp + 0x18]
            xor edx, edx
            mov edi, ecx
    L0045e67d:
            cmp edx, ebp
            je L0045e698
            _emit 0xd9
        _emit 0x07
            fcomp dword ptr [ebx - 0xc]
            fnstsw ax
            test ah, 1
            jne L0045e6a4
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x1b
            fnstsw ax
            test ah, 0x41
            je L0045e6a4
    L0045e698:
            inc edx
            add edi, 4
            add ebx, 4
            cmp edx, 3
            jl L0045e67d
    L0045e6a4:
            cmp edx, 3
            je L0045e7f1
            mov edx, dword ptr [esp + 0x30]
            mov edi, dword ptr [esp + 0x34]
            mov ebx, dword ptr [esp + 0x1c]
            fstp st(0)
    L0045e6bb:
            mov eax, dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            _emit 0xd8
        _emit 0x00
            _emit 0xd9
        _emit 0x06
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fcomp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            jne L0045e7cf
            fld dword ptr [esp + 0x38]
            fsub qword ptr [gDouble_00589fe0]
            fld dword ptr [ebx + esi]
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L0045e7cf
            fld dword ptr [ebx + esi]
            fcomp dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 1
            jne L0045e71e
            mov edx, dword ptr [edi]
            fld dword ptr [gUNK_00589fb0]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [edi + 4]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [edi + 8]
            mov dword ptr [ecx + 8], edx
            jmp L0045e78d
    L0045e71e:
            fld dword ptr [ebx + esi]
            fld dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x26
            fxch st(1)
            _emit 0xd8
        _emit 0x26
            fld dword ptr [gUNK_00589fb0]
            fxch st(1)
            fdivp st(2), st(0)
            fsub st(0), st(1)
            _emit 0xd9
        _emit 0x02
            fmul st(0), st(1)
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edx + 4]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 8]
            fstp st(0)
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(1)
            fadd dword ptr [ecx + 4]
            fxch st(1)
            fadd dword ptr [ecx + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x01
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fxch st(1)
            fstp dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x19
            fld dword ptr [ecx + ebp*4]
            fsub dword ptr [esp + 0x10]
            fstp dword ptr [ecx + ebp*4]
    L0045e78d:
            mov ebx, dword ptr [esp + 0x18]
            xor edx, edx
            mov edi, ecx
    L0045e795:
            cmp edx, ebp
            je L0045e7b0
            _emit 0xd9
        _emit 0x07
            fcomp dword ptr [ebx - 0xc]
            fnstsw ax
            test ah, 1
            jne L0045e7bc
            _emit 0xd9
        _emit 0x07
            _emit 0xd8
        _emit 0x1b
            fnstsw ax
            test ah, 0x41
            je L0045e7bc
    L0045e7b0:
            inc edx
            add edi, 4
            add ebx, 4
            cmp edx, 3
            jl L0045e795
    L0045e7bc:
            cmp edx, 3
            je L0045e81b
            mov edx, dword ptr [esp + 0x30]
            mov edi, dword ptr [esp + 0x34]
            mov ebx, dword ptr [esp + 0x1c]
            fstp st(0)
    L0045e7cf:
            mov eax, dword ptr [esp + 0x14]
            inc ebp
            add eax, 4
            add esi, 4
            cmp ebp, 3
            mov dword ptr [esp + 0x14], eax
            jl L0045e594
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x14
    L0045e7f1:
            mov eax, dword ptr [esp + 0x40]
            mov esi, dword ptr [esp + 0x3c]
            push 0
            push 0
            _emit 0xd9
        _emit 0x18
            push 0
            push esi
            call BrVector3SetFloat
            add esp, 0x10
            mov dword ptr [esi + ebp*4], 0x3f800000
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x14
    L0045e81b:
            mov ecx, dword ptr [esp + 0x40]
            mov esi, dword ptr [esp + 0x3c]
            push 0
            push 0
            _emit 0xd9
        _emit 0x19
            push 0
            push esi
            call BrVector3SetFloat
            add esp, 0x10
            mov dword ptr [esi + ebp*4], 0xbf800000
    L0045e83b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x14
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
