/* Original assembly of lightingColourPointSpecular. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00549630
void C2_NAKED C2_HOOK_STDCALL lightingColourPointSpecular(br_soft_renderer* self, br_vector3* p, br_vector3* n, br_colour colour, active_light* alp, br_scalar* comp) {
    __asm {
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 8]
            sub esp, 0x14
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [eax + 8]
            push ebx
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
            fcom dword ptr [gMatchFloat_0058c940]
            fnstsw ax
            test ah, 0x41
            jne L005496a4
            fdivr qword ptr [gMatchDouble_0058c948]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fstp st(0)
            fstp st(0)
            fstp st(0)
            jmp L005496c4
    L005496a4:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esp + 0x14], 0x3f800000
            mov dword ptr [esp + 0x18], 0
            mov dword ptr [esp + 0x1c], 0
    L005496c4:
            mov edi, dword ptr [esp + 0x2c]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            _emit 0xd8
        _emit 0x0f
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x15
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fst dword ptr [esp + 0x2c]
            fnstsw ax
            test ah, 0x41
            jne L005498d7
            mov eax, dword ptr [esp + 0x30]
            mov esi, dword ptr [esp + 0x24]
            mov edx, eax
            mov ebx, eax
            fld dword ptr [esi + 0x30]
            shr edx, 8
            and edx, 0xff00
            and eax, 0xff00
            mov dword ptr [esp + 0xc], edx
            xor edx, edx
            mov dword ptr [esp + 0x10], edx
            and ebx, 0xff
            fild qword ptr [esp + 0xc]
            mov dword ptr [esp + 0xc], eax
            mov dword ptr [esp + 0x10], edx
            fild qword ptr [esp + 0xc]
            shl ebx, 8
            mov dword ptr [esp + 0xc], ebx
            mov dword ptr [esp + 0x10], edx
            fild qword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058c93c]
            fxch st(3)
            fmulp st(4), st(0)
            fmul dword ptr [gMatchFloat_0058c93c]
            fld dword ptr [esi + 0x34]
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
            fstp dword ptr [esp + 0x34]
            fnstsw ax
            fstp dword ptr [esp + 0x28]
            test ah, 0x40
            jne L00549831
            fld dword ptr [esp + 0x2c]
            fadd st(0), st(0)
            fld dword ptr [edi + 4]
            fld dword ptr [edi + 8]
            fld st(2)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            fsub dword ptr [esp + 0x18]
            fxch st(2)
            fsub dword ptr [esp + 0x1c]
            fxch st(1)
            fsub dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [rend+0x44]
            fxch st(1)
            fmul dword ptr [rend+0x48]
            fxch st(2)
            fmul dword ptr [rend+0x40]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058c95c]
            fnstsw ax
            test ah, 0x41
            jne L0054982f
            fld dword ptr [esi + 0x38]
            fmul st(0), st(1)
            fld dword ptr [esi + 0x34]
            fxch st(1)
            fsubr dword ptr [esi + 0x38]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x28]
            fxch st(2)
            fdivp st(3), st(0)
            fxch st(2)
            fstp st(3)
            fxch st(3)
            fadd st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fxch st(3)
            fadd st(0), st(2)
            fxch st(1)
            fxch st(3)
            fxch st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x28]
    L0054982f:
            fstp st(0)
    L00549831:
            mov eax, dword ptr [ecx + 0x34]
            mov dword ptr [esp + 0x10], edx
            fld dword ptr [ecx + 0x28]
            mov esi, dword ptr [eax + 0x20]
            mov eax, dword ptr [esp + 0x38]
            shr esi, 8
            and esi, 0xff00
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0xc], esi
            fild qword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058c93c]
            fmulp st(1), st(0)
            mov dword ptr [esp + 0x10], edx
            fadd dword ptr [eax + 0x2c]
            fstp dword ptr [eax + 0x2c]
            mov edx, dword ptr [ecx + 0x34]
            fstp st(0)
            mov edx, dword ptr [edx + 0x20]
            fld dword ptr [ecx + 0x28]
            and edx, 0xff00
            mov dword ptr [esp + 0x14], edx
            fild qword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058c93c]
            fmulp st(1), st(0)
            fadd dword ptr [eax + 0x30]
            fstp dword ptr [eax + 0x30]
            mov edx, dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x28]
            mov ecx, dword ptr [edx + 0x20]
            and ecx, 0xff
            shl ecx, 8
            mov dword ptr [esp + 0xc], ecx
            fild qword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058c93c]
            fmulp st(1), st(0)
            fadd dword ptr [eax + 0x34]
            fstp dword ptr [eax + 0x34]
            pop edi
            pop esi
            pop ebx
            add esp, 0x14
            ret 0x18
    L005498d7:
            pop edi
            pop esi
            fstp st(0)
            pop ebx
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
            nop
            nop
    }
}
