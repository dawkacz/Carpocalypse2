/* Original assembly of GetTotalTime. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00514c30
tU32 C2_NAKED C2_HOOK_FASTCALL GetTotalTime(void) {
    __asm {
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L00514c3f
            mov eax, dword ptr [gLast_replay_frame_time]
            ret
    L00514c3f:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00514c56
            mov eax, dword ptr [gLast_tick_count]
            mov ecx, dword ptr [gFrame_period]
            add eax, ecx
            ret
    L00514c56:
            mov edx, dword ptr [gLast_tick_count]
            mov eax, dword ptr [gFrame_period]
            mov ecx, dword ptr [gLost_time]
            add eax, edx
            sub eax, ecx
            ret
            nop
            nop
            nop
            nop
    }
}
