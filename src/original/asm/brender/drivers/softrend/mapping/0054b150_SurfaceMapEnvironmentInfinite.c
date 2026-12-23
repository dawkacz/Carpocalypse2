/* Original assembly of SurfaceMapEnvironmentInfinite. mapping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0054b150
void C2_NAKED C2_HOOK_CDECL SurfaceMapEnvironmentInfinite(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* normal, br_colour colour, br_scalar* comp) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [esp + 0x28]
            push esi
            mov esi, dword ptr [esp + 0x20]
            fld dword ptr [eax + 8]
            fld dword ptr [eax + 4]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            fmul dword ptr [scache+0x10c]
            fxch st(1)
            fmul dword ptr [scache+0x108]
            fld dword ptr [eax + 4]
            fxch st(3)
            fmul dword ptr [scache+0x104]
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [eax + 8]
            _emit 0xd9
        _emit 0x00
            fxch st(2)
            faddp st(3), st(0)
            fxch st(2)
            fadd st(0), st(0)
            fxch st(1)
            fmul st(0), st(1)
            fxch st(3)
            fmul st(0), st(1)
            fxch st(2)
            fmul st(0), st(1)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fsub dword ptr [scache+0x104]
            fxch st(2)
            fst dword ptr [esp + 0x14]
            fsub dword ptr [scache+0x108]
            fxch st(3)
            fst dword ptr [esp + 0x18]
            fsub dword ptr [scache+0x10c]
            fxch st(2)
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [esi + 0x554]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            cmp eax, 0xf6
            fstp dword ptr [esp + 0x18]
            fstp st(0)
            je L0054b269
            lea eax, [esp + 0x10]
            push offset scache+0x70
            lea ecx, [esp + 8]
            push eax
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            add esp, 0xc
            faddp st(1), st(0)
            fsqrt
            fcom dword ptr [gMatchFloat_0058c9a4]
            fnstsw ax
            test ah, 0x41
            jne L0054b251
            fdivr qword ptr [gMatchDouble_0058c9a8]
            fld st(0)
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 4]
            jmp L0054b289
    L0054b251:
            fstp st(0)
            fld dword ptr [gMatchData_0058c9b4]
            fld dword ptr [gMatchData_0058c9b4]
            mov dword ptr [esp + 4], 0x3f800000
            jmp L0054b289
    L0054b269:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 8], eax
            fld dword ptr [esp + 8]
            mov dword ptr [esp + 0xc], ecx
            mov dword ptr [esp + 4], edx
            fld dword ptr [esp + 0xc]
    L0054b289:
            fld dword ptr [esp + 4]
            fxch st(1)
            fchs
            fpatan
            fmul qword ptr [gMatchDouble_0058c9b8]
            call _ftol
            and eax, 0xffff
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [esp + 0x34]
            fild dword ptr [esp + 0x2c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058c9c8]
            fld dword ptr [esi + 0x774]
            fxch st(2)
            fmul qword ptr [gMatchDouble_0058c9c0]
            fxch st(1)
            fsubr dword ptr [gMatchFloat_0058c9c8]
            fld dword ptr [esi + 0x76c]
            fxch st(2)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fadd dword ptr [esi + 0x77c]
            fstp dword ptr [eax + 0x20]
            fld dword ptr [esi + 0x770]
            fld dword ptr [esi + 0x778]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            faddp st(1), st(0)
            fadd dword ptr [esi + 0x780]
            fstp dword ptr [eax + 0x24]
            pop esi
            fstp st(0)
            fstp st(0)
            add esp, 0x18
            ret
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
