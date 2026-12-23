/* Original assembly of DroneStateFuncControlledMovement. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0044d1d0
void C2_NAKED C2_HOOK_FASTCALL DroneStateFuncControlledMovement(tDrone_spec* pDrone, tDroneStateFuncState state) {
    __asm {
            push ebx
            mov eax, edx
            xor ebx, ebx
            push esi
            sub eax, ebx
            mov esi, ecx
            je L0044d27a
            dec eax
            je L0044d1f3
            push offset gMatchFloat_005949c8
            call DoNotDprintf
            add esp, 4
            pop esi
            pop ebx
            ret
    L0044d1f3:
            push offset gMatchFloat_005949a0
            call DoNotDprintf
            mov al, byte ptr [esi + 0x44]
            add esp, 4
            cmp al, bl
            je L0044d299
            mov eax, dword ptr [esi + 4]
            mov ecx, esi
            mov eax, dword ptr [eax + 0x10]
            dec eax
            je L0044d21d
            call MoveThisDroneCar
            jmp L0044d222
    L0044d21d:
            call MoveThisDronePlane
    L0044d222:
            mov eax, dword ptr [esi + 0xdc]
            cmp eax, 1
            jne L0044d25e
            mov ecx, dword ptr [esi + 0x4c]
            push 0x437f0000
            push ebx
            push ecx
            call DRScalarToU16
            mov edx, dword ptr [esi + 0x48]
            push eax
            push 0x43fa0000
            push 0xc3fa0000
            push edx
            call DRScalarToU16
            mov edx, dword ptr [esi + 0x10]
            mov ecx, esi
            push eax
            call PipeSingleDroneStraightPos
            pop esi
            pop ebx
            ret
    L0044d25e:
            cmp eax, 2
            jne L0044d26d
            mov ecx, esi
            call PipeDroneMatrix
            pop esi
            pop ebx
            ret
    L0044d26d:
            mov ecx, offset gMatchString_00594998
            call PDEnterDebugger
            pop esi
            pop ebx
            ret
    L0044d27a:
            push offset gMatchFloat_0059496c
            call DoNotDprintf
            add esp, 4
            mov dword ptr [esi + 0xdc], ebx
            mov dword ptr [esi + 0xe4], ebx
            mov dword ptr [esi + 0x48], ebx
            mov dword ptr [esi + 0x4c], ebx
    L0044d299:
            pop esi
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
}
