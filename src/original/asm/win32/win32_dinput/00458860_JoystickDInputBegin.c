/* Original assembly of JoystickDInputBegin. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00458860
int C2_NAKED C2_HOOK_FASTCALL JoystickDInputBegin(void) {
    __asm {
            mov eax, dword ptr [gDirectInputJoystickHandle]
            push ebx
            xor ebx, ebx
            push esi
            cmp eax, ebx
            push edi
            jne L004588e4
            mov ecx, 0x10
            xor eax, eax
            mov edi, offset gDirectInputJoystickDevices
            mov edx, offset gDirectInputJoystickInfos+0x4
            rep stosd
    L00458881:
            mov dword ptr [edx - 4], ebx
            mov dword ptr [edx], ebx
            mov dword ptr [edx + 4], ebx
            mov byte ptr [edx + 8], bl
            mov dword ptr [edx + 0x5c], ebx
            mov dword ptr [edx + 0x60], ebx
            add edx, 0x68
            cmp edx, offset gMatchData_0079e044
            jl L00458881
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
            mov eax, dword ptr [gDirectInputJoystickHandle]
            cmp eax, ebx
            jne L004588de
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
    L004588de:
            mov dword ptr [gDirectInputJoystickEnumerated], ebx
    L004588e4:
            cmp dword ptr [gDirectInputJoystickEnumerated], ebx
            jne L004589be
            mov ecx, dword ptr [gCountEnumeratedJoystickDinputDevices]
            mov dword ptr [gDirectInputJoystickEnumerated], 1
            cmp ecx, ebx
            jne L00458914
            mov ecx, dword ptr [eax]
            push 1
            push eax
            push offset Win32DInputJoystickEnum
            push 4
            push eax
            call dword ptr [ecx + 0x10]
    L00458914:
            cmp dword ptr [gCountEnumeratedJoystickDinputDevices], ebx
            je L00458997
            xor esi, esi
            mov edi, offset gDirectInputJoystickDevices
    L00458923:
            push ebx
            xor edx, edx
            mov ecx, esi
            call JoystickDInputGetInfo
            cmp dword ptr [gDirectInputJoystickHandle], ebx
            je L00458985
            mov eax, dword ptr [edi]
            cmp eax, ebx
            je L00458985
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            cmp eax, ebx
            jne L0045894d
            push esi
            push offset gMatchData_0059602c
            jmp L0045897d
    L0045894d:
            cmp eax, 1
            jne L0045895a
            push esi
            push offset gMatchData_0059600c
            jmp L0045897d
    L0045895a:
            cmp eax, 0x80070057
            jne L00458969
            push esi
            push offset gMatchData_00595fec
            jmp L0045897d
    L00458969:
            cmp eax, 0x80070005
            push esi
            jne L00458978
            push offset gMatchData_00595fc8
            jmp L0045897d
    L00458978:
            push offset gMatchFloat_00595fa0
    L0045897d:
            call dr_dprintf
            add esp, 8
    L00458985:
            add edi, 4
            inc esi
            cmp edi, offset gDirectInputEffects
            jl L00458923
            mov dword ptr [gJoystick_index], ebx
    L00458997:
            cmp dword ptr [gJoystick_index], ebx
            jge L004589a5
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            ret
    L004589a5:
            call InitForceFeedback
            test eax, eax
            je L004589be
            mov ecx, dword ptr [gJoystick_index]
            call ResetDInputJoystickFFB
            call RegisterJoystickFFBForces
    L004589be:
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            pop edi
            pop esi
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
    }
}
