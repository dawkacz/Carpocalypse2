/* Original assembly of Win32DInputJoystickEnum. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459c70
BOOL C2_NAKED C2_HOOK_STDCALL Win32DInputJoystickEnum(const DIDEVICEINSTANCEA* pDeviceInstance, void *pContext) {
    __asm {
            sub esp, 0x18
            push ebx
            push esi
            mov esi, dword ptr [esp + 0x24]
            push 0x50
            lea eax, [esi + 0x12c]
            push eax
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            lea ecx, [eax + eax*2]
            lea edx, [eax + ecx*4]
            lea eax, [edx*8 + gDirectInputJoystickInfos+0xc]
            push eax
            call strncpy
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            xor ebx, ebx
            add esp, 0xc
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            xor ecx, ecx
            shl eax, 3
            mov byte ptr [eax + gDirectInputJoystickInfos+0x5b], bl
            mov cl, byte ptr [esi + 0x25]
            and ecx, 0xff
            sub ecx, 4
            je L00459ce0
            sub ecx, 2
            je L00459cd4
            mov dword ptr [eax + gDirectInputJoystickInfos+0x8], 1
            jmp L00459cea
    L00459cd4:
            mov dword ptr [eax + gDirectInputJoystickInfos+0x8], 2
            jmp L00459cea
    L00459ce0:
            mov dword ptr [eax + gDirectInputJoystickInfos+0x8], 4
    L00459cea:
            mov eax, dword ptr [esp + 0x28]
            lea ecx, [esp + 0x24]
            push ebx
            add esi, 4
            mov edx, dword ptr [eax]
            push ecx
            push esi
            push eax
            call dword ptr [edx + 0xc]
            test eax, eax
            je L00459d1c
            push 0x596228
            call dr_dprintf
            add esp, 4
            mov eax, 1
            pop esi
            pop ebx
            add esp, 0x18
            ret 8
    L00459d1c:
            mov eax, dword ptr [esp + 0x24]
            push 0x54d310
            push eax
            mov edx, dword ptr [eax]
            call dword ptr [edx + 0x2c]
            test eax, eax
            je L00459d53
            push 0x5961fc
            call dr_dprintf
            mov eax, dword ptr [esp + 0x28]
            add esp, 4
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 8]
            mov eax, 1
            pop esi
            pop ebx
            add esp, 0x18
            ret 8
    L00459d53:
            mov ecx, dword ptr [gCountEnumeratedJoystickDinputDevices]
            mov eax, dword ptr [esp + 0x24]
            mov edx, dword ptr [eax]
            lea ecx, [ecx*4 + gDirectInputJoystickDevices]
            push ecx
            push offset IID_IDirectInputDevice2A
            push eax
            call dword ptr [edx]
            test eax, eax
            je L00459d97
            push 0x5961d4
            call dr_dprintf
            mov eax, dword ptr [esp + 0x28]
            add esp, 4
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 8]
            mov eax, 1
            pop esi
            pop ebx
            add esp, 0x18
            ret 8
    L00459d97:
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            mov eax, dword ptr [eax*4 + gDirectInputJoystickDevices]
            cmp eax, ebx
            je L00459dba
            mov edx, dword ptr [gHWnd]
            mov ecx, dword ptr [eax]
            push 9
            push edx
            push eax
            call dword ptr [ecx + 0x34]
            test eax, eax
            je L00459dd1
    L00459dba:
            push 0x5961b0
            call dr_dprintf
            add esp, 4
            xor eax, eax
            pop esi
            pop ebx
            add esp, 0x18
            ret 8
    L00459dd1:
            mov eax, dword ptr [esp + 0x24]
            lea edx, [esp + 8]
            push edx
            push 4
            mov ecx, dword ptr [eax]
            push eax
            mov esi, eax
            mov dword ptr [esp + 0x14], 0x18
            mov dword ptr [esp + 0x18], 0x10
            mov dword ptr [esp + 0x20], 1
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [esp + 0x28], 0xffff
            mov dword ptr [esp + 0x1c], ebx
            call dword ptr [ecx + 0x18]
            test eax, eax
            jne L00459e29
            mov ecx, dword ptr [esi]
            lea edx, [esp + 8]
            push edx
            push 4
            push esi
            mov dword ptr [esp + 0x1c], 4
            call dword ptr [ecx + 0x18]
            test eax, eax
            je L00459e3c
    L00459e29:
            push 0x596140
            call dr_dprintf
            mov eax, dword ptr [esi]
            add esp, 4
            push esi
            call dword ptr [eax + 8]
    L00459e3c:
            mov eax, dword ptr [esp + 0x24]
            lea edx, [esp + 8]
            push edx
            push 5
            mov ecx, dword ptr [eax]
            push eax
            mov esi, eax
            mov dword ptr [esp + 0x14], 0x14
            mov dword ptr [esp + 0x18], 0x10
            mov dword ptr [esp + 0x20], 1
            mov dword ptr [esp + 0x24], 0x3e8
            mov dword ptr [esp + 0x1c], ebx
            call dword ptr [ecx + 0x18]
            test eax, eax
            jne L00459e90
            mov ecx, dword ptr [esi]
            lea edx, [esp + 8]
            push edx
            push 5
            push esi
            mov dword ptr [esp + 0x1c], 4
            call dword ptr [ecx + 0x18]
            test eax, eax
            je L00459ea3
    L00459e90:
            push 0x596178
            call dr_dprintf
            mov eax, dword ptr [esi]
            add esp, 4
            push esi
            call dword ptr [eax + 8]
    L00459ea3:
            mov eax, dword ptr [esp + 0x24]
            push eax
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 8]
            mov eax, dword ptr [gCountEnumeratedJoystickDinputDevices]
            pop esi
            inc eax
            pop ebx
            mov dword ptr [gCountEnumeratedJoystickDinputDevices], eax
            mov eax, 1
            add esp, 0x18
            ret 8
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
