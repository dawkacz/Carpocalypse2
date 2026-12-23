/* Original assembly of IncreasePhysicsScratchPointer. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5cb0
void C2_NAKED C2_HOOK_FASTCALL IncreasePhysicsScratchPointer(int pSize) {
    __asm {
            mov eax, dword ptr [gPhysics_scratch_ptr]
            mov edx, dword ptr [gPhysics_other_buffer]
            push esi
            mov esi, ecx
            lea ecx, [esi + eax]
            mov eax, dword ptr [gPhysics_other_buffer_capacity]
            add eax, edx
            cmp ecx, eax
            jbe L004c5ce8
            mov eax, dword ptr [gPhysics_error_cb]
            test eax, eax
            je L004c5cde
            xor edx, edx
            mov ecx, 6
            call eax
    L004c5cde:
            push 6
            call exit
            add esp, 4
    L004c5ce8:
            mov eax, dword ptr [gPhysics_scratch_ptr]
            add eax, esi
            pop esi
            mov dword ptr [gPhysics_scratch_ptr], eax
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
    }
}
