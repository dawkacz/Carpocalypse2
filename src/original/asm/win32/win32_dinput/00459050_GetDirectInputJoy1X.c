/* Original assembly of GetDirectInputJoy1X. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459050
int C2_NAKED C2_HOOK_FASTCALL GetDirectInputJoy1X(void) {
    __asm {
            mov eax, dword ptr [gJoystick_index]
            sub esp, 0x54
            cmp eax, -1
            push esi
            jne L00459065
            or eax, eax
            pop esi
            add esp, 0x54
            ret
    L00459065:
            mov eax, dword ptr [eax*4 + gDirectInputJoystickDevices]
            test eax, eax
            jne L00459078
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459078:
            mov ecx, dword ptr [gINT_00595f98]
            test ecx, ecx
            jne L0045908a
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L0045908a:
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x64]
            test eax, eax
            je L00459244
            cmp eax, 0x8007001e
            jne L00459163
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L0045913d
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L0045913d
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            test eax, eax
            jne L004590e0
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00459140
    L004590e0:
            cmp eax, 1
            jne L004590fa
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00459140
    L004590fa:
            cmp eax, 0x80070057
            jne L00459113
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459140
    L00459113:
            cmp eax, 0x80070005
            push esi
            jne L0045912c
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459140
    L0045912c:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459140
    L0045913d:
            or eax, 0xffffffff
    L00459140:
            test eax, eax
            jne L00459324
            mov eax, dword ptr [gJoystick_index]
            push eax
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459163:
            cmp eax, 0x8007000c
            jne L0045922f
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459208
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459208
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L004591ab
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L0045920b
    L004591ab:
            cmp eax, 1
            jne L004591c5
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L0045920b
    L004591c5:
            cmp eax, 0x80070057
            jne L004591de
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045920b
    L004591de:
            cmp eax, 0x80070005
            push esi
            jne L004591f7
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045920b
    L004591f7:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045920b
    L00459208:
            or eax, 0xffffffff
    L0045920b:
            test eax, eax
            jne L00459324
            mov edx, dword ptr [gJoystick_index]
            push edx
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L0045922f:
            push offset gMatchFloat_005960f0
            call dr_dprintf
            add esp, 4
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459244:
            mov eax, dword ptr [gJoystick_index]
            lea edx, [esp + 8]
            push edx
            push 0x50
            mov eax, dword ptr [eax*4 + gDirectInputJoystickDevices]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x24]
            mov esi, eax
            test esi, esi
            je L0045932c
            push offset gMatchFloat_005960d4
            call dr_dprintf
            add esp, 4
            cmp esi, 0x8007001e
            jne L00459324
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459324
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459324
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L004592c2
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L004592c2:
            cmp eax, 1
            jne L004592dd
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L004592dd:
            cmp eax, 0x80070057
            jne L004592fa
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L004592fa:
            cmp eax, 0x80070005
            push esi
            jne L00459317
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459317:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
    L00459324:
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L0045932c:
            mov edx, dword ptr [esp + 8]
            add edx, 0xffff8001
            mov dword ptr [esp + 4], edx
            fild dword ptr [esp + 4]
            fmul dword ptr [gJoystick_x_steering]
            fsub dword ptr [gMatchFloat_00589f6c]
            call _ftol
            cmp eax, 0xffff
            jle L00459360
            mov eax, 0xffff
            pop esi
            add esp, 0x54
            ret
    L00459360:
            test eax, eax
            jge L00459366
            xor eax, eax
    L00459366:
            pop esi
            add esp, 0x54
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
