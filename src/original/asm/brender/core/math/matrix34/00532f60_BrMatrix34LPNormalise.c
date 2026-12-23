/* Original assembly of BrMatrix34LPNormalise. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00532f60
void C2_NAKED C2_HOOK_CDECL BrMatrix34LPNormalise(br_matrix34* A, const br_matrix34* B) {
    __asm {
            push ecx
            mov edx, dword ptr [esp + 0xc]
            push esi
            xor esi, esi
            fld dword ptr [edx + 0x18]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [edx + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x10]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8c0]
            fnstsw ax
            test ah, 0x41
            jne L00532fce
            fdivr qword ptr [gMatchDouble_0058b8c8]
            mov ecx, dword ptr [esp + 0xc]
            fld dword ptr [edx + 0x18]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x18]
            fld dword ptr [edx + 0x1c]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x1c]
            fld dword ptr [edx + 0x20]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0x20]
            fstp st(0)
            jmp L00532fe1
    L00532fce:
            mov ecx, dword ptr [esp + 0xc]
            fstp st(0)
            mov dword ptr [ecx + 0x18], 0x3f800000
            mov dword ptr [ecx + 0x1c], esi
            mov dword ptr [ecx + 0x20], esi
    L00532fe1:
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [edx + 0x10]
            fmulp st(2), st(0)
            fmul dword ptr [edx + 0x14]
            fsubp st(1), st(0)
            fld dword ptr [ecx + 0x20]
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fld dword ptr [edx + 0x14]
            fld dword ptr [edx + 0xc]
            fxch st(1)
            fmul dword ptr [ecx + 0x18]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [ecx + 0x1c]
            fxch st(2)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 4]
            fld dword ptr [edx + 0x10]
            fld dword ptr [edx + 0xc]
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x18]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fsubp st(2), st(0)
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fst dword ptr [esp + 4]
            fxch st(1)
            fst dword ptr [esp + 0xc]
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            fld dword ptr [esp + 4]
            fxch st(1)
            faddp st(2), st(0)
            fstp dword ptr [ecx + 8]
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8c0]
            fnstsw ax
            test ah, 0x41
            jne L0053308f
            fdivr qword ptr [gMatchDouble_0058b8c8]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 4]
            fld st(2)
            _emit 0xd8
        _emit 0x09
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            _emit 0xd9
        _emit 0x19
            fxch st(1)
            fstp dword ptr [ecx + 4]
            fstp dword ptr [ecx + 8]
            fstp st(0)
            jmp L0053309d
    L0053308f:
            fstp st(0)
            mov dword ptr [ecx], 0x3f800000
            mov dword ptr [ecx + 4], esi
            mov dword ptr [ecx + 8], esi
    L0053309d:
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 0x20]
            fld dword ptr [ecx + 8]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [ecx + 0x18]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fsubp st(4), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x09
            fxch st(3)
            fstp dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 4]
            fxch st(1)
            fmulp st(2), st(0)
            fmul dword ptr [ecx + 0x18]
            fxch st(1)
            fsubp st(2), st(0)
            fld dword ptr [ecx + 0x1c]
            _emit 0xd8
        _emit 0x09
            fxch st(2)
            fstp dword ptr [ecx + 0x10]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x14]
            mov eax, dword ptr [edx + 0x24]
            pop esi
            mov dword ptr [ecx + 0x24], eax
            mov eax, dword ptr [edx + 0x28]
            mov dword ptr [ecx + 0x28], eax
            mov edx, dword ptr [edx + 0x2c]
            mov dword ptr [ecx + 0x2c], edx
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
