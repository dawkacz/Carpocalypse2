/* Original assembly of GetDirectInputJoy1Y. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459370
int C2_NAKED C2_HOOK_FASTCALL GetDirectInputJoy1Y(void) {
    __asm {
            mov eax, dword ptr [gJoystick_index]
            sub esp, 0x54
            cmp eax, -1
            push esi
            jne L00459385
            or eax, eax
            pop esi
            add esp, 0x54
            ret
    L00459385:
            mov eax, dword ptr [eax*4 + gDirectInputJoystickDevices]
            test eax, eax
            jne L00459398
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459398:
            mov ecx, dword ptr [gUNK_00595f9c]
            test ecx, ecx
            jne L004593aa
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L004593aa:
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x64]
            test eax, eax
            je L00459564
            cmp eax, 0x8007001e
            jne L00459483
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L0045945d
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L0045945d
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            test eax, eax
            jne L00459400
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00459460
    L00459400:
            cmp eax, 1
            jne L0045941a
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00459460
    L0045941a:
            cmp eax, 0x80070057
            jne L00459433
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459460
    L00459433:
            cmp eax, 0x80070005
            push esi
            jne L0045944c
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459460
    L0045944c:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00459460
    L0045945d:
            or eax, 0xffffffff
    L00459460:
            test eax, eax
            jne L00459644
            mov eax, dword ptr [gJoystick_index]
            push eax
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459483:
            cmp eax, 0x8007000c
            jne L0045954f
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459528
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459528
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L004594cb
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L0045952b
    L004594cb:
            cmp eax, 1
            jne L004594e5
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L0045952b
    L004594e5:
            cmp eax, 0x80070057
            jne L004594fe
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045952b
    L004594fe:
            cmp eax, 0x80070005
            push esi
            jne L00459517
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045952b
    L00459517:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L0045952b
    L00459528:
            or eax, 0xffffffff
    L0045952b:
            test eax, eax
            jne L00459644
            mov edx, dword ptr [gJoystick_index]
            push edx
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L0045954f:
            push offset gMatchFloat_005960f0
            call dr_dprintf
            add esp, 4
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459564:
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
            je L0045964c
            push offset gMatchFloat_005960d4
            call dr_dprintf
            add esp, 4
            cmp esi, 0x8007001e
            jne L00459644
            mov eax, dword ptr [gDirectInputJoystickHandle]
            mov esi, dword ptr [gJoystick_index]
            test eax, eax
            je L00459644
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00459644
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L004595e2
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L004595e2:
            cmp eax, 1
            jne L004595fd
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L004595fd:
            cmp eax, 0x80070057
            jne L0045961a
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L0045961a:
            cmp eax, 0x80070005
            push esi
            jne L00459637
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L00459637:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
    L00459644:
            or eax, 0xffffffff
            pop esi
            add esp, 0x54
            ret
    L0045964c:
            mov edx, dword ptr [esp + 0xc]
            add edx, 0xffff8001
            mov dword ptr [esp + 4], edx
            fild dword ptr [esp + 4]
            fmul dword ptr [gJoystick_y_throttle]
            fsub dword ptr [gMatchFloat_00589f6c]
            call _ftol
            cmp eax, 0xffff
            jle L00459680
            mov eax, 0xffff
            pop esi
            add esp, 0x54
            ret
    L00459680:
            test eax, eax
            jge L00459686
            xor eax, eax
    L00459686:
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
