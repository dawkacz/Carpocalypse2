/* Original assembly of JoystickDInputGetInfo. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004589d0
C2_NAKED tDirectInputJoystickInfo* C2_HOOK_FASTCALL JoystickDInputGetInfo(int pJoystickIndex, tU32* pButtonMask, tU32* pAxisMask) {
    __asm {
            sub esp, 0x194
            push ebx
            push ebp
            push esi
            xor eax, eax
            xor esi, esi
            mov ebx, ecx
            mov dword ptr [esp + 0x30], eax
            cmp edx, esi
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x20], 4
            mov dword ptr [esp + 0x24], 8
            mov dword ptr [esp + 0x28], 0xc
            mov dword ptr [esp + 0x2c], 0x18
            mov dword ptr [esp + 0x30], 0x1c
            mov dword ptr [esp + 0x38], eax
            je L00458a22
            mov dword ptr [edx], esi
    L00458a22:
            mov eax, dword ptr [esp + 0x1a8]
            cmp eax, esi
            je L00458a2f
            mov dword ptr [eax], esi
    L00458a2f:
            mov ecx, dword ptr [gDirectInputJoystickHandle]
            cmp ecx, esi
            jne L00458ab4
            mov ecx, 0x10
            xor eax, eax
            mov edi, offset gDirectInputJoystickDevices
            mov edx, offset gDirectInputJoystickInfos+0x4
            rep stosd
    L00458a4c:
            mov dword ptr [edx - 4], esi
            mov dword ptr [edx], esi
            mov dword ptr [edx + 4], esi
            mov byte ptr [edx + 8], 0
            mov dword ptr [edx + 0x5c], esi
            mov dword ptr [edx + 0x60], esi
            add edx, 0x68
            cmp edx, offset gMatchData_0079e044
            jl L00458a4c
            push esi
            mov ecx, 0x1e
            xor eax, eax
            mov edi, offset gDirectInputEffects
            push offset gDirectInputJoystickHandle
            push 0x500
            rep stosd
            push esi
            mov dword ptr [gJoystickFFB], esi
            mov dword ptr [gCountEnumeratedJoystickDinputDevices], esi
            _emit 0xff
        _emit 0x15
        _emit 0x98
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push eax
            call DirectInputCreateA
            mov ecx, dword ptr [gDirectInputJoystickHandle]
            cmp ecx, esi
            jne L00458ab4
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x194
            ret 4
    L00458ab4:
            mov eax, dword ptr [ebx*4 + gDirectInputJoystickDevices]
            cmp eax, esi
            jne L00458ace
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x194
            ret 4
    L00458ace:
            cmp ecx, esi
            je L00458b1c
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            cmp eax, esi
            jne L00458ae4
            push ebx
            push offset gMatchData_0059602c
            jmp L00458b14
    L00458ae4:
            cmp eax, 1
            jne L00458af1
            push ebx
            push offset gMatchData_0059600c
            jmp L00458b14
    L00458af1:
            cmp eax, 0x80070057
            jne L00458b00
            push ebx
            push offset gMatchData_00595fec
            jmp L00458b14
    L00458b00:
            cmp eax, 0x80070005
            push ebx
            jne L00458b0f
            push offset gMatchData_00595fc8
            jmp L00458b14
    L00458b0f:
            push offset gMatchFloat_00595fa0
    L00458b14:
            call dr_dprintf
            add esp, 8
    L00458b1c:
            lea edx, [ebx + ebx*2]
            lea edi, [ebx + edx*4]
            shl edi, 3
            mov eax, dword ptr [edi + gDirectInputJoystickInfos]
            lea ebp, [edi + gDirectInputJoystickInfos]
            cmp eax, esi
            jne L00458c7a
            cmp dword ptr [edi + gDirectInputJoystickInfos+0x4], esi
            jne L00458c7a
            mov eax, dword ptr [ebx*4 + gDirectInputJoystickDevices]
            lea edx, [esp + 0x3c]
            mov dword ptr [esp + 0x3c], 0x2c
            push edx
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0xc]
            test eax, eax
            je L00458b72
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x194
            ret 4
    L00458b72:
            mov eax, dword ptr [esp + 0x40]
            test ah, 1
            je L00458b8a
            mov eax, 1
            mov ecx, ebx
            shl eax, cl
            or dword ptr [gJoystickFFB], eax
    L00458b8a:
            mov eax, dword ptr [esp + 0x4c]
            mov dword ptr [esp + 0x68], 0x13c
            test eax, eax
            mov dword ptr [edi + gDirectInputJoystickInfos+0x5c], eax
            mov dword ptr [esp + 0x10], esi
            jbe L00458bf3
    L00458ba4:
            cmp esi, 0x20
            jae L00458bf3
            mov eax, dword ptr [ebx*4 + gDirectInputJoystickDevices]
            lea edx, [esi + 0x30]
            push 1
            push edx
            mov ecx, dword ptr [eax]
            lea edx, [esp + 0x70]
            push edx
            push eax
            call dword ptr [ecx + 0x38]
            test eax, eax
            jne L00458be6
            mov eax, 1
            mov ecx, esi
            shl eax, cl
            mov ecx, dword ptr [ebp]
            or ecx, eax
            mov dword ptr [ebp], ecx
            mov eax, ecx
            mov ecx, dword ptr [esp + 0x14]
            test ecx, ecx
            je L00458be2
            mov dword ptr [ecx], eax
    L00458be2:
            inc dword ptr [esp + 0x10]
    L00458be6:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x4c]
            inc esi
            cmp ecx, eax
            jb L00458ba4
    L00458bf3:
            mov eax, dword ptr [esp + 0x48]
            xor esi, esi
            cmp eax, esi
            mov dword ptr [esp + 0x10], esi
            jbe L00458c97
            lea ebx, [esp + 0x1c]
    L00458c09:
            cmp esi, 8
            jae L00458c97
            mov edx, dword ptr [esp + 0x18]
            push 1
            mov eax, dword ptr [edx*4 + gDirectInputJoystickDevices]
            mov edx, dword ptr [ebx]
            push edx
            lea edx, [esp + 0x70]
            mov ecx, dword ptr [eax]
            push edx
            push eax
            call dword ptr [ecx + 0x38]
            test eax, eax
            jne L00458c5b
            mov eax, 1
            mov ecx, esi
            shl eax, cl
            mov ecx, dword ptr [edi + gDirectInputJoystickInfos+0x4]
            or ecx, eax
            mov dword ptr [edi + gDirectInputJoystickInfos+0x4], ecx
            mov eax, ecx
            mov ecx, dword ptr [esp + 0x1a8]
            test ecx, ecx
            je L00458c57
            mov dword ptr [ecx], eax
    L00458c57:
            inc dword ptr [esp + 0x10]
    L00458c5b:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x48]
            inc esi
            add ebx, 4
            cmp ecx, eax
            jb L00458c09
            mov eax, ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x194
            ret 4
    L00458c7a:
            mov ecx, dword ptr [esp + 0x14]
            cmp ecx, esi
            je L00458c84
            mov dword ptr [ecx], eax
    L00458c84:
            mov eax, dword ptr [esp + 0x1a8]
            cmp eax, esi
            je L00458c97
            mov edx, dword ptr [edi + gDirectInputJoystickInfos+0x4]
            mov dword ptr [eax], edx
    L00458c97:
            pop edi
            mov eax, ebp
            pop esi
            pop ebp
            pop ebx
            add esp, 0x194
            ret 4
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
            mov eax, dword ptr [gDirectInputJoystickHandle]
            push esi
            test eax, eax
            mov esi, ecx
            je L00458d47
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00458d47
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
            test eax, eax
            jne L00458cea
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            pop esi
            ret
    L00458cea:
            cmp eax, 1
            jne L00458d04
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            pop esi
            ret
    L00458d04:
            cmp eax, 0x80070057
            jne L00458d1d
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            ret
    L00458d1d:
            cmp eax, 0x80070005
            push esi
            jne L00458d36
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            ret
    L00458d36:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop esi
            ret
    L00458d47:
            or eax, 0xffffffff
            pop esi
            ret
            nop
            nop
            nop
            nop
            sub esp, 0x50
            push ebx
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            jne L00458d8c
            mov eax, dword ptr [esp + 0x78]
            test eax, eax
            je L00458d73
            mov dword ptr [eax], 0
    L00458d73:
            test edi, edi
            je L00458f81
            mov dword ptr [edi], 0
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458d8c:
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x64]
            test eax, eax
            je L00458ea0
            cmp eax, 0x8007001e
            jne L00458dc5
            mov eax, dword ptr [gDirectInputJoystickHandle]
            test eax, eax
            je L00458e64
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00458e64
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            jmp L00458dee
    L00458dc5:
            cmp eax, 0x8007000c
            jne L00458e88
            mov eax, dword ptr [gDirectInputJoystickHandle]
            test eax, eax
            je L00458e64
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00458e64
            mov ecx, dword ptr [eax]
            push eax
            call dword ptr [ecx + 0x1c]
    L00458dee:
            test eax, eax
            jne L00458e07
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00458e67
    L00458e07:
            cmp eax, 1
            jne L00458e21
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            mov eax, 1
            jmp L00458e67
    L00458e21:
            cmp eax, 0x80070057
            jne L00458e3a
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00458e67
    L00458e3a:
            cmp eax, 0x80070005
            push esi
            jne L00458e53
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00458e67
    L00458e53:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
            xor eax, eax
            jmp L00458e67
    L00458e64:
            or eax, 0xffffffff
    L00458e67:
            test eax, eax
            jne L00458f81
            push esi
            push offset gMatchFloat_0059610c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458e88:
            push offset gMatchFloat_005960f0
            call dr_dprintf
            add esp, 4
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458ea0:
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            lea ecx, [esp + 0xc]
            push ecx
            push 0x50
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x24]
            mov ebx, eax
            test ebx, ebx
            je L00458f8c
            push offset gMatchFloat_005960d4
            call dr_dprintf
            add esp, 4
            cmp ebx, 0x8007001e
            jne L00458f81
            mov eax, dword ptr [gDirectInputJoystickHandle]
            test eax, eax
            je L00458f81
            mov eax, dword ptr [esi*4 + gDirectInputJoystickDevices]
            test eax, eax
            je L00458f81
            mov edx, dword ptr [eax]
            push eax
            call dword ptr [edx + 0x1c]
            test eax, eax
            jne L00458f16
            push esi
            push offset gMatchData_0059602c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458f16:
            cmp eax, 1
            jne L00458f34
            push esi
            push offset gMatchData_0059600c
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458f34:
            cmp eax, 0x80070057
            jne L00458f54
            push esi
            push offset gMatchData_00595fec
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458f54:
            cmp eax, 0x80070005
            push esi
            jne L00458f74
            push offset gMatchData_00595fc8
            call dr_dprintf
            add esp, 8
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458f74:
            push offset gMatchFloat_00595fa0
            call dr_dprintf
            add esp, 8
    L00458f81:
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x50
            ret 0x1c
    L00458f8c:
            mov eax, dword ptr [esp + 0x60]
            test eax, eax
            je L00458fac
            mov ecx, dword ptr [gINT_00595f98]
            test ecx, ecx
            je L00458fa6
            mov ecx, dword ptr [esp + 0xc]
            mov dword ptr [eax], ecx
            jmp L00458fac
    L00458fa6:
            mov dword ptr [eax], 0xffffffff
    L00458fac:
            mov eax, dword ptr [esp + 0x64]
            test eax, eax
            je L00458fcc
            mov ecx, dword ptr [gUNK_00595f9c]
            test ecx, ecx
            je L00458fc6
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [eax], edx
            jmp L00458fcc
    L00458fc6:
            mov dword ptr [eax], 0xffffffff
    L00458fcc:
            mov eax, dword ptr [esp + 0x68]
            test eax, eax
            je L00458fda
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [eax], ecx
    L00458fda:
            mov eax, dword ptr [esp + 0x6c]
            test eax, eax
            je L00458fe8
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [eax], edx
    L00458fe8:
            mov eax, dword ptr [esp + 0x70]
            test eax, eax
            je L00458ff6
            mov ecx, dword ptr [esp + 0x24]
            mov dword ptr [eax], ecx
    L00458ff6:
            mov eax, dword ptr [esp + 0x74]
            test eax, eax
            je L00459004
            mov edx, dword ptr [esp + 0x28]
            mov dword ptr [eax], edx
    L00459004:
            mov eax, dword ptr [esp + 0x78]
            test eax, eax
            je L00459012
            mov ecx, dword ptr [esp + 0x2c]
            mov dword ptr [eax], ecx
    L00459012:
            test edi, edi
            je L00459039
            mov dword ptr [edi], 0
            xor ecx, ecx
            mov al, 0x80
    L00459020:
            test byte ptr [esp + ecx + 0x3c], al
            je L00459033
            mov esi, dword ptr [edi]
            mov edx, 1
            shl edx, cl
            or esi, edx
            mov dword ptr [edi], esi
    L00459033:
            inc ecx
            cmp ecx, 0x20
            jl L00459020
    L00459039:
            pop edi
            pop esi
            mov eax, 1
            pop ebx
            add esp, 0x50
            ret 0x1c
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
