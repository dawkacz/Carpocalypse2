/* Original assembly of SurfaceIndexLit. light8.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054a290
void C2_NAKED C2_HOOK_CDECL SurfaceIndexLit(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {
    __asm {
            mov eax, dword ptr [scache+0x114]
            sub esp, 0x24
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov esi, offset scache+0x118
            je L0054a436
            fld dword ptr [scache+0x130]
            mov edx, dword ptr [esp + 0x44]
            fld dword ptr [scache+0x12c]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 4]
            fld dword ptr [scache+0x128]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x15
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L0054a346
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x4c]
            fstp st(0)
            mov eax, dword ptr [ecx + 0x2c]
            mov dword ptr [esp + 0x38], eax
            mov dword ptr [edx + 0x28], eax
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchFloat_0058c978]
            fnstsw ax
            test ah, 1
            je L0054a3dc
            fld dword ptr [esp + 0x38]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L0054a32b
            mov ecx, dword ptr [ecx + 0x5cc]
            mov dword ptr [edx + 0x28], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a32b:
            fld dword ptr [ecx + 0x60c]
            fmul dword ptr [esp + 0x38]
            fadd dword ptr [ecx + 0x5cc]
            fstp dword ptr [edx + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a346:
            mov ecx, dword ptr [esp + 0x38]
            fld dword ptr [ecx + 0x34]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fmul dword ptr [ecx + 0x30]
            fnstsw ax
            test ah, 0x40
            jne L0054a3b5
            fld dword ptr [scache+0x13c]
            fld dword ptr [edx + 8]
            fld dword ptr [scache+0x138]
            fld dword ptr [scache+0x134]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [edx + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0a
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_0058c980]
            fnstsw ax
            test ah, 0x41
            jne L0054a3b3
            fld dword ptr [ecx + 0x38]
            fld dword ptr [scache+0x140]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [ecx + 0x34]
            fxch st(1)
            fsubr dword ptr [ecx + 0x38]
            fadd st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fdivp st(1), st(0)
            faddp st(2), st(0)
    L0054a3b3:
            fstp st(0)
    L0054a3b5:
            fld dword ptr [ecx + 0x2c]
            mov edx, dword ptr [esp + 0x4c]
            fadd st(0), st(1)
            fstp dword ptr [esp + 0x4c]
            mov eax, dword ptr [esp + 0x4c]
            fstp st(0)
            fld dword ptr [esp + 0x4c]
            fcomp dword ptr [gMatchFloat_0058c978]
            mov dword ptr [edx + 0x28], eax
            fnstsw ax
            test ah, 1
            jne L0054a3f9
    L0054a3dc:
            fld dword ptr [ecx + 0x5cc]
            fadd dword ptr [ecx + 0x60c]
            fsub dword ptr [gMatchFloat_0058c97c]
            fstp dword ptr [edx + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a3f9:
            fld dword ptr [esp + 0x4c]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L0054a41b
            mov ecx, dword ptr [ecx + 0x5cc]
            mov dword ptr [edx + 0x28], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a41b:
            fld dword ptr [ecx + 0x60c]
            fmul dword ptr [esp + 0x4c]
            fadd dword ptr [ecx + 0x5cc]
            fstp dword ptr [edx + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a436:
            mov edi, dword ptr [esp + 0x38]
            mov ebp, dword ptr [esp + 0x4c]
            xor ebx, ebx
            mov edx, dword ptr [edi + 0x2c]
            mov dword ptr [ebp + 0x28], edx
            mov eax, dword ptr [scache+0x104]
            mov ecx, dword ptr [scache+0x108]
            mov edx, dword ptr [scache+0x10c]
            mov dword ptr [rend+0x40], eax
            mov eax, dword ptr [scache+0x498]
            test eax, eax
            mov dword ptr [rend+0x44], ecx
            mov dword ptr [rend+0x48], edx
            jle L0054a48e
    L0054a471:
            mov eax, dword ptr [esp + 0x44]
            mov ecx, dword ptr [esp + 0x3c]
            push ebp
            push esi
            push eax
            push ecx
            push edi
            call dword ptr [esi + 0x2c]
            mov eax, dword ptr [scache+0x498]
            inc ebx
            add esi, 0x38
            cmp ebx, eax
            jl L0054a471
    L0054a48e:
            mov eax, dword ptr [scache+0x49c]
            test eax, eax
            je L0054a584
            mov eax, dword ptr [esp + 0x3c]
            lea edx, [edi + 0x4ac]
            push edx
            lea ecx, [esp + 0x2c]
            push eax
            push ecx
            call BrMatrix34ApplyP
            mov edx, dword ptr [esp + 0x50]
            add esp, 0xc
            lea eax, [esp + 0x10]
            push offset scache+0x40
            push edx
            push eax
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            add esp, 0xc
            faddp st(1), st(0)
            fld dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058c984]
            fnstsw ax
            test ah, 0x41
            jne L0054a524
            fdivr qword ptr [gMatchDouble_0058c988]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            jmp L0054a53e
    L0054a524:
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f800000
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L0054a53e:
            mov eax, dword ptr [scache+0x49c]
            xor ebx, ebx
            test eax, eax
            mov dword ptr [rend+0x40], 0
            mov dword ptr [rend+0x44], 0
            mov dword ptr [rend+0x48], 0x3f800000
            jle L0054a584
    L0054a567:
            push ebp
            lea ecx, [esp + 0x20]
            push esi
            lea edx, [esp + 0x30]
            push ecx
            push edx
            push edi
            call dword ptr [esi + 0x2c]
            mov eax, dword ptr [scache+0x49c]
            inc ebx
            add esi, 0x38
            cmp ebx, eax
            jl L0054a567
    L0054a584:
            fld dword ptr [ebp + 0x28]
            fcomp dword ptr [gMatchFloat_0058c978]
            fnstsw ax
            test ah, 1
            jne L0054a5b1
            fld dword ptr [edi + 0x5cc]
            fadd dword ptr [edi + 0x60c]
            fsub dword ptr [gMatchFloat_0058c97c]
            fstp dword ptr [ebp + 0x28]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a5b1:
            fld dword ptr [ebp + 0x28]
            _emit 0xd8
        _emit 0x1d
        _emit 0x74
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L0054a5d2
            mov eax, dword ptr [edi + 0x5cc]
            mov dword ptr [ebp + 0x28], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L0054a5d2:
            fld dword ptr [edi + 0x60c]
            fmul dword ptr [ebp + 0x28]
            fadd dword ptr [edi + 0x5cc]
            pop edi
            pop esi
            fstp dword ptr [ebp + 0x28]
            pop ebp
            pop ebx
            add esp, 0x24
            ret
            nop
            nop
            nop
            nop
    }
}
