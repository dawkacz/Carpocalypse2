/* Original assembly of SetDirectInputDeviceRange. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00459b50
int C2_NAKED C2_HOOK_FASTCALL SetDirectInputDeviceRange(IDirectInputDevice2A* pDevice, LONG pMin, LONG pMax) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [esp + 0x1c]
            push esi
            mov dword ptr [esp + 0x14], edx
            mov esi, ecx
            lea edx, [esp + 4]
            mov dword ptr [esp + 4], 0x18
            mov ecx, dword ptr [esi]
            push edx
            push 4
            push esi
            mov dword ptr [esp + 0x14], 0x10
            mov dword ptr [esp + 0x1c], 1
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x18], 0
            call dword ptr [ecx + 0x18]
            test eax, eax
            jne L00459bac
            mov ecx, dword ptr [esi]
            lea edx, [esp + 4]
            push edx
            push 4
            push esi
            mov dword ptr [esp + 0x18], 4
            call dword ptr [ecx + 0x18]
            test eax, eax
            je L00459bc8
    L00459bac:
            push 0x596140
            call dr_dprintf
            mov eax, dword ptr [esi]
            add esp, 4
            push esi
            call dword ptr [eax + 8]
            xor eax, eax
            pop esi
            add esp, 0x18
            ret 4
    L00459bc8:
            mov eax, 1
            pop esi
            add esp, 0x18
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
            nop
            nop
            lea eax, [edx + edx*4]
            sub esp, 0x14
            lea eax, [eax + eax*4]
            push esi
            shl eax, 2
            cmp eax, 0x2710
            mov esi, ecx
            jbe L00459bfb
            mov eax, 0x2710
    L00459bfb:
            lea ecx, [esp + 4]
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esi]
            push ecx
            push 5
            push esi
            mov dword ptr [esp + 0x10], 0x14
            mov dword ptr [esp + 0x14], 0x10
            mov dword ptr [esp + 0x1c], 1
            mov dword ptr [esp + 0x18], 0
            call dword ptr [eax + 0x18]
            test eax, eax
            jne L00459c49
            mov eax, dword ptr [esi]
            lea ecx, [esp + 4]
            push ecx
            push 5
            push esi
            mov dword ptr [esp + 0x18], 4
            call dword ptr [eax + 0x18]
            test eax, eax
            je L00459c63
    L00459c49:
            push 0x596178
            call dr_dprintf
            mov edx, dword ptr [esi]
            add esp, 4
            push esi
            call dword ptr [edx + 8]
            xor eax, eax
            pop esi
            add esp, 0x14
            ret
    L00459c63:
            mov eax, 1
            pop esi
            add esp, 0x14
            ret
            nop
            nop
            nop
    }
}
