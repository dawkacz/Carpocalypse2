/* Original assembly of QuantizeWithinBounds. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00430d80
int C2_NAKED C2_HOOK_FASTCALL QuantizeWithinBounds(br_scalar pQuant, br_scalar pMin, br_scalar pMax, br_scalar* pValue) {
    __asm {
            fld dword ptr [esp + 0xc]
            fsub dword ptr [esp + 8]
            push esi
            push edi
            mov edi, ecx
            fld st(0)
            fdiv dword ptr [esp + 0xc]
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00430da7
            fsub dword ptr [gMatchFloat_00589ab0]
            jmp L00430dad
    L00430da7:
            fsub dword ptr [gFLOAT_00589a2c]
    L00430dad:
            call _ftol
            mov esi, eax
            test esi, esi
            mov dword ptr [esp + 0x14], esi
            jne L00430dc5
            mov esi, 1
            mov dword ptr [esp + 0x14], esi
    L00430dc5:
            fild dword ptr [esp + 0x14]
            _emit 0xd9
        _emit 0x07
            fsub dword ptr [esp + 0x10]
            fxch st(1)
            fdivr st(0), st(2)
            fstp dword ptr [esp + 0xc]
            fdiv dword ptr [esp + 0xc]
            fstp st(1)
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            jne L00430df2
            fsub dword ptr [gMatchFloat_00589ab0]
            jmp L00430df8
    L00430df2:
            fsub dword ptr [gFLOAT_00589a2c]
    L00430df8:
            call _ftol
            test eax, eax
            mov dword ptr [esp + 0x14], eax
            jl L00430e21
            cmp eax, esi
            jg L00430e21
            fild dword ptr [esp + 0x14]
            mov eax, 1
            fmul dword ptr [esp + 0xc]
            fadd dword ptr [esp + 0x10]
            _emit 0xd9
        _emit 0x1f
            pop edi
            pop esi
            ret 0xc
    L00430e21:
            pop edi
            xor eax, eax
            pop esi
            ret 0xc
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
