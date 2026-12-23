/* Original assembly of SRandomPosNeg. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00513650
br_scalar C2_NAKED C2_HOOK_STDCALL SRandomPosNeg(br_scalar pN) {
    __asm {
            push ecx
            fld dword ptr [esp + 8]
            fchs
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            call rand
            fld dword ptr [esp + 8]
            _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            fxch st(1)
            fmulp st(1), st(0)
            fmul dword ptr [gMatchFloat_0058b268]
            _emit 0xd8
        _emit 0x6c
        _emit 0x24
        _emit 0x00
            pop ecx
            ret 4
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
