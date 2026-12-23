/* Original assembly of FastScalarTanAngle. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005118a0
br_scalar C2_NAKED C2_HOOK_FASTCALL FastScalarTanAngle(br_angle pBR_angle) {
    __asm {
            push ecx
            mov word ptr [esp], cx
            push esi
            mov eax, dword ptr [esp + 4]
            and eax, 0xffff
            mov dword ptr [esp + 4], eax
            fild dword ptr [esp + 4]
            _emit 0xdc
        _emit 0x0d
        _emit 0x18
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            call _ftol
            mov ecx, eax
            test ecx, ecx
            jge L005118d9
            neg eax
            cdq
            mov esi, 0x168
            idiv esi
            mov eax, esi
            sub eax, edx
            jmp L005118e3
    L005118d9:
            cdq
            mov esi, 0x168
            idiv esi
            mov eax, edx
    L005118e3:
            cmp eax, 0x10e
            jle L005118fe
            lea edx, [eax*4]
            mov eax, 0x661938
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            jmp L0051192e
    L005118fe:
            cmp eax, 0xb4
            jle L00511910
            fld dword ptr [eax*4 + 0x6610c8]
            fchs
            jmp L0051192e
    L00511910:
            cmp eax, 0x5a
            jle L00511927
            lea edx, [eax*4]
            mov eax, offset gFloat_sine_table+0x2d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            jmp L0051192e
    L00511927:
            fld dword ptr [eax*4 + gFloat_sine_table]
    L0051192e:
            test ecx, ecx
            mov eax, ecx
            jge L00511944
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L0051194e
    L00511944:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L0051194e:
            cmp eax, 0x10e
            jle L00511965
            fld dword ptr [eax*4 + gMatchData_00660f60]
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
            pop esi
            pop ecx
            ret
    L00511965:
            cmp eax, 0xb4
            jle L00511987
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
            pop ecx
            ret
    L00511987:
            cmp eax, 0x5a
            jle L0051199e
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
            pop esi
            pop ecx
            ret
    L0051199e:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            pop esi
            _emit 0xd9
        _emit 0x02
            fld st(0)
            fdivp st(2), st(0)
            fstp st(0)
            pop ecx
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
    }
}
