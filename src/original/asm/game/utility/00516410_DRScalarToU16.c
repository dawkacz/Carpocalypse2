/* Original assembly of DRScalarToU16. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516410
tU16 C2_NAKED C2_HOOK_FASTCALL DRScalarToU16(float pValue, float pMin, float pMax) {
    __asm {
            fld dword ptr [esp + 4]
            fcom dword ptr [esp + 8]
            fnstsw ax
            test ah, 1
            je L00516427
            fstp st(0)
            fld dword ptr [esp + 8]
            jmp L00516438
    L00516427:
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L00516438
            fstp st(0)
            fld dword ptr [esp + 0xc]
    L00516438:
            fsub dword ptr [esp + 8]
            fld dword ptr [esp + 0xc]
            fsub dword ptr [esp + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x0d
        _emit 0xc8
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fxch st(1)
            fdivp st(1), st(0)
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            ret 0xc
            nop
            nop
    }
}
