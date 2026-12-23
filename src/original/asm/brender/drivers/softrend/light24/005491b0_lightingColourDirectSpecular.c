/* Original assembly of lightingColourDirectSpecular. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005491b0
void C2_NAKED C2_HOOK_STDCALL lightingColourDirectSpecular(br_soft_renderer* self, br_vector3* p, br_vector3* n, br_colour colour, active_light* alp, br_scalar* comp) {
    __asm {
            mov ecx, dword ptr [esp + 0x14]
            sub esp, 0x18
            fld dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 0x14]
            push edi
            mov edi, dword ptr [esp + 0x28]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            _emit 0xd8
        _emit 0x15
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            jne L0054936f
            mov eax, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x20]
            push esi
            mov esi, eax
            fld dword ptr [edx + 0x30]
            shr esi, 8
            and esi, 0xff00
            push ebx
            mov dword ptr [esp + 0xc], esi
            xor esi, esi
            mov ebx, eax
            mov dword ptr [esp + 0x10], esi
            fild qword ptr [esp + 0xc]
            and eax, 0xff00
            and ebx, 0xff
            mov dword ptr [esp + 0xc], eax
            mov dword ptr [esp + 0x10], esi
            fild qword ptr [esp + 0xc]
            shl ebx, 8
            mov dword ptr [esp + 0xc], ebx
            mov dword ptr [esp + 0x10], esi
            fild qword ptr [esp + 0xc]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058c93c]
            fxch st(3)
            fmulp st(4), st(0)
            fmul dword ptr [gMatchFloat_0058c93c]
            fld dword ptr [edx + 0x34]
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
            fstp dword ptr [esp + 0x38]
            fnstsw ax
            fstp dword ptr [esp + 0x30]
            test ah, 0x40
            jne L005492e4
            fld dword ptr [ecx + 0x24]
            fld dword ptr [edi + 8]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 0x1c]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [edi + 4]
            fxch st(1)
            _emit 0xd8
        _emit 0x0f
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fcom dword ptr [gMatchFloat_0058c95c]
            fnstsw ax
            test ah, 0x41
            jne L005492e2
            fld dword ptr [edx + 0x38]
            fld dword ptr [ecx + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul dword ptr [edx + 0x34]
            fxch st(1)
            fsubr dword ptr [edx + 0x38]
            fadd st(0), st(2)
            fxch st(1)
            fmulp st(2), st(0)
            fdivp st(1), st(0)
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x30]
            fxch st(3)
            fadd st(0), st(2)
            fxch st(1)
            fadd st(0), st(2)
            fxch st(3)
            fadd st(0), st(2)
            fxch st(1)
            fxch st(3)
            fstp dword ptr [esp + 0x38]
            fstp dword ptr [esp + 0x30]
    L005492e2:
            fstp st(0)
    L005492e4:
            mov edx, dword ptr [ecx + 0x34]
            mov dword ptr [esp + 0x10], esi
            mov eax, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x18], esi
            mov edx, dword ptr [edx + 0x20]
            mov dword ptr [esp + 0x20], esi
            shr edx, 8
            and edx, 0xff00
            pop ebx
            mov dword ptr [esp + 8], edx
            pop esi
            fild qword ptr [esp + 4]
            fmul dword ptr [gMatchFloat_0058c93c]
            fmul st(0), st(1)
            fadd dword ptr [eax + 0x2c]
            fstp dword ptr [eax + 0x2c]
            mov edx, dword ptr [ecx + 0x34]
            fstp st(0)
            mov edx, dword ptr [edx + 0x20]
            and edx, 0xff00
            mov dword ptr [esp + 0xc], edx
            fild qword ptr [esp + 0xc]
            fmul dword ptr [gMatchFloat_0058c93c]
            fmul dword ptr [esp + 0x30]
            fadd dword ptr [eax + 0x30]
            fstp dword ptr [eax + 0x30]
            mov ecx, dword ptr [ecx + 0x34]
            mov edx, dword ptr [ecx + 0x20]
            and edx, 0xff
            shl edx, 8
            mov dword ptr [esp + 0x14], edx
            fild qword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_0058c93c]
            fmul dword ptr [esp + 0x28]
            fadd dword ptr [eax + 0x34]
            fstp dword ptr [eax + 0x34]
            pop edi
            add esp, 0x18
            ret 0x18
    L0054936f:
            fstp st(0)
            pop edi
            add esp, 0x18
            ret 0x18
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
