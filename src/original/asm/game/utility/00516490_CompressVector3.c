/* Original assembly of CompressVector3. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516490
void C2_NAKED C2_HOOK_FASTCALL CompressVector3(tCompressed_vector3* pDest, const br_vector3* pSrc, float pMin, float pMax) {
    __asm {
            push esi
            mov esi, edx
            push edi
            mov edi, ecx
            _emit 0xd9
        _emit 0x06
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L005164ab
            fstp st(0)
            fld dword ptr [esp + 0xc]
            jmp L005164bc
    L005164ab:
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L005164bc
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L005164bc:
            fsub dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0xc]
            fxch st(1)
            _emit 0xd8
        _emit 0x0d
        _emit 0xc8
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fdiv st(0), st(1)
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi], ax
            fld dword ptr [esi + 4]
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L005164f6
            fstp st(0)
            fld dword ptr [esp + 0xc]
            jmp L00516507
    L005164f6:
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00516507
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00516507:
            fsub dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x0d
        _emit 0xc8
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fdiv st(0), st(1)
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi + 2], ax
            fld dword ptr [esi + 8]
            fcom dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 1
            je L00516538
            fstp st(0)
            fld dword ptr [esp + 0xc]
            jmp L00516549
    L00516538:
            fcom dword ptr [esp + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L00516549
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L00516549:
            fsub dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x0d
        _emit 0xc8
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            fdiv st(0), st(1)
            fsub dword ptr [gMatchFloat_0058b2cc]
            call _ftol
            mov word ptr [edi + 4], ax
            pop edi
            fstp st(0)
            pop esi
            ret 8
            nop
            nop
            nop
            nop
            nop
    }
}
