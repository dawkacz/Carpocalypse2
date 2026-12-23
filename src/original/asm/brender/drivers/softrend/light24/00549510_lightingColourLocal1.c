/* Original assembly of lightingColourLocal1. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00549510
void C2_NAKED C2_HOOK_STDCALL lightingColourLocal1(br_soft_renderer* self, br_vector3* p, br_vector3* n, br_colour colour, active_light* alp, br_scalar* comp) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [esp + 0x14]
            push esi
            mov esi, dword ptr [esp + 0x24]
            push edi
            fld dword ptr [esi + 8]
            fld dword ptr [esi + 4]
            _emit 0xd8
        _emit 0x20
            fxch st(1)
            fsub dword ptr [eax + 4]
            fld dword ptr [esi + 0xc]
            fsub dword ptr [eax + 8]
            fxch st(2)
            fst dword ptr [esp + 8]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            mov edi, dword ptr [esi + 0x34]
            faddp st(1), st(0)
            fstp dword ptr [esp + 0x28]
            fstp st(0)
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [edi + 0x34]
            fnstsw ax
            test ah, 0x41
            je L00549623
            fld dword ptr [esp + 0x28]
            fcomp dword ptr [gMatchFloat_0058c958]
            fnstsw ax
            test ah, 1
            jne L00549623
            fld dword ptr [edi + 0x34]
            fsub dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x18]
            xor ecx, ecx
            mov cl, byte ptr [esp + 0x26]
            xor edx, edx
            fmul dword ptr [eax + 0x30]
            mov dl, byte ptr [edi + 0x22]
            mov eax, dword ptr [esp + 0x2c]
            imul ecx, edx
            fdiv dword ptr [edi + 0x34]
            xor edi, edi
            mov dword ptr [esp + 8], ecx
            mov dword ptr [esp + 0xc], edi
            mov ecx, dword ptr [esp + 0x24]
            push ebp
            push ebx
            xor edx, edx
            xor ebx, ebx
            mov dl, ch
            and ecx, 0xff
            fild qword ptr [esp + 0x10]
            mov dword ptr [esp + 0x14], edi
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_0058c960]
            fsubr dword ptr [eax + 0x2c]
            fstp dword ptr [eax + 0x2c]
            mov ebp, dword ptr [esi + 0x34]
            mov bl, byte ptr [ebp + 0x21]
            imul edx, ebx
            mov dword ptr [esp + 0x10], edx
            pop ebx
            fild qword ptr [esp + 0xc]
            mov dword ptr [esp + 0x10], edi
            pop ebp
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_0058c960]
            fsubr dword ptr [eax + 0x30]
            fstp dword ptr [eax + 0x30]
            mov edx, dword ptr [esi + 0x34]
            mov edx, dword ptr [edx + 0x20]
            and edx, 0xff
            imul ecx, edx
            mov dword ptr [esp + 8], ecx
            fild qword ptr [esp + 8]
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_0058c960]
            fsubr dword ptr [eax + 0x34]
            fstp dword ptr [eax + 0x34]
            fstp st(0)
    L00549623:
            pop edi
            pop esi
            add esp, 0xc
            ret 0x18
            nop
            nop
            nop
            nop
            nop
    }
}
