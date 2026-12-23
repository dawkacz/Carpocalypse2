/* Original assembly of BrVector3Normalise. vector.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005347c0
void C2_NAKED C2_HOOK_CDECL BrVector3Normalise(br_vector3* v1, const br_vector3* v2) {
    __asm {
            push ecx
            mov ecx, dword ptr [esp + 0xc]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8d8]
            fnstsw ax
            test ah, 0x41
            jne L00534824
            fdivr dword ptr [gMatchFloat_0058b8dc]
            mov eax, dword ptr [esp + 8]
            fld st(0)
            _emit 0xd8
        _emit 0x09
            _emit 0xd9
        _emit 0x18
            fld dword ptr [ecx + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            fstp st(0)
            pop ecx
            ret
    L00534824:
            mov eax, dword ptr [esp + 8]
            xor ecx, ecx
            fstp st(0)
            mov dword ptr [eax], 0x3f800000
            mov dword ptr [eax + 4], ecx
            mov dword ptr [eax + 8], ecx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
