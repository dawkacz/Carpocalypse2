/* Original assembly of CloseDInputJoysticks. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459970
void C2_NAKED C2_HOOK_FASTCALL CloseDInputJoysticks(void) {
    __asm {
            mov eax, dword ptr [gDirectInputJoystickHandle]
            test eax, eax
            je L004599ba
            push esi
            mov esi, offset gDirectInputJoystickDevices
    L0045997f:
            mov eax, dword ptr [esi]
            test eax, eax
            je L00459999
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x20]
            mov eax, dword ptr [esi]
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 8]
            mov dword ptr [esi], 0
    L00459999:
            add esi, 4
            cmp esi, offset gDirectInputEffects
            jl L0045997f
            mov eax, dword ptr [gDirectInputJoystickHandle]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 8]
            mov dword ptr [gDirectInputJoystickHandle], 0
            pop esi
    L004599ba:
            mov dword ptr [gJoystickFFB], 0
            mov dword ptr [gCountEnumeratedJoystickDinputDevices], 0
            ret
            nop
    }
}
