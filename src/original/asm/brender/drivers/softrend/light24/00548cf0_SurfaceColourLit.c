/* Original assembly of SurfaceColourLit. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548cf0
void C2_NAKED C2_HOOK_CDECL SurfaceColourLit(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x40]
            xor eax, eax
            mov ecx, ebp
            mov dword ptr [esp + 0xc], eax
            shr ecx, 8
            and ecx, 0xff00
            mov edx, ebp
            mov dword ptr [esp + 8], ecx
            and edx, 0xff00
            fild qword ptr [esp + 8]
            mov dword ptr [esp + 8], edx
            mov dword ptr [esp + 0xc], eax
            mov ebx, dword ptr [esp + 0x44]
            push esi
            fmul dword ptr [gMatchFloat_0058c93c]
            fild qword ptr [esp + 0xc]
            push edi
            mov edi, dword ptr [esp + 0x38]
            mov ecx, ebp
            mov dword ptr [esp + 0x14], eax
            fmul dword ptr [gMatchFloat_0058c93c]
            fxch st(1)
            fmul dword ptr [edi + 0x2c]
            and ecx, 0xff
            mov dword ptr [esp + 0x48], eax
            shl ecx, 8
            fstp dword ptr [ebx + 0x2c]
            fld dword ptr [edi + 0x2c]
            mov dword ptr [esp + 0x10], ecx
            mov esi, offset scache+0x118
            fild qword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058c93c]
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ebx + 0x30]
            fmul dword ptr [edi + 0x2c]
            fstp dword ptr [ebx + 0x34]
            mov edx, dword ptr [scache+0x104]
            mov eax, dword ptr [scache+0x108]
            mov ecx, dword ptr [scache+0x10c]
            cmp dword ptr [scache+0x498], 0
            mov dword ptr [rend+0x40], edx
            mov dword ptr [rend+0x44], eax
            mov dword ptr [rend+0x48], ecx
            jle L00548dce
    L00548da7:
            mov edx, dword ptr [esp + 0x44]
            mov eax, dword ptr [esp + 0x3c]
            push ebx
            push esi
            push ebp
            push edx
            push eax
            push edi
            call dword ptr [esi + 0x30]
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [scache+0x498]
            inc eax
            add esi, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x48], eax
            jl L00548da7
    L00548dce:
            mov eax, dword ptr [scache+0x49c]
            test eax, eax
            je L00548ed4
            mov edx, dword ptr [esp + 0x3c]
            lea ecx, [edi + 0x4ac]
            push ecx
            lea eax, [esp + 0x2c]
            push edx
            push eax
            call BrMatrix34ApplyP
            mov ecx, dword ptr [esp + 0x50]
            add esp, 0xc
            lea edx, [esp + 0x10]
            push offset scache+0x40
            push ecx
            push edx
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
            fcom dword ptr [gMatchFloat_0058c940]
            fnstsw ax
            test ah, 0x41
            jne L00548e64
            fdivr qword ptr [gMatchDouble_0058c948]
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
            jmp L00548e7e
    L00548e64:
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0x3f800000
            mov dword ptr [esp + 0x20], 0
            mov dword ptr [esp + 0x24], 0
    L00548e7e:
            mov eax, dword ptr [scache+0x49c]
            mov dword ptr [rend+0x40], 0
            test eax, eax
            mov dword ptr [rend+0x44], 0
            mov dword ptr [rend+0x48], 0x3f800000
            mov dword ptr [esp + 0x48], 0
            jle L00548ed4
    L00548ead:
            push ebx
            push esi
            lea eax, [esp + 0x24]
            push ebp
            lea ecx, [esp + 0x34]
            push eax
            push ecx
            push edi
            call dword ptr [esi + 0x30]
            mov eax, dword ptr [esp + 0x48]
            mov ecx, dword ptr [scache+0x49c]
            inc eax
            add esi, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x48], eax
            jl L00548ead
    L00548ed4:
            fld dword ptr [ebx + 0x2c]
            fcomp dword ptr [gMatchFloat_0058c950]
            fnstsw ax
            test ah, 1
            jne L00548ef8
            fld dword ptr [edi + 0x5d0]
            fadd dword ptr [edi + 0x610]
            fsub dword ptr [gMatchFloat_0058c958]
            jmp L00548f22
    L00548ef8:
            fld dword ptr [ebx + 0x2c]
            _emit 0xd8
        _emit 0x1d
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L00548f13
            mov edx, dword ptr [edi + 0x5d0]
            mov dword ptr [ebx + 0x2c], edx
            jmp L00548f25
    L00548f13:
            fld dword ptr [edi + 0x610]
            fmul dword ptr [ebx + 0x2c]
            fadd dword ptr [edi + 0x5d0]
    L00548f22:
            fstp dword ptr [ebx + 0x2c]
    L00548f25:
            fld dword ptr [ebx + 0x30]
            fcomp dword ptr [gMatchFloat_0058c950]
            fnstsw ax
            test ah, 1
            jne L00548f49
            fld dword ptr [edi + 0x5d4]
            fadd dword ptr [edi + 0x614]
            fsub dword ptr [gMatchFloat_0058c958]
            jmp L00548f73
    L00548f49:
            fld dword ptr [ebx + 0x30]
            _emit 0xd8
        _emit 0x1d
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L00548f64
            mov eax, dword ptr [edi + 0x5d4]
            mov dword ptr [ebx + 0x30], eax
            jmp L00548f76
    L00548f64:
            fld dword ptr [edi + 0x614]
            fmul dword ptr [ebx + 0x30]
            fadd dword ptr [edi + 0x5d4]
    L00548f73:
            fstp dword ptr [ebx + 0x30]
    L00548f76:
            fld dword ptr [ebx + 0x34]
            fcomp dword ptr [gMatchFloat_0058c950]
            fnstsw ax
            test ah, 1
            jne L00548fa3
            fld dword ptr [edi + 0x5d8]
            fadd dword ptr [edi + 0x618]
            fsub dword ptr [gMatchFloat_0058c958]
            fstp dword ptr [ebx + 0x34]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L00548fa3:
            fld dword ptr [ebx + 0x34]
            _emit 0xd8
        _emit 0x1d
        _emit 0x54
        _emit 0xc9
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 0x41
            je L00548fc4
            mov ecx, dword ptr [edi + 0x5d8]
            mov dword ptr [ebx + 0x34], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret
    L00548fc4:
            fld dword ptr [edi + 0x618]
            fmul dword ptr [ebx + 0x34]
            fadd dword ptr [edi + 0x5d8]
            pop edi
            pop esi
            pop ebp
            fstp dword ptr [ebx + 0x34]
            pop ebx
            add esp, 0x24
            ret
            nop
            nop
    }
}
