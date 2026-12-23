/* Original assembly of PDShutdownSystem. win32.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051c110
C2_NORETURN void C2_NAKED C2_HOOK_FASTCALL PDShutdownSystem(void) {
    __asm {
            _emit 0xa1
        _emit 0xd8
        _emit 0xd4
        _emit 0x6a
        _emit 0x00
            push esi
            xor esi, esi
            push edi
            _emit 0x8b
        _emit 0x3d
        _emit 0x5c
        _emit 0x90
        _emit 0x58
        _emit 0x00
            cmp eax, esi
            mov dword ptr [gBack_screen], esi
            jne L0051c259
            push offset gMatchFloat_00662c74
            _emit 0xc7
        _emit 0x05
        _emit 0xd8
        _emit 0xd4
        _emit 0x6a
        _emit 0x00
        _emit 0x01
        _emit 0x00
        _emit 0x00
        _emit 0x00
            call dr_dprintf
            add esp, 4
            call SSDXStop
            call SSDXRelease
            mov eax, dword ptr [gDirectInputDevice]
            cmp eax, esi
            je L0051c16e
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x20]
            mov eax, dword ptr [gDirectInputDevice]
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 8]
            mov dword ptr [gDirectInputDevice], esi
    L0051c16e:
            mov eax, dword ptr [gDirectInput]
            cmp eax, esi
            je L0051c183
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 8]
            mov dword ptr [gDirectInput], esi
    L0051c183:
            push 1
            _emit 0xff
        _emit 0x15
        _emit 0xd4
        _emit 0x91
        _emit 0x58
        _emit 0x00
            cmp dword ptr [gHWnd], esi
            je L0051c1bb
            push offset gMatchFloat_00662c5c
            call dr_dprintf
            mov edx, dword ptr [gHWnd]
            add esp, 4
            push 0x414
            push 0x40
            push 0x40
            push -0x64
            push -0x64
            push esi
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0x1c
        _emit 0x92
        _emit 0x58
        _emit 0x00
    L0051c1bb:
            push offset gMatchData_00662c44
            call dr_dprintf
            add esp, 4
            call SDL3ServiceMessages
            push offset gMatchFloat_00662c18
            call dr_dprintf
            add esp, 4
            push esi
            push 1
            push 0x18
            push 0xffff
            _emit 0xff
        _emit 0x15
        _emit 0x14
        _emit 0x92
        _emit 0x58
        _emit 0x00
            cmp dword ptr [gIsFatalError], esi
            je L0051c212
            push offset gMatchFloat_00662bfc
            call dr_dprintf
            add esp, 4
            push 0x10
            push offset gMatchFloat_00662be4
            push offset gFatalErrorMessage
            push esi
            _emit 0xff
        _emit 0x15
        _emit 0xdc
        _emit 0x91
        _emit 0x58
        _emit 0x00
    L0051c212:
            cmp dword ptr [gHWnd], esi
            je L0051c239
            push offset gMatchData_00662bcc
            call dr_dprintf
            mov eax, dword ptr [gHWnd]
            add esp, 4
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xfc
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov dword ptr [gHWnd], esi
    L0051c239:
            push offset gMatchFloat_00662bb0
            call dr_dprintf
            add esp, 4
            call CloseDiagnostics
            call CloseGlobalPackedFile
            mov ecx, dword ptr [gExit_code]
            push ecx
            call edi
    L0051c259:
            call CloseGlobalPackedFile
            push 0x2be
            call edi
            pop edi
            pop esi
            ret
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
