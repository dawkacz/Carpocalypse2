/* Original assembly of PDInitJoysticks. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004575b0
void C2_NAKED C2_HOOK_FASTCALL PDInitJoysticks(void) {
    __asm {
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            push ebx
            xor ebx, ebx
            push esi
            cmp eax, ebx
            push edi
            jne L00457713
            mov eax, dword ptr [gDirectInputJoystickHandle]
            cmp eax, ebx
            jne L0045763f
            mov ecx, 0x10
            xor eax, eax
            mov edi, offset gDirectInputJoystickDevices
            mov edx, offset gDirectInputJoystickInfos+0x4
            rep stosd
    L004575de:
            mov dword ptr [edx - 4], ebx
            mov dword ptr [edx], ebx
            mov dword ptr [edx + 4], ebx
            mov byte ptr [edx + 8], bl
            mov dword ptr [edx + 0x5c], ebx
            mov dword ptr [edx + 0x60], ebx
            add edx, 0x68
            cmp edx, offset gMatchData_0079e044
            jl L004575de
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
            je L00457713
            mov dword ptr [gDirectInputJoystickEnumerated], ebx
    L0045763f:
            cmp dword ptr [gDirectInputJoystickEnumerated], ebx
            jne L00457713
            mov ecx, dword ptr [gCountEnumeratedJoystickDinputDevices]
            mov dword ptr [gDirectInputJoystickEnumerated], 1
            cmp ecx, ebx
            jne L0045766f
            mov ecx, dword ptr [eax]
            push 1
            push eax
            push offset Win32DInputJoystickEnum
            push 4
            push eax
            call dword ptr [ecx + 0x10]
    L0045766f:
            cmp dword ptr [gCountEnumeratedJoystickDinputDevices], ebx
            je L004576f2
            xor esi, esi
            mov edi, offset gDirectInputJoystickDevices
    L0045767e:
            push ebx
            xor edx, edx
            mov ecx, esi
            call JoystickDInputGetInfo
            cmp dword ptr [gDirectInputJoystickHandle], ebx
            je L004576e0
            mov eax, dword ptr [edi]
            cmp eax, ebx
            je L004576e0
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            cmp eax, ebx
            jne L004576a8
            push esi
            push offset gMatchData_0059602c
            jmp L004576d8
    L004576a8:
            cmp eax, 1
            jne L004576b5
            push esi
            push offset gMatchData_0059600c
            jmp L004576d8
    L004576b5:
            cmp eax, 0x80070057
            jne L004576c4
            push esi
            push offset gMatchData_00595fec
            jmp L004576d8
    L004576c4:
            cmp eax, 0x80070005
            push esi
            jne L004576d3
            push offset gMatchData_00595fc8
            jmp L004576d8
    L004576d3:
            push offset gMatchFloat_00595fa0
    L004576d8:
            call dr_dprintf
            add esp, 8
    L004576e0:
            add edi, 4
            inc esi
            cmp edi, offset gDirectInputEffects
            jl L0045767e
            mov dword ptr [gJoystick_index], ebx
    L004576f2:
            cmp dword ptr [gJoystick_index], ebx
            jl L00457713
            call InitForceFeedback
            test eax, eax
            je L00457713
            mov ecx, dword ptr [gJoystick_index]
            call ResetDInputJoystickFFB
            call RegisterJoystickFFBForces
    L00457713:
            cmp dword ptr [gJoystickFFB], ebx
            je L0045774f
            xor edi, edi
            mov esi, offset gDirectInputJoystickDevices
    L00457722:
            mov eax, dword ptr [esi]
            cmp eax, ebx
            je L00457743
            mov edx, 1
            mov ecx, edi
            shl edx, cl
            mov ecx, dword ptr [gJoystickFFB]
            test edx, ecx
            je L00457743
            mov edx, dword ptr [eax]
            push 1
            push eax
            call dword ptr [edx + 0x58]
    L00457743:
            add esi, 4
            inc edi
            cmp esi, offset gDirectInputEffects
            jl L00457722
    L0045774f:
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
            nop
            nop
            nop
            nop
    }
}
