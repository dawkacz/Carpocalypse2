/* Original assembly of BrIsAlpha. brstdlib.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053f2d0
br_boolean C2_NAKED C2_HOOK_CDECL BrIsAlpha(int c) {
    __asm {
            _emit 0x83
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
        _emit 0x01
            jle L0053f2ec
            mov eax, dword ptr [esp + 4]
            push 0x103
            push eax
            call _isctype
            add esp, 8
            ret
    L0053f2ec:
            mov ecx, dword ptr [esp + 4]
            _emit 0x8b
        _emit 0x15
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            mov ax, word ptr [edx + ecx*2]
            and eax, 0x103
            ret
    }
}
