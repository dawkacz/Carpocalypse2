/* Original assembly of ControlBoundFunkGroovePlus. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004748e0
float C2_NAKED C2_HOOK_FAKE_THISCALL ControlBoundFunkGroovePlus(int pSlot_number, undefined4 pArg2, float pValue) {
    __asm {
            push esi
            mov esi, ecx
            test esi, esi
            push edi
            jge L004748f3
            fld dword ptr ds:[0x58a118]
            pop edi
            pop esi
            ret 4
    L004748f3:
            cmp esi, 0x5a0
            jl L00474905
            push 0x49
            call FatalError
            add esp, 4
    L00474905:
            mov al, byte ptr [esi*8 + 0x688b34]
            test al, al
            jne L00474938
            mov edi, dword ptr [esi*8 + gGroove_funk_bindings]
            fld dword ptr [esp + 0xc]
            _emit 0xd8
        _emit 0x07
            fld qword ptr ds:[0x58a120]
            _emit 0xe8
        _emit 0xa2
        _emit 0x22
        _emit 0x10
        _emit 0x00
            _emit 0xd9
        _emit 0x1f
            mov eax, dword ptr [esi*8 + gGroove_funk_bindings]
            _emit 0xd9
        _emit 0x00
            pop edi
            pop esi
            ret 4
    L00474938:
            mov ecx, dword ptr [esi*8 + gGroove_funk_bindings]
            pop edi
            pop esi
            _emit 0xd9
        _emit 0x01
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
    }
}
