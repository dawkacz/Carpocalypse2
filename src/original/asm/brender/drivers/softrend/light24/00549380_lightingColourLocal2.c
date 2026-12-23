/* Original assembly of lightingColourLocal2. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00549380
void C2_NAKED C2_HOOK_STDCALL lightingColourLocal2(br_soft_renderer* self, br_vector3* p, br_vector3* n, br_colour colour, active_light* alp, br_scalar* comp) {
    __asm {
            sub esp, 0x1c
            push ebx
            mov eax, dword ptr [esp + 0x28]
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x40]
            fld dword ptr [edi + 8]
            fld dword ptr [edi + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [edi + 0xc]
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            mov ecx, dword ptr [edi + 0x34]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fst dword ptr [esp + 0x40]
            fcomp dword ptr [ecx + 0x34]
            fnstsw ax
            test ah, 0x41
            je L005494fa
            fld dword ptr [esp + 0x40]
            fcomp dword ptr [gMatchFloat_0058c958]
            fnstsw ax
            test ah, 1
            jne L005494fa
            fld dword ptr [esp + 0x40]
            mov eax, dword ptr [esp + 0x38]
            fsqrt
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(2)
            _emit 0xd8
        _emit 0x08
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
            fnstsw ax
            test ah, 1
            jne L005494f6
            mov eax, dword ptr [esp + 0x30]
            xor edx, edx
            mov dl, byte ptr [esp + 0x3e]
            mov dword ptr [esp + 0x14], 0
            fld dword ptr [eax + 0x30]
            fld dword ptr [ecx + 0x34]
            fsub dword ptr [esp + 0x40]
            fxch st(1)
            fmul st(0), st(2)
            fld dword ptr [ecx + 0x34]
            xor eax, eax
            mov esi, dword ptr [esp + 0x44]
            mov al, byte ptr [ecx + 0x22]
            xor ebx, ebx
            imul edx, eax
            fmul st(0), st(4)
            fxch st(1)
            fmulp st(2), st(0)
            mov dword ptr [esp + 0x10], edx
            xor ecx, ecx
            fdivp st(1), st(0)
            mov cl, byte ptr [esp + 0x3d]
            mov dword ptr [esp + 0x1c], ebx
            mov dword ptr [esp + 0x24], ebx
            mov ebp, dword ptr [esp + 0x3c]
            and ebp, 0xff
            mov dword ptr [esp + 0x3c], ebp
            fild qword ptr [esp + 0x10]
            fxch st(1)
            fstp st(3)
            fmul st(0), st(2)
            fmul dword ptr [gMatchFloat_0058c960]
            fsubr dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x2c]
            mov edx, dword ptr [edi + 0x34]
            fstp st(0)
            mov bl, byte ptr [edx + 0x21]
            imul ecx, ebx
            mov dword ptr [esp + 0x18], ecx
            fild qword ptr [esp + 0x18]
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_0058c960]
            fsubr dword ptr [esi + 0x30]
            fstp dword ptr [esi + 0x30]
            mov eax, dword ptr [edi + 0x34]
            mov ecx, dword ptr [eax + 0x20]
            mov eax, ebp
            and ecx, 0xff
            imul eax, ecx
            mov dword ptr [esp + 0x20], eax
            fild qword ptr [esp + 0x20]
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_0058c960]
            fsubr dword ptr [esi + 0x34]
            fstp dword ptr [esi + 0x34]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
            ret 0x18
    L005494f6:
            fstp st(0)
            fstp st(0)
    L005494fa:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1c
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
