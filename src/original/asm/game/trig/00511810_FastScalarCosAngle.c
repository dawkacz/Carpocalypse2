/* Original assembly of FastScalarCosAngle. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00511810
br_scalar C2_NAKED C2_HOOK_FASTCALL FastScalarCosAngle(br_angle pBR_angle) {
    __asm {
            push ecx
            mov word ptr [esp], cx
            mov eax, dword ptr [esp]
            and eax, 0xffff
            mov dword ptr [esp], eax
            _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
            _emit 0xdc
        _emit 0x0d
        _emit 0x18
        _emit 0xb2
        _emit 0x58
        _emit 0x00
            call _ftol
            test eax, eax
            jge L00511846
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00511850
    L00511846:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00511850:
            cmp eax, 0x10e
            jle L00511860
            fld dword ptr [eax*4 + gMatchData_00660f60]
            pop ecx
            ret
    L00511860:
            cmp eax, 0xb4
            jle L0051187b
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            pop ecx
            ret
    L0051187b:
            cmp eax, 0x5a
            jle L0051188b
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            pop ecx
            ret
    L0051188b:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
            pop ecx
            ret
            nop
            nop
            nop
    }
}
