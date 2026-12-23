/* Original assembly of DfFileIdentify. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052cb40
int C2_NAKED C2_HOOK_CDECL DfFileIdentify(const br_uint_8* magics, br_size_t n_magics) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            push 8
            push offset gMatchString_00667508
            push esi
            call BrMemCmp
            add esp, 0xc
            test eax, eax
            jne L0052cb60
            mov eax, 1
            pop esi
            ret
    L0052cb60:
            push 8
            push offset gMatchFloat_00667510
            push esi
            call BrMemCmp
            add esp, 0xc
            neg eax
            sbb eax, eax
            pop esi
            and eax, 2
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
