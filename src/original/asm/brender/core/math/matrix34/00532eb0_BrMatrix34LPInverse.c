/* Original assembly of BrMatrix34LPInverse. matrix34.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00532eb0
void C2_NAKED C2_HOOK_CDECL BrMatrix34LPInverse(br_matrix34* A, const br_matrix34* B) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            mov eax, dword ptr [esp + 4]
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 0xc]
            mov dword ptr [eax + 4], edx
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [eax + 8], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 0xc], edx
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [eax + 0x10], edx
            mov edx, dword ptr [ecx + 0x1c]
            mov dword ptr [eax + 0x14], edx
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 0x18], edx
            mov edx, dword ptr [ecx + 0x14]
            fld dword ptr [eax + 0x18]
            mov dword ptr [eax + 0x1c], edx
            mov edx, dword ptr [ecx + 0x20]
            mov dword ptr [eax + 0x20], edx
            fld dword ptr [ecx + 0x24]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x28]
            fxch st(2)
            _emit 0xd8
        _emit 0x08
            fxch st(3)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x1c]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fchs
            fstp dword ptr [eax + 0x24]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [ecx + 0x28]
            fxch st(2)
            fmulp st(3), st(0)
            fld dword ptr [eax + 0x10]
            fxch st(1)
            fmul dword ptr [eax + 4]
            fxch st(1)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fmulp st(2), st(0)
            fld dword ptr [eax + 0x20]
            fxch st(2)
            faddp st(1), st(0)
            fchs
            fstp dword ptr [eax + 0x28]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x24]
            fld dword ptr [ecx + 0x28]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [eax + 8]
            faddp st(2), st(0)
            fmul dword ptr [eax + 0x14]
            faddp st(1), st(0)
            fchs
            fstp dword ptr [eax + 0x2c]
            ret
    }
}
