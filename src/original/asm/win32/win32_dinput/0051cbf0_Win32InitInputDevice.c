/* Original assembly of Win32InitInputDevice. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051cbf0
void C2_NAKED C2_HOOK_FASTCALL Win32InitInputDevice(void) {
    __asm {
            sub esp, 0x10
            mov ecx, dword ptr [gMatchFloat_0058b48c]
            mov eax, dword ptr [gMatchFloat_0058b488]
            mov edx, dword ptr [gMatchFloat_0058b490]
            mov dword ptr [esp + 4], ecx
            mov ecx, dword ptr [gHInstance]
            push 0
            mov dword ptr [esp + 4], eax
            mov eax, dword ptr [gMatchData_0058b494]
            push offset gDirectInput
            push 0x500
            push ecx
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x1c], eax
            call DirectInputCreateA
            test eax, eax
            je L0051ccaf
            push offset gMatchFloat_0066302c
            push 0x66242c
            call dr_dprintf
            mov ecx, offset gMatchFloat_0066302c
            add esp, 8
            mov edx, ecx
            mov eax, 0x676920
            test edx, edx
            jne L0051cc5c
            mov ecx, 0x662420
    L0051cc5c:
            mov edx, 0x676920
            test edx, edx
            jne L0051cc6a
            mov eax, 0x662414
    L0051cc6a:
            push eax
            push ecx
            push 0x66240c
            push offset gFatalErrorMessage
            mov dword ptr [gIsFatalError], 1
            call sprintf
            mov eax, dword ptr [gBack_screen]
            add esp, 0x10
            test eax, eax
            mov dword ptr [gExit_code], 0x2bc
            je L0051ce90
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L0051ce90
            jmp L0051ce86
    L0051ccaf:
            mov eax, dword ptr [gDirectInput]
            push 0
            lea edx, [esp + 4]
            push offset gDirectInputDevice
            mov ecx, dword ptr [eax]
            push edx
            push eax
            call dword ptr [ecx + 0xc]
            test eax, eax
            je L0051cd44
            push offset gMatchFloat_00663008
            push 0x66242c
            call dr_dprintf
            mov ecx, offset gMatchFloat_00663008
            add esp, 8
            mov edx, ecx
            mov eax, 0x676920
            test edx, edx
            jne L0051ccf1
            mov ecx, 0x662420
    L0051ccf1:
            mov edx, 0x676920
            test edx, edx
            jne L0051ccff
            mov eax, 0x662414
    L0051ccff:
            push eax
            push ecx
            push 0x66240c
            push offset gFatalErrorMessage
            mov dword ptr [gIsFatalError], 1
            call sprintf
            mov eax, dword ptr [gBack_screen]
            add esp, 0x10
            test eax, eax
            mov dword ptr [gExit_code], 0x2bc
            je L0051ce90
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L0051ce90
            jmp L0051ce86
    L0051cd44:
            mov eax, dword ptr [gDirectInputDevice]
            push 0x54e330
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x2c]
            test eax, eax
            je L0051cdfd
            push offset gMatchFloat_00662fe4
            push 0x66242c
            call dr_dprintf
            mov ecx, offset gMatchFloat_00662fe4
            add esp, 8
            mov edx, ecx
            mov eax, 0x676920
            test edx, edx
            jne L0051ce40
            mov edx, eax
            mov ecx, 0x662420
            test edx, edx
            jne L0051ce4e
            mov eax, 0x662414
            mov dword ptr [gIsFatalError], 1
            push eax
            push ecx
            push 0x66240c
            push offset gFatalErrorMessage
            call sprintf
            mov eax, dword ptr [gBack_screen]
            add esp, 0x10
            test eax, eax
            mov dword ptr [gExit_code], 0x2bc
            je L0051ce90
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L0051ce90
            mov ecx, 1
            call PossibleUnlock
            mov eax, dword ptr [gBr_initialized]
            test eax, eax
            je L0051ce9e
            call DRBrEnd
            call PDShutdownSystem
            xor eax, eax
            add esp, 0x10
            ret
    L0051cdfd:
            mov eax, dword ptr [gDirectInputDevice]
            mov edx, dword ptr [gHWnd]
            push 6
            push edx
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x34]
            test eax, eax
            je L0051cea9
            push offset gMatchFloat_00662fb0
            push 0x66242c
            call dr_dprintf
            mov ecx, offset gMatchFloat_00662fb0
            add esp, 8
            mov edx, ecx
            mov eax, 0x676920
            test edx, edx
            jne L0051ce40
            mov ecx, 0x662420
    L0051ce40:
            mov edx, 0x676920
            test edx, edx
            jne L0051ce4e
            mov eax, 0x662414
    L0051ce4e:
            push eax
            push ecx
            push 0x66240c
            push offset gFatalErrorMessage
            mov dword ptr [gIsFatalError], 1
            call sprintf
            mov eax, dword ptr [gBack_screen]
            add esp, 0x10
            test eax, eax
            mov dword ptr [gExit_code], 0x2bc
            je L0051ce90
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L0051ce90
    L0051ce86:
            mov ecx, 1
            call PossibleUnlock
    L0051ce90:
            mov eax, dword ptr [gBr_initialized]
            test eax, eax
            je L0051ce9e
            call DRBrEnd
    L0051ce9e:
            call PDShutdownSystem
            xor eax, eax
            add esp, 0x10
            ret
    L0051cea9:
            mov eax, dword ptr [gDirectInputDevice]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jge L0051cec6
            push eax
            push offset gMatchFloat_00662f84
            call dr_dprintf
            add esp, 8
    L0051cec6:
            call JoystickDInputBegin
            test eax, eax
            je L0051ced9
            call CollectJoystickButtonInfos
            call LoadJoystickPreferences
    L0051ced9:
            mov dword ptr [gJoystick_deadzone], 0x1f40
            mov eax, 1
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
    }
}
