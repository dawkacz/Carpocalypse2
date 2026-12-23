/* Original assembly of FastFloatCos. trig.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00511440
float C2_NAKED C2_HOOK_FASTCALL FastFloatCos(int pAngle_in_degrees) {
    __asm {
            mov eax, ecx
            test eax, eax
            jge L00511456
            neg eax
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, ecx
            sub eax, edx
            jmp L00511460
    L00511456:
            cdq
            mov ecx, 0x168
            idiv ecx
            mov eax, edx
    L00511460:
            cmp eax, 0x10e
            jle L0051146f
            fld dword ptr [eax*4 + gMatchData_00660f60]
            ret
    L0051146f:
            cmp eax, 0xb4
            jle L00511489
            lea edx, [eax*4]
            mov eax, offset gTrig_006617d0
            sub eax, edx
            _emit 0xd9
        _emit 0x00
            fchs
            ret
    L00511489:
            cmp eax, 0x5a
            jle L00511498
            fld dword ptr [eax*4 + gMatchString_00661230]
            fchs
            ret
    L00511498:
            lea ecx, [eax*4]
            mov edx, offset gFloat_sine_table+0x168
            sub edx, ecx
            _emit 0xd9
        _emit 0x02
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
