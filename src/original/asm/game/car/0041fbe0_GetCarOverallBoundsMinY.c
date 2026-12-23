/* Original assembly of GetCarOverallBoundsMinY. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0041fbe0
float C2_NAKED C2_HOOK_FASTCALL GetCarOverallBoundsMinY(tCar_spec* pCar) {
    __asm {
            sub esp, 8
            fld dword ptr [ecx + 0x1228]
            fld dword ptr [ecx + 0x1218]
            fld dword ptr [ecx + 0x1240]
            fxch st(1)
            fsubp st(2), st(0)
            mov eax, dword ptr [ecx + 8]
            fsub dword ptr [ecx + 0x121c]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fxch st(1)
            fmul dword ptr [gFloat_005896d4]
            fld st(1)
            fxch st(1)
            _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x5c
        _emit 0x24
        _emit 0x00
            mov ecx, dword ptr [eax + 0x28]
            mov dword ptr [esp + 4], ecx
            fnstsw ax
            test ah, 1
            je L0041fc37
            fcom dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            jne L0041fc54
    L0041fc37:
            fstp st(0)
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fcomp dword ptr [esp + 4]
            fnstsw ax
            test ah, 1
            je L0041fc50
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            add esp, 8
            ret
    L0041fc50:
            fld dword ptr [esp + 4]
    L0041fc54:
            add esp, 8
            ret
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
