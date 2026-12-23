/* Original assembly of PickBoundsTestRay__finteray. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045cd90
int C2_NAKED C2_HOOK_FASTCALL PickBoundsTestRay__finteray(br_bounds* b, br_vector3* rp, br_vector3* rd, br_scalar t_near, br_scalar t_far, br_scalar* new_t_near, br_scalar* new_t_far) {
    __asm {
            fld dword ptr [esp + 8]
            push esi
            mov esi, dword ptr [esp + 8]
            push edi
            xor edi, edi
            sub esi, edx
            sub ecx, edx
    L0045cda0:
            fld dword ptr [esi + edx]
            fcomp dword ptr [gMatchFloat_00589fb4]
            fld dword ptr [esi + edx]
            fnstsw ax
            test ah, 1
            je L0045ce38
            fdivr dword ptr [gUNK_00589fb8]
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ecx + edx + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fst dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchData_00589fbc]
            fnstsw ax
            test ah, 0x41
            jne L0045cde8
            fstp st(0)
            fld dword ptr [gMatchData_00589fbc]
            jmp L0045cdfb
    L0045cde8:
            fld dword ptr [esp + 0xc]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0045cdfb
            fstp st(0)
            fld dword ptr [esp + 0xc]
    L0045cdfb:
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ecx + edx]
            fmul dword ptr [esp + 0x10]
            fcom dword ptr [gMatchData_00589fc0]
            fnstsw ax
            test ah, 1
            je L0045ce20
            fstp st(0)
            mov dword ptr [esp + 0x14], 0xff7fffff
            jmp L0045cedc
    L0045ce20:
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            je L0045ceda
            fstp dword ptr [esp + 0x14]
            jmp L0045cedc
    L0045ce38:
            fcomp dword ptr [gUNK_00589fc4]
            fnstsw ax
            test ah, 0x41
            jne L0045cebf
            fld dword ptr [esi + edx]
            fdivr dword ptr [gUNK_00589fb8]
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ecx + edx + 0xc]
            fmul st(0), st(1)
            fcom dword ptr [gMatchData_00589fc0]
            fnstsw ax
            test ah, 1
            je L0045ce6f
            fstp st(0)
            mov dword ptr [esp + 0x14], 0xff7fffff
            jmp L0045ce82
    L0045ce6f:
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 1
            je L0045ce80
            fstp dword ptr [esp + 0x14]
            jmp L0045ce82
    L0045ce80:
            fstp st(0)
    L0045ce82:
            _emit 0xd9
        _emit 0x02
            fsub dword ptr [ecx + edx]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0xc]
            fstp st(0)
            fld dword ptr [esp + 0xc]
            fcomp dword ptr [gMatchData_00589fbc]
            fnstsw ax
            test ah, 0x41
            jne L0045ceaa
            fstp st(0)
            fld dword ptr [gMatchData_00589fbc]
            jmp L0045cedc
    L0045ceaa:
            fld dword ptr [esp + 0xc]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0045cedc
            fstp st(0)
            fld dword ptr [esp + 0xc]
            jmp L0045cedc
    L0045cebf:
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [ecx + edx + 0xc]
            fnstsw ax
            test ah, 0x41
            je L0045cf0e
            _emit 0xd9
        _emit 0x02
            fcomp dword ptr [ecx + edx]
            fnstsw ax
            test ah, 1
            jne L0045cf0e
            jmp L0045cedc
    L0045ceda:
            fstp st(0)
    L0045cedc:
            inc edi
            add edx, 4
            cmp edi, 3
            jl L0045cda0
            fcom dword ptr [esp + 0x14]
            fnstsw ax
            test ah, 0x41
            je L0045cf0e
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
            _emit 0xd9
        _emit 0x18
            fld dword ptr [esp + 0x14]
            mov eax, 1
            _emit 0xd9
        _emit 0x19
            pop edi
            pop esi
            ret 0x14
    L0045cf0e:
            pop edi
            xor eax, eax
            fstp st(0)
            pop esi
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
    }
}
