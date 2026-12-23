/* Original assembly of GetPhysicsScratchPointer. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5c70
C2_NAKED void* C2_HOOK_FASTCALL GetPhysicsScratchPointer(int pSize) {
    __asm {
            mov eax, dword ptr [gPhysics_scratch_ptr]
            mov edx, dword ptr [gPhysics_other_buffer]
            add ecx, eax
            mov eax, dword ptr [gPhysics_other_buffer_capacity]
            add eax, edx
            cmp ecx, eax
            jbe L004c5ca4
            mov eax, dword ptr [gPhysics_error_cb]
            test eax, eax
            je L004c5c9a
            xor edx, edx
            mov ecx, 6
            call eax
    L004c5c9a:
            push 6
            call exit
            add esp, 4
    L004c5ca4:
            mov eax, dword ptr [gPhysics_scratch_ptr]
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
