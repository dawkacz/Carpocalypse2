/* Original assembly of PDSetKeysFromJoystick. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0045b360
void C2_NAKED C2_HOOK_FASTCALL PDSetKeysFromJoystick(int *keys) {
    __asm {
            mov eax, dword ptr [gJoystick_index]
            push esi
            push edi
            cmp eax, -1
            mov edi, ecx
            je L0045b3a1
            call PDGetJoystickButtonStates
            mov esi, eax
            call PDGetCurrentJoystickData
            test eax, eax
            je L0045b3a1
            xor ecx, ecx
            lea eax, [edi + 0x1ac]
    L0045b386:
            mov edx, 1
            shl edx, cl
            and edx, esi
            neg edx
            sbb edx, edx
            add eax, 4
            neg edx
            mov dword ptr [eax - 4], edx
            inc ecx
            cmp ecx, 0x20
            jl L0045b386
    L0045b3a1:
            pop edi
            pop esi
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
    }
}
