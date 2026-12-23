/* Original assembly of FUN_004f0d50. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f0d50
int C2_NAKED C2_HOOK_FASTCALL FUN_004f0d50(const float* pPoint, const float* pNormal, float pPlane_distance, const float* pVertex0, const float* pVertex1, const float* pVertex2) {
    __asm {
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(2)
            fmulp st(3), st(0)
            sub esp, 0x14
            fmul dword ptr [ecx + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            faddp st(2), st(0)
            push esi
            faddp st(1), st(0)
            fsub dword ptr [esp + 0x1c]
            fld st(0)
            fabs
            fcomp qword ptr [gDOUBLE_0058af88]
            fnstsw ax
            test ah, 0x41
            je L004f0f66
            fld dword ptr [edx + 4]
            _emit 0xd9
        _emit 0x02
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x02
            fxch st(5)
            fchs
            fxch st(5)
            fxch st(2)
            fxch st(1)
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fmul st(0), st(5)
            fxch st(1)
            _emit 0xd8
        _emit 0x01
            fxch st(1)
            fadd dword ptr [ecx + 4]
            fxch st(2)
            fmul st(0), st(5)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fadd dword ptr [ecx + 8]
            fxch st(2)
            fabs
            fst dword ptr [esp + 0x1c]
            fxch st(2)
            fstp dword ptr [esp + 0x14]
            fabs
            fst dword ptr [esp + 0x1c]
            fcompp
            xor ecx, ecx
            fnstsw ax
            test ah, 1
            fstp st(0)
            je L004f0dea
            mov ecx, 1
    L004f0dea:
            fld dword ptr [edx + ecx*4]
            fld dword ptr [edx + 8]
            fabs
            fxch st(1)
            fabs
            fst dword ptr [esp + 0x1c]
            fcompp
            fnstsw ax
            test ah, 1
            je L004f0e08
            mov ecx, 2
    L004f0e08:
            sub ecx, 0
            je L004f0e25
            dec ecx
            je L004f0e1c
            dec ecx
            jne L004f0e31
            xor eax, eax
            mov ecx, 1
            jmp L004f0e39
    L004f0e1c:
            xor eax, eax
            mov ecx, 2
            jmp L004f0e39
    L004f0e25:
            mov eax, 1
            mov ecx, 2
            jmp L004f0e39
    L004f0e31:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x1c]
    L004f0e39:
            mov edx, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x24]
            shl eax, 2
            shl ecx, 2
            fld dword ptr [edx + eax]
            fld dword ptr [esi + eax]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fsub dword ptr [esp + 0x20]
            fld dword ptr [edx + ecx]
            fld dword ptr [esi + ecx]
            fxch st(2)
            fst dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x28]
            fld dword ptr [edx + eax]
            fld dword ptr [edx + ecx]
            fld dword ptr [esp + eax + 0xc]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(4)
            fsub dword ptr [esp + 0x24]
            fxch st(4)
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x20]
            fxch st(4)
            fstp dword ptr [esp + 0x28]
            fxch st(3)
            fstp dword ptr [esp + 4]
            fxch st(2)
            fstp dword ptr [esp + 8]
            fld dword ptr [esp + ecx + 0xc]
            fxch st(2)
            fabs
            fcomp qword ptr [gDOUBLE_0058af90]
            fsub dword ptr [esp + 0x20]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fnstsw ax
            fstp dword ptr [esp + 0x24]
            test ah, 0x41
            je L004f0edc
            fld dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 4]
            fld st(0)
            fmul dword ptr [esp + 8]
            fsubr dword ptr [esp + 0x24]
            fdiv dword ptr [esp + 0x28]
            jmp L004f0f29
    L004f0edc:
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 8]
            fmul dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x24]
            fxch st(2)
            fmul dword ptr [esp + 4]
            fld dword ptr [esp + 0x28]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fsubp st(2), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld st(1)
            fcomp dword ptr [gFloat_0058aec0]
            fnstsw ax
            fsubp st(2), st(0)
            fxch st(1)
            test ah, 0x40
            jne L004f0f64
            fdivrp st(1), st(0)
            fld st(0)
            fmul dword ptr [esp + 4]
            fsubr dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x1c]
    L004f0f29:
            fcom qword ptr [gDOUBLE_0058af98]
            fnstsw ax
            test ah, 1
            jne L004f0f64
            fld st(1)
            fcomp qword ptr [gDOUBLE_0058af98]
            fnstsw ax
            test ah, 1
            jne L004f0f64
            fxch st(1)
            fadd st(0), st(1)
            fcomp qword ptr [gDOUBLE_0058afa0]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004f0f68
            mov eax, 1
            pop esi
            add esp, 0x14
            ret 0x10
    L004f0f64:
            fstp st(0)
    L004f0f66:
            fstp st(0)
    L004f0f68:
            xor eax, eax
            pop esi
            add esp, 0x14
            ret 0x10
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
            nop
    }
}
