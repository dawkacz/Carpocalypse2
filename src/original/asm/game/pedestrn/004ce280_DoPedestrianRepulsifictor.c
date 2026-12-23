/* Original assembly of DoPedestrianRepulsifictor. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ce280
int C2_NAKED C2_HOOK_FASTCALL DoPedestrianRepulsifictor(tCar_spec* pCar, float pF0, float pF1, float pF2, float pF3) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x1c]
            push esi
            mov esi, ecx
            mov ecx, dword ptr [esp + 0x1c]
            mov dword ptr [esp + 4], eax
            mov eax, dword ptr [esp + 0x24]
            mov dword ptr [esp + 8], ecx
            lea ecx, [esp + 4]
            push offset RepulseIt
            push ecx
            mov dword ptr [esp + 0x14], edx
            push 1
            mov edx, 1
            push eax
            mov ecx, esi
            mov dword ptr [esp + 0x20], eax
            call DoToPeds
            test eax, eax
            je L004ce31f
            test esi, esi
            je L004ce2e9
            cmp dword ptr [esi + 0xc], 8
            jne L004ce2e9
            mov ecx, dword ptr [gXXX_outlet]
            mov edx, 0x1324
            call DRS3StartSound
            mov eax, 1
            pop esi
            add esp, 0x10
            ret 0x10
    L004ce2e9:
            mov ecx, dword ptr [gXXX_outlet]
            push 0x10000
            push 0x10000
            push 0xff
            push 1
            add esi, 0x4c
            push offset gZero_v__car
            push esi
            mov edx, 0x1324
            call DRS3StartSound3D
            mov eax, 1
            pop esi
            add esp, 0x10
            ret 0x10
    L004ce31f:
            xor eax, eax
            pop esi
            add esp, 0x10
            ret 0x10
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
