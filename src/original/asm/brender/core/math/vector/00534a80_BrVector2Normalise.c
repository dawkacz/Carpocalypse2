/* Original assembly of BrVector2Normalise. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534a80
void C2_NAKED C2_HOOK_CDECL BrVector2Normalise(br_vector2* v1, const br_vector2* v2) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8d8]
            fnstsw ax
            test ah, 0x41
            jne L00534ac7
            fdivr dword ptr [gMatchFloat_0058b8dc]
            mov eax, dword ptr [esp + 4]
            fld st(0)
            _emit 0xd8
        _emit 0x09
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            fstp st(0)
            ret
    L00534ac7:
            mov eax, dword ptr [esp + 4]
            fstp st(0)
            mov dword ptr [eax], 0x3f800000
            mov dword ptr [eax + 4], 0
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
