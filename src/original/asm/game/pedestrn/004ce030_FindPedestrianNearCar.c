/* Original assembly of FindPedestrianNearCar. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ce030
int C2_NAKED C2_HOOK_FASTCALL FindPedestrianNearCar(tCar_spec* car, br_scalar radius) {
    __asm {
            mov eax, dword ptr [esp + 4]
            push offset DoPedAnnihilator
            push 0
            push 1
            mov edx, 1
            push eax
            call DoToPeds
            ret 4
            nop
            nop
            nop
            nop
            nop
    }
}
