/* Original assembly of DroneStateFuncStationaryPassive. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044ec50
void C2_NAKED C2_HOOK_FASTCALL DroneStateFuncStationaryPassive(tDrone_spec* pDrone, tDroneStateFuncState state) {
    __asm {
            mov eax, edx
            push esi
            dec eax
            mov esi, ecx
            jne L0044ece6
            push offset gMatchFloat_00594ce4
            call DoNotDprintf
            mov al, byte ptr [esi + 0x44]
            add esp, 4
            test al, al
            je L0044ec80
            mov eax, dword ptr [esi + 4]
            test byte ptr [eax + 0x2c], 4
            je L0044ece6
            mov al, byte ptr [esi + 0x45]
            test al, al
            jne L0044ece6
    L0044ec80:
            mov ecx, dword ptr [esi + 4]
            test byte ptr [ecx + 0x2c], 2
            je L0044ece6
            mov edx, dword ptr [esi + 0x38]
            mov eax, dword ptr [esi]
            push 1
            push edx
            push eax
            push 0x5948f8
            call DoNotDprintf
            mov eax, dword ptr [esi + 0x38]
            add esp, 0x10
            cmp eax, 1
            je L0044ece6
            mov eax, dword ptr [eax*4 + gDrone_state_functions]
            test eax, eax
            je L0044ecbb
            mov edx, 4
            mov ecx, esi
            call eax
    L0044ecbb:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [esi + 0x3c]
            mov eax, dword ptr [esi + 0x38]
            mov dword ptr [esi + 0x30], ecx
            mov dword ptr [esi + 0x40], edx
            mov dword ptr [esi + 0x3c], eax
            mov dword ptr [esi + 0x38], 1
            mov eax, dword ptr [gDrone_state_functions+0x4]
            test eax, eax
            je L0044ece6
            xor edx, edx
            mov ecx, esi
            call eax
    L0044ece6:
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
    }
}
