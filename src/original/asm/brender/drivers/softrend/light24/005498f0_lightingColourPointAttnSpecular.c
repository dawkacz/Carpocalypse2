/* Original assembly of lightingColourPointAttnSpecular. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005498f0
void C2_NAKED C2_HOOK_STDCALL lightingColourPointAttnSpecular(br_soft_renderer* self, br_vector3* p, br_vector3* n, br_colour colour, active_light* alp, br_scalar* comp) {
    __asm {
            sub esp, 0x14
            mov ecx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x1c]
            push ebx
            push ebp
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 8]
            push esi
            push edi
            fld st(2)
            fld st(2)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(1)
            fmul st(0), st(3)
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchFloat_0058c940]
            fnstsw ax
            test ah, 0x41
            jne L00549bc4
            fld dword ptr [esp + 0x38]
            fdivr qword ptr [gMatchDouble_0058c948]
            fld dword ptr [esp + 0x38]
            fcomp dword ptr [gMatchFloat_0058c968]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fxch st(1)
            fstp dword ptr [esp + 0x1c]
            fstp dword ptr [esp + 0x20]
            fnstsw ax
            fstp st(0)
            fstp st(0)
            test ah, 1
            fstp st(0)
            jne L00549988
            fld dword ptr [gMatchFloat_0058c96c]
            jmp L00549990
    L00549988:
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x38]
    L00549990:
            mov esi, dword ptr [ecx + 0x34]
            mov ebx, dword ptr [esp + 0x30]
            fld dword ptr [esi + 0x34]
            fld dword ptr [esi + 0x2c]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [ebx + 4]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [ebx + 8]
            fld dword ptr [esp + 0x18]
            fxch st(3)
            fadd dword ptr [esi + 0x30]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fdivr qword ptr [gMatchDouble_0058c948]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(3)
            _emit 0xd8
        _emit 0x0b
            fxch st(3)
            faddp st(2), st(0)
            fstp st(3)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x2c]
            _emit 0xd8
        _emit 0x15
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fst dword ptr [esp + 0x38]
            fnstsw ax
            test ah, 0x41
            jne L00549bc8
            mov eax, dword ptr [esp + 0x34]
            mov edi, dword ptr [esp + 0x28]
            mov edx, eax
            mov ebp, eax
            fld dword ptr [edi + 0x30]
            shr edx, 8
            and edx, 0xff00
            and eax, 0xff00
            mov dword ptr [esp + 0x10], edx
            xor edx, edx
            mov dword ptr [esp + 0x14], edx
            and ebp, 0xff
            fild qword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edx
            fild qword ptr [esp + 0x10]
            shl ebp, 8
            mov dword ptr [esp + 0x10], ebp
            mov dword ptr [esp + 0x14], edx
            fild qword ptr [esp + 0x10]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058c93c]
            fxch st(3)
            fmulp st(4), st(0)
            fmul dword ptr [gMatchFloat_0058c93c]
            fld dword ptr [edi + 0x34]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058c93c]
            fxch st(2)
            _emit 0xd8
        _emit 0x1d
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fxch st(2)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fstp st(3)
            fnstsw ax
            test ah, 0x40
            fxch st(1)
            jne L00549b23
            fld dword ptr [esp + 0x38]
            fadd st(0), st(0)
            fld dword ptr [ebx + 8]
            fld dword ptr [ebx + 4]
            fld st(2)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x0b
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(2)
            fsub dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [rend+0x48]
            fxch st(1)
            fmul dword ptr [rend+0x44]
            fxch st(2)
            fmul dword ptr [rend+0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x38]
            fstp st(1)
            _emit 0xd8
        _emit 0x1d
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L00549b23
            fld dword ptr [edi + 0x38]
            fmul dword ptr [esp + 0x38]
            fld dword ptr [edi + 0x34]
            fxch st(1)
            fsubr dword ptr [edi + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fadd dword ptr [esp + 0x38]
            fld st(2)
            fxch st(1)
            fdivp st(2), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(3)
            fadd dword ptr [esp + 0x38]
            fxch st(2)
            fadd dword ptr [esp + 0x38]
            fxch st(3)
            fadd dword ptr [esp + 0x38]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fstp st(1)
    L00549b23:
            mov esi, dword ptr [esi + 0x20]
            mov dword ptr [esp + 0x14], edx
            shr esi, 8
            and esi, 0xff00
            mov eax, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x1c], edx
            fild qword ptr [esp + 0x10]
            fxch st(3)
            fmul dword ptr [esp + 0x2c]
            fxch st(3)
            fmul dword ptr [gMatchFloat_0058c93c]
            mov dword ptr [esp + 0x14], edx
            fmulp st(3), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fadd dword ptr [eax + 0x2c]
            fld st(1)
            fxch st(1)
            fstp dword ptr [eax + 0x2c]
            mov edx, dword ptr [ecx + 0x34]
            fmul dword ptr [esp + 0x2c]
            mov edx, dword ptr [edx + 0x20]
            and edx, 0xff00
            mov dword ptr [esp + 0x18], edx
            fild qword ptr [esp + 0x18]
            fmul dword ptr [gMatchFloat_0058c93c]
            fmulp st(3), st(0)
            fxch st(2)
            fadd dword ptr [eax + 0x30]
            fstp dword ptr [eax + 0x30]
            mov ecx, dword ptr [ecx + 0x34]
            mov edx, dword ptr [ecx + 0x20]
            and edx, 0xff
            shl edx, 8
            mov dword ptr [esp + 0x10], edx
            fild qword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058c93c]
            fmulp st(2), st(0)
            fxch st(1)
            fadd dword ptr [eax + 0x34]
            fstp dword ptr [eax + 0x34]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 0x18
    L00549bc4:
            fstp st(0)
            fstp st(0)
    L00549bc8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            fstp st(0)
            add esp, 0x14
            ret 0x18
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
