/* Original assembly of DoWobbleCamera. depth.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00446680
void C2_NAKED C2_HOOK_FASTCALL DoWobbleCamera(br_actor* pCamera) {
    __asm {
            sub esp, 8
            push esi
            mov esi, ecx
            call GetTotalTime
            fld qword ptr [gMatchDouble_00589d10]
            mov dword ptr [esp + 4], eax
            mov dword ptr [esp + 8], 0
            fild qword ptr [esp + 4]
            fst dword ptr [esp + 4]
            _emit 0xd8
        _emit 0x35
        _emit 0xac
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0x94
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x2c]
            fstp dword ptr [esi + 0x2c]
            _emit 0xd8
        _emit 0x35
        _emit 0xb0
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0x98
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x30]
            fstp dword ptr [esi + 0x30]
            _emit 0xd8
        _emit 0x35
        _emit 0xb4
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0x9c
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x34]
            fstp dword ptr [esi + 0x34]
            _emit 0xd8
        _emit 0x35
        _emit 0xb8
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xa0
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x38]
            fstp dword ptr [esi + 0x38]
            _emit 0xd8
        _emit 0x35
        _emit 0xbc
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xa4
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x3c]
            fstp dword ptr [esi + 0x3c]
            _emit 0xd8
        _emit 0x35
        _emit 0xc0
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xa8
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x40]
            fstp dword ptr [esi + 0x40]
            _emit 0xd8
        _emit 0x35
        _emit 0xc4
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xe4
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x44]
            fstp dword ptr [esi + 0x44]
            _emit 0xd8
        _emit 0x35
        _emit 0xc8
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xe8
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            fld dword ptr [esp + 4]
            fld qword ptr [gMatchDouble_00589d10]
            fxch st(2)
            fadd dword ptr [esi + 0x48]
            fstp dword ptr [esi + 0x48]
            _emit 0xd8
        _emit 0x35
        _emit 0xcc
        _emit 0x11
        _emit 0x59
        _emit 0x00
            fmul dword ptr [gMatchFloat_00589d0c]
            fxch st(1)
            call _CIfmod
            call _ftol
            mov ecx, eax
            call FastScalarSin
            _emit 0xd8
        _emit 0x0d
        _emit 0xec
        _emit 0xc4
        _emit 0x67
        _emit 0x00
            fadd dword ptr [esi + 0x4c]
            fstp dword ptr [esi + 0x4c]
            pop esi
            add esp, 8
            ret
            nop
            nop
            nop
    }
}
