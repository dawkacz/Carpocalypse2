/* Original assembly of BrQuatNormalise. quat.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00535710
C2_NAKED br_quat* C2_HOOK_CDECL BrQuatNormalise(br_quat* q, const br_quat* qq) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            mov eax, dword ptr [esp + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmul st(0), st(3)
            fxch st(4)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(2)
            fst dword ptr [esp + 8]
            fxch st(4)
            faddp st(1), st(0)
            fxch st(3)
            fmul dword ptr [esp + 8]
            fxch st(1)
            faddp st(3), st(0)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fdivr dword ptr [gMatchFloat_0058b91c]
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
            fld dword ptr [ecx + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            fstp st(0)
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
            nop
            nop
    }
}
