/* Original assembly of Timers_StartFrame. timer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00504700
void C2_NAKED C2_HOOK_FASTCALL Timers_StartFrame(void) {
    __asm {
            push esi
            xor esi, esi
            xor ecx, ecx
            mov eax, offset gTimers+0x8
    L0050470a:
            xor edx, edx
            mov dl, byte ptr [eax]
            add eax, 0x1c
            add edx, ecx
            add ecx, 7
            cmp eax, offset gRace_over_reason
            mov dword ptr [edx*4 + gTimers+0x4], esi
            jl L0050470a
            call PDGetMicroseconds
            mov dword ptr [gTimers+0x204], eax
            call PDGetMicroseconds
            mov dword ptr [gTimers_frame_start_time], eax
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
