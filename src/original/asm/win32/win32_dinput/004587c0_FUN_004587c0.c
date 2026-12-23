/* Original assembly of FUN_004587c0. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004587c0
void C2_NAKED C2_HOOK_FASTCALL FUN_004587c0(void) {
    __asm {
            mov eax, dword ptr [gDirectInputJoystickHandle]
            push ebx
            xor ebx, ebx
            cmp eax, ebx
            jne L0045882f
            push edi
            mov ecx, 0x10
            xor eax, eax
            mov edi, offset gDirectInputJoystickDevices
            mov edx, offset gDirectInputJoystickInfos+0x4
            rep stosd
    L004587e0:
            mov dword ptr [edx - 4], ebx
            mov dword ptr [edx], ebx
            mov dword ptr [edx + 4], ebx
            mov byte ptr [edx + 8], bl
            mov dword ptr [edx + 0x5c], ebx
            mov dword ptr [edx + 0x60], ebx
            add edx, 0x68
            cmp edx, offset gMatchData_0079e044
            jl L004587e0
            push ebx
            mov ecx, 0x1e
            xor eax, eax
            mov edi, offset gDirectInputEffects
            push offset gDirectInputJoystickHandle
            push 0x500
            rep stosd
            push ebx
            mov dword ptr [gJoystickFFB], ebx
            mov dword ptr [gCountEnumeratedJoystickDinputDevices], ebx
            _emit 0xff
        _emit 0x15
        _emit 0x98
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push eax
            call DirectInputCreateA
            pop edi
    L0045882f:
            pop ebx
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
            mov eax, dword ptr [ecx*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00458851
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x20]
    L00458851:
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
    }
}
