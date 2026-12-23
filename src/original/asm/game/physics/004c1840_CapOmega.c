/* Original assembly of CapOmega. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c1840
void C2_NAKED C2_HOOK_FASTCALL CapOmega(tPhysics_object* pObject) {
    __asm {
            push ecx
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fld dword ptr [ecx + 0x7c]
            fxch st(2)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            fld st(1)
            fxch st(1)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a824]
            fstp st(1)
            fcom dword ptr [gFLOAT_0058a828]
            fnstsw ax
            test ah, 0x41
            jne L004c18bf
            fsqrt
            fmul dword ptr [gFLOAT_0058a85c]
            fld dword ptr [ecx + 0x74]
            fld dword ptr [ecx + 0x78]
            fxch st(2)
            fadd st(0), st(0)
            fld dword ptr [ecx + 0x7c]
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fxch st(2)
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fxch st(1)
            _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
            fxch st(2)
            fstp dword ptr [ecx + 0x74]
            fstp dword ptr [ecx + 0x78]
            fstp dword ptr [ecx + 0x7c]
            pop ecx
            ret
    L004c18bf:
            fstp st(0)
            pop ecx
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
    }
}
