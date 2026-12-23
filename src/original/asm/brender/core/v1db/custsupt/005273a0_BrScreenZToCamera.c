/* Original assembly of BrScreenZToCamera. custsupt.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005273a0
br_scalar C2_NAKED C2_HOOK_CDECL BrScreenZToCamera(br_actor* camera, br_scalar sz) {
    __asm {
            push ecx
            mov eax, dword ptr [esp + 8]
            fld dword ptr [esp + 0xc]
            mov ecx, dword ptr [eax + 0x5c]
            _emit 0xd8
        _emit 0x1d
        _emit 0x18
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            mov eax, dword ptr [ecx + 0xc]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [esp + 8], eax
            mov dword ptr [esp], edx
            fnstsw ax
            test ah, 0x41
            je L005273cf
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fchs
            pop ecx
            ret
    L005273cf:
            fld dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x1d
        _emit 0x1c
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            fnstsw ax
            test ah, 1
            jne L005273e8
            fld dword ptr [esp + 8]
            fchs
            pop ecx
            ret
    L005273e8:
            xor eax, eax
            mov al, byte ptr [ecx + 4]
            sub eax, 0
            je L0052743b
            dec eax
            je L005273fd
            _emit 0xd9
        _emit 0x05
        _emit 0x00
        _emit 0xb8
        _emit 0x58
        _emit 0x00
            pop ecx
            ret
    L005273fd:
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 8]
            _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b828]
            fld dword ptr [esp + 8]
            fxch st(1)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fld dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058b82c]
            fxch st(2)
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fadd st(0), st(0)
            pop ecx
            ret
    L0052743b:
            _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fsub dword ptr [esp + 8]
            fld dword ptr [esp + 0xc]
            fmul dword ptr [gMatchFloat_0058b828]
            fld dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058b828]
            fxch st(2)
            _emit 0xd8
        _emit 0x44
        _emit 0x24
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b82c]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058b828]
            fsubp st(1), st(0)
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
    }
}
