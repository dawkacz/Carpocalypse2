/* Original assembly of BrMatrix23LPNormalise. matrix23.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00534e30
void C2_NAKED C2_HOOK_CDECL BrMatrix23LPNormalise(br_matrix23* A, const br_matrix23* B) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 8]
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gMatchFloat_0058b8fc]
            fnstsw ax
            test ah, 0x41
            jne L00534e7b
            fdivr qword ptr [gMatchDouble_0058b908]
            mov eax, dword ptr [esp + 4]
            fld dword ptr [ecx + 8]
            fmul st(0), st(1)
            fstp dword ptr [eax + 8]
            fld dword ptr [ecx + 0xc]
            fmul st(0), st(1)
            fstp dword ptr [eax + 0xc]
            fstp st(0)
            jmp L00534e8f
    L00534e7b:
            mov eax, dword ptr [esp + 4]
            fstp st(0)
            mov dword ptr [eax + 8], 0x3f800000
            mov dword ptr [eax + 0xc], 0
    L00534e8f:
            fld dword ptr [eax + 8]
            mov edx, dword ptr [eax + 0xc]
            fchs
            fstp dword ptr [eax + 4]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [eax + 0x10], edx
            mov ecx, dword ptr [ecx + 0x14]
            mov dword ptr [eax + 0x14], ecx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
