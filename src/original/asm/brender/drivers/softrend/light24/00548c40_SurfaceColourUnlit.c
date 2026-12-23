/* Original assembly of SurfaceColourUnlit. light24.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00548c40
void C2_NAKED C2_HOOK_CDECL SurfaceColourUnlit(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {
    __asm {
            sub esp, 0x10
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [esp + 4], 0
            mov eax, ecx
            mov edx, ecx
            shr eax, 0x10
            and eax, 0xff
            mov dword ptr [esp + 0xc], 0
            mov dword ptr [esp], eax
            mov eax, dword ptr [esp + 0x14]
            _emit 0xdf
        _emit 0x6c
        _emit 0x24
        _emit 0x00
            shr edx, 8
            and edx, 0xff
            and ecx, 0xff
            fmul dword ptr [gMatchFloat_0058c938]
            mov dword ptr [esp + 8], edx
            mov edx, dword ptr [esp + 0x28]
            fmul dword ptr [eax + 0x610]
            fild qword ptr [esp + 8]
            fxch st(1)
            fadd dword ptr [eax + 0x5d0]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058c938]
            fxch st(1)
            fstp dword ptr [edx + 0x2c]
            fmul dword ptr [eax + 0x614]
            mov dword ptr [esp + 8], ecx
            mov dword ptr [esp + 0xc], 0
            fild qword ptr [esp + 8]
            fxch st(1)
            fadd dword ptr [eax + 0x5d4]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058c938]
            fxch st(1)
            fstp dword ptr [edx + 0x30]
            fmul dword ptr [eax + 0x618]
            fadd dword ptr [eax + 0x5d8]
            fstp dword ptr [edx + 0x34]
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
