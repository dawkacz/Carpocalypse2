/* Original assembly of PointInSpill. oil.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a77d0
int C2_NAKED C2_HOOK_FASTCALL PointInSpill(br_vector3* pPoint, int pIndex) {
    __asm {
            push ecx
            mov eax, edx
            _emit 0xd9
        _emit 0x01
            shl eax, 3
            fmul dword ptr [gFloat_0058a46c]
            sub eax, edx
            lea eax, [eax + eax*2]
            shl eax, 2
            fld dword ptr [eax + gOily_spills+0x1c]
            fxch st(1)
            fld st(1)
            mov edx, dword ptr [eax + gOily_spills]
            fmulp st(2), st(0)
            fsub dword ptr [edx + 0x50]
            fxch st(1)
            fmul dword ptr [gFloat_0058a464]
            fxch st(1)
            _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
            _emit 0xd8
        _emit 0x4c
        _emit 0x24
        _emit 0x00
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004a7855
            fld dword ptr [ecx + 8]
            fmul dword ptr [gFloat_0058a46c]
            fsub dword ptr [edx + 0x58]
            fld st(0)
            fmul st(0), st(1)
            fcomp st(2)
            fnstsw ax
            fstp st(0)
            test ah, 1
            fstp st(0)
            je L004a7857
            fld dword ptr [ecx + 4]
            fmul dword ptr [gFloat_0058a46c]
            fsub dword ptr [edx + 0x54]
            fabs
            fcomp dword ptr [gFloat_0058a470]
            fnstsw ax
            test ah, 1
            je L004a7857
            mov eax, 1
            pop ecx
            ret
    L004a7855:
            fstp st(0)
    L004a7857:
            xor eax, eax
            pop ecx
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
