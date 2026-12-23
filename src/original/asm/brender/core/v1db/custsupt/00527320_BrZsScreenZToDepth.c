/* Original assembly of BrZsScreenZToDepth. custsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00527320
br_scalar C2_NAKED C2_HOOK_CDECL BrZsScreenZToDepth(br_scalar sz, br_camera* camera) {
    __asm {
            push ecx
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [eax + 0xc]
            fld dword ptr [eax + 8]
            mov dword ptr [esp + 0xc], ecx
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            fmul dword ptr [gMatchFloat_0058b828]
            fxch st(1)
            fsub st(0), st(2)
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fmulp st(1), st(0)
            fxch st(1)
            fadd st(0), st(2)
            fld dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058b82c]
            fxch st(2)
            _emit 0xd8
        _emit 0x1d
        _emit 0x18
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            faddp st(1), st(0)
            fnstsw ax
            fmul dword ptr [gMatchFloat_0058b828]
            test ah, 0x41
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            jne L00527391
            fstp st(0)
            fld dword ptr [esp + 8]
            _emit 0xd8
        _emit 0x1d
        _emit 0x1c
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L0052738d
            fld dword ptr [esp + 0xc]
            pop ecx
            ret
    L0052738d:
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
    L00527391:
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
