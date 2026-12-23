/* Original assembly of FastScalarTan. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00511690
br_scalar C2_NAKED C2_HOOK_FASTCALL FastScalarTan(int pAngle_in_degrees) {
    __asm {
            test ecx, ecx
            push esi
            mov eax, ecx
            jge L005116a7
            neg eax
            cdq
            mov esi, 0x168
            idiv esi
            mov eax, esi
            sub eax, edx
            jmp L005116b1
    L005116a7:
            cdq
            mov esi, 0x168
            idiv esi
            mov eax, edx
    L005116b1:
            cmp eax, 0x10e
            jle L005116c8
            shl eax, 2
            mov edx, 0x661938
            sub edx, eax
            _emit 0xd9
        _emit 0x02
            fchs
            jmp L005116f4
    L005116c8:
            cmp eax, 0xb4
            jle L005116da
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L005116f4
    L005116da:
            cmp eax, 0x5a
            jle L005116ed
            shl eax, 2
            mov edx, offset gFloat_sine_table+0x2d0
            sub edx, eax
            _emit 0xd9
        _emit 0x02
            jmp L005116f4
    L005116ed:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L005116f4:
            test ecx, ecx
            mov eax, ecx
            jge L0051170a
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00511714
    L0051170a:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00511714:
            cmp eax, 0x10e
            jle L0051172a
            fld dword ptr [eax*4 + gMatchData_00660f60]
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
            pop esi
            ret
    L0051172a:
            cmp eax, 0xb4
            jle L0051174b
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
            pop esi
            ret
    L0051174b:
            cmp eax, 0x5a
            jle L00511761
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
            pop esi
            ret
    L00511761:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            pop esi
            _emit 0xd9
        _emit 0x02
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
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
