/* Original assembly of ARToggleReplay. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00403d60
int C2_NAKED C2_HOOK_FASTCALL ARToggleReplay(tTurn_on_AR_callback* pTurn_on_AR_cb, tTurn_off_AR_callback* pTurn_off_AR_cb, tAfter_AR_callback* pAfter_AR_cb, tZappy_AR_callback* pZappy_AR_cb, tPreprocess_AR_callback* pPreprocess_cb, tPostProcess_AR_callback* pPostProcess_cb, int* pArg7, int* pArg8) {
    __asm {
            push ecx
            mov eax, dword ptr [gPipe_buffer_start]
            push ebx
            push esi
            mov esi, edx
            test eax, eax
            mov ebx, ecx
            je L00403ea2
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00403df7
            push offset gMatchFloat_0058f210
            call dr_dprintf
            add esp, 4
            call InitializeActionReplayPix
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [gFrame_period]
            test eax, eax
            je L00403da6
            mov eax, dword ptr [eax]
            mov dword ptr [gReplay_saved_frame_period], eax
            jmp L00403dac
    L00403da6:
            mov dword ptr [gReplay_saved_frame_period], ecx
    L00403dac:
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L00403db6
            mov ecx, dword ptr [eax]
    L00403db6:
            mov dword ptr [gReplay_saved_average_frame_period], ecx
            mov dword ptr [gReplay_rate], 0x3f800000
            mov dword ptr [gReplay_pause_state], 1
            mov dword ptr [gPlay_direction], 1
            call GetTotalTime
            mov edx, dword ptr [gPipe_record_ptr]
            mov dword ptr [gLast_replay_frame_time], eax
            mov dword ptr [gPipe_play_ptr], edx
            call ebx
            jmp L00403e81
    L00403df7:
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [gReplay_rate]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x1c]
            mov ecx, 0x7fffffff
            mov dword ptr [gDisable_sound], 1
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [gReplay_rate], 0x42c80000
            call ARDoActionReplay
            xor edx, edx
            xor ecx, ecx
            mov eax, dword ptr [esp + 8]
            mov dword ptr [gDisable_sound], 0
            mov dword ptr [gReplay_rate], eax
            call S3SetSampleFilterCallbacks
            call esi
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L00403e5a
            mov ecx, dword ptr [gReplay_saved_frame_period]
            mov dword ptr [eax], ecx
    L00403e5a:
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L00403e6a
            mov edx, dword ptr [gReplay_saved_average_frame_period]
            mov dword ptr [eax], edx
    L00403e6a:
            call MovieStopRecordingIfNecessary
            push offset gMatchFloat_0058f1ec
            call dr_dprintf
            add esp, 4
            call DisposeReplayPixelmaps
    L00403e81:
            mov ecx, dword ptr [gPed_676914]
            xor eax, eax
            test ecx, ecx
            sete al
            mov dword ptr [gPed_676914], eax
            call dword ptr [esp + 0x10]
            mov eax, 1
            pop esi
            pop ebx
            pop ecx
            ret 0x18
    L00403ea2:
            pop esi
            xor eax, eax
            pop ebx
            pop ecx
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
