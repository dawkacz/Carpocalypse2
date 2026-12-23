/* Original assembly of PDGetJoystickButtonStates. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459690
tU32 C2_NAKED C2_HOOK_FASTCALL PDGetJoystickButtonStates(void) {
    __asm {
            mov eax, dword ptr [gJoystick_index]
            sub esp, 0x50
            cmp eax, -1
            push esi
            jne L004596a5
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L004596a5:
            mov eax, dword ptr [eax*4 + gDirectInputJoystickDevices]
            test eax, eax
            jne L004596b5
            pop esi
            add esp, 0x50
            ret
    L004596b5:
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x64]
            test eax, eax
            jge L0045986c
            cmp eax, 0x8007001e
            jne L0045978d
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459768
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459768
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            test eax, eax
            jne L0045970b
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L0045976b
    L0045970b:
            cmp eax, 1
            jne L00459725
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L0045976b
    L00459725:
            cmp eax, 0x80070057
            jne L0045973e
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045976b
    L0045973e:
            cmp eax, 0x80070005
            push esi
            jne L00459757
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045976b
    L00459757:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045976b
    L00459768:
            or eax, 0xffffffff
    L0045976b:
            test eax, eax
            jne L00459944
            mov eax, dword ptr [gJoystick_index]
            push eax
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L0045978d:
            cmp eax, 0x8007000c
            jne L00459858
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459832
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459832
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L004597d5
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00459835
    L004597d5:
            cmp eax, 1
            jne L004597ef
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00459835
    L004597ef:
            cmp eax, 0x80070057
            jne L00459808
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459835
    L00459808:
            cmp eax, 0x80070005
            push esi
            jne L00459821
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459835
    L00459821:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459835
    L00459832:
            or eax, 0xffffffff
    L00459835:
            test eax, eax
            jne L00459944
            mov edx, dword ptr [gJoystick_index]
            push edx
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L00459858:
            push offset gMatchFloat_005960f0
            call dr_dprintf
            add esp, 4
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L0045986c:
            mov eax, dword ptr [gJoystick_index]
            lea edx, [esp + 4]
            push edx
            push 0x50
            mov eax, dword ptr [eax*4 + gDirectInputJoystickDevices]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x24]
            mov esi, eax
            test esi, esi
            jge L0045994b
            push offset gMatchFloat_005960d4
            call dr_dprintf
            add esp, 4
            cmp esi, 0x8007001e
            jne L00459944
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459944
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459944
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L004598e5
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L004598e5:
            cmp eax, 1
            jne L004598ff
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L004598ff:
            cmp eax, 0x80070057
            jne L0045991b
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L0045991b:
            cmp eax, 0x80070005
            push esi
            jne L00459937
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L00459937:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
    L00459944:
            xor eax, eax
            pop esi
            add esp, 0x50
            ret
    L0045994b:
            xor eax, eax
            xor ecx, ecx
            mov dl, 0x80
    L00459951:
            test byte ptr [esp + ecx + 0x34], dl
            je L00459960
            mov esi, 1
            shl esi, cl
            or eax, esi
    L00459960:
            inc ecx
            cmp ecx, 0x20
            jl L00459951
            pop esi
            add esp, 0x50
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
