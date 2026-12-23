/* Original assembly of FastFloatTan. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005114b0
float C2_NAKED C2_HOOK_FASTCALL FastFloatTan(int pAngle_in_degrees) {
    __asm {
            test ecx, ecx
            push esi
            mov eax, ecx
            jge L005114c7
            neg eax
            cdq
            mov esi, 0x168
            idiv esi
            mov eax, esi
            sub eax, edx
            jmp L005114d1
    L005114c7:
            cdq
            mov esi, 0x168
            idiv esi
            mov eax, edx
    L005114d1:
            cmp eax, 0x10e
            jle L005114e8
            shl eax, 2
            mov edx, 0x661938
            sub edx, eax
            _emit 0xd9
        _emit 0x02
            fchs
            jmp L00511514
    L005114e8:
            cmp eax, 0xb4
            jle L005114fa
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L00511514
    L005114fa:
            cmp eax, 0x5a
            jle L0051150d
            shl eax, 2
            mov edx, offset gFloat_sine_table+0x2d0
            sub edx, eax
            _emit 0xd9
        _emit 0x02
            jmp L00511514
    L0051150d:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L00511514:
            test ecx, ecx
            mov eax, ecx
            jge L0051152a
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00511534
    L0051152a:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00511534:
            cmp eax, 0x10e
            jle L0051154c
            fld dword ptr [eax*4 + gMatchData_00660f60]
            fxch st(1)
            fdiv st(0), st(1)
            fxch st(1)
            fstp st(0)
            pop esi
            ret
    L0051154c:
            cmp eax, 0xb4
            jle L0051156f
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            fxch st(1)
            fdiv st(0), st(1)
            fxch st(1)
            fstp st(0)
            pop esi
            ret
    L0051156f:
            cmp eax, 0x5a
            jle L00511587
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            fxch st(1)
            fdiv st(0), st(1)
            fxch st(1)
            fstp st(0)
            pop esi
            ret
    L00511587:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            pop esi
            _emit 0xd9
        _emit 0x02
            fxch st(1)
            fdiv st(0), st(1)
            fxch st(1)
            fstp st(0)
            ret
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
