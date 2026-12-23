/* Original assembly of SRandomBetween. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00513620
br_scalar C2_NAKED C2_HOOK_STDCALL SRandomBetween(br_scalar pA, br_scalar pB) {
    __asm {
            call rand
            fld dword ptr [esp + 8]
            fsub dword ptr [esp + 4]
            mov dword ptr [esp + 8], eax
            fild dword ptr [esp + 8]
            fxch st(1)
            fmulp st(1), st(0)
            fmul dword ptr [gMatchFloat_0058b268]
            fsubr dword ptr [esp + 4]
            ret 8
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
