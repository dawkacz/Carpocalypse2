/* Original assembly of FUN_004f3740. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004f3740
void C2_NAKED C2_HOOK_FASTCALL FUN_004f3740(const int* pIndices, const float* pTransform, const float* pPoint, float* pResult) {
    __asm {
            push esi
            push edi
            mov edi, dword ptr [esp + 0xc]
            mov eax, dword ptr [ecx]
            shl eax, 2
            fld dword ptr [edi]
            fld dword ptr [edx + 0x1c]
            fld dword ptr [edx + 0x24]
            fld dword ptr [edi + 4]
            fxch st(3)
            fsub dword ptr [edx + 0xc]
            fxch st(2)
            fmul dword ptr [edx + eax]
            fxch st(1)
            fmul dword ptr [edx + eax]
            fxch st(3)
            fsub dword ptr [edx + 0x10]
            fld dword ptr [edx + 0x28]
            fld dword ptr [edx + 0x24]
            fxch st(3)
            faddp st(4), st(0)
            fxch st(3)
            fmul dword ptr [edx + 0x28]
            fxch st(1)
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [edx + 0x1c]
            fxch st(1)
            fmul dword ptr [edx + 0x20]
            fxch st(3)
            fmul dword ptr [edx + 0x20]
            fxch st(3)
            fsubp st(1), st(0)
            fxch st(2)
            mov esi, dword ptr [esp + 0x10]
            fsubp st(1), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [esi + eax]
            fld dword ptr [edi]
            mov eax, dword ptr [ecx + 4]
            fld dword ptr [edx + 0x28]
            fld dword ptr [edi + 4]
            shl eax, 2
            fld dword ptr [edx + eax]
            fxch st(3)
            fsub dword ptr [edx + 0xc]
            fxch st(3)
            fmul dword ptr [edx + 0x20]
            fxch st(1)
            fsub dword ptr [edx + 0x10]
            fxch st(2)
            fmul dword ptr [edx + eax]
            fld dword ptr [edx + 0x24]
            fxch st(2)
            faddp st(4), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [edx + 0x20]
            fxch st(2)
            fmul dword ptr [edx + 0x24]
            fxch st(1)
            fmul dword ptr [edx + 0x1c]
            fld dword ptr [edx + 0x28]
            fmul dword ptr [edx + 0x1c]
            fxch st(1)
            fsubp st(2), st(0)
            fsubp st(2), st(0)
            fxch st(1)
            fdivp st(1), st(0)
            fstp dword ptr [esi + eax]
            mov eax, dword ptr [ecx]
            mov edx, dword ptr [ecx + 4]
            fld dword ptr [esi + eax*4]
            fmul dword ptr [ecx + eax*4 + 0xc]
            fld dword ptr [esi + edx*4]
            fmul dword ptr [ecx + edx*4 + 0xc]
            fxch st(1)
            fsubr dword ptr [ecx + 0x18]
            fxch st(1)
            mov eax, dword ptr [ecx + 8]
            pop edi
            fsubp st(1), st(0)
            fdiv dword ptr [ecx + eax*4 + 0xc]
            fstp dword ptr [esi + eax*4]
            pop esi
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
