/* Original assembly of DropPointOntoPlane. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040b030
void C2_NAKED C2_HOOK_FASTCALL DropPointOntoPlane(const br_vector3* pPoint, const br_vector3* pPlane, br_vector3* pDest) {
    __asm {
            fld dword ptr [edx + 4]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx]
            fxch st(3)
            fmulp st(2), st(0)
            mov eax, dword ptr [esp + 4]
            fmul dword ptr [edx + 8]
            fxch st(2)
            fmul dword ptr [edx]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [edx]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fxch st(1)
            fchs
            fxch st(1)
            fmul st(0), st(1)
            fstp dword ptr [eax]
            fld dword ptr [edx + 4]
            fmul st(0), st(1)
            fstp dword ptr [eax + 4]
            fld dword ptr [edx + 8]
            fmul st(0), st(1)
            fld dword ptr [eax + 4]
            fxch st(1)
            fstp dword ptr [eax + 8]
            fld dword ptr [ecx]
            fadd dword ptr [eax]
            fld dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [eax]
            fxch st(1)
            fadd dword ptr [ecx + 4]
            fstp dword ptr [eax + 4]
            fadd dword ptr [ecx + 8]
            fstp dword ptr [eax + 8]
            fstp st(0)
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
    }
}
