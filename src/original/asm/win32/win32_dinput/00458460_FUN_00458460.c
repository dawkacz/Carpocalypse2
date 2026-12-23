/* Original assembly of FUN_00458460. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00458460
void C2_NAKED C2_HOOK_FASTCALL FUN_00458460(void) {
    __asm {
            sub esp, 0x64
            mov ecx, dword ptr [gJoystick_index]
            push esi
            push offset gMatchString_005960a0
            lea edx, [esp + 0xc]
            mov dword ptr [esp + 8], 0x3d090
            mov dword ptr [esp + 0xc], 0
            mov dword ptr [esp + 0x10], 0x1388
            mov dword ptr [esp + 0x40], 0x7a120
            mov dword ptr [esp + 0x44], 0x3e8
            mov dword ptr [esp + 0x48], 0x2710
            mov dword ptr [esp + 0x50], 0xffffffff
            mov dword ptr [esp + 0x54], 0
            mov dword ptr [esp + 0x58], 0x5a
            call CreateDinputEffect
            mov esi, eax
            test esi, esi
            jl L0045850d
            push edi
            mov ecx, esi
            call StartDinputEffect
            _emit 0x8b
        _emit 0x3d
        _emit 0x94
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push 0x64
            call edi
            lea eax, [esp + 8]
            mov edx, 1
            push 0
            push 0
            push 0
            push 0
            push eax
            push 0
            mov ecx, esi
            call FUN_00458150
            mov ecx, esi
            call StartDinputEffect
            push 0x1f4
            call edi
            mov ecx, dword ptr [gJoystick_index]
            call ResetDInputJoystickFFB
            pop edi
    L0045850d:
            pop esi
            add esp, 0x64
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
            nop
    }
}
