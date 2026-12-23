/* Original assembly of ServiceGameInRace. main.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004922a0
void C2_NAKED C2_HOOK_FASTCALL ServiceGameInRace(void) {
    __asm {
            mov eax, dword ptr [gTimers_stack_size]
            push esi
            test eax, eax
            push edi
            mov dword ptr [eax*4 + gTimers_stack], 0x11
            je L004922da
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor ecx, ecx
            mov cl, byte ptr [esi + gTimers+0x8]
            jmp L004922f6
    L004922da:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
    L004922f6:
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0x1e8], eax
            inc edx
            mov dword ptr [gTimers_stack_size], edx
            call CheckMemory
            call PollKeys
            call rand
            mov ecx, dword ptr [gFrame_period]
            call PDServiceSystem
            test eax, eax
            je L0049241f
            call SaveOptions
            mov eax, dword ptr [gSave_game_out_of_sync]
            test eax, eax
            je L00492360
            call DoSaveGame
    L00492360:
            call MovieStopRecordingIfNecessary
            call PHILDisable
            push 0x6587ac
            call dr_dprintf
            mov eax, dword ptr [gProgram_state+0x28]
            add esp, 4
            test eax, eax
            je L004923af
            mov eax, dword ptr [gAdditional_actors]
            test eax, eax
            je L004923af
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            je L004923af
            push 0x658794
            call dr_dprintf
            add esp, 4
            call AutoSaveAdditionalStuff
            push 0x65877c
            call dr_dprintf
            add esp, 4
    L004923af:
            mov dword ptr [gProgram_state+0x28], 0
            call SaveOptions
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L004923d2
            mov ecx, dword ptr [gCurrent_net_game]
            call NetLeaveGame
    L004923d2:
            call ShutdownNetIfRequired
            mov eax, dword ptr [gSound_available]
            test eax, eax
            je L004923e5
            call DRS3ShutDown
    L004923e5:
            mov eax, dword ptr [gBr_initialized]
            test eax, eax
            je L004923f3
            call ClearEntireScreen
    L004923f3:
            call PDRevertPalette
            call StopMusic
            mov eax, dword ptr [gBr_initialized]
            test eax, eax
            je L0049240b
            call DRBrEnd
    L0049240b:
            call PDShutdownSystem
            call CloseDiagnostics
            push 0
            call exit
            add esp, 4
    L0049241f:
            mov ecx, 1
            call NetService
            call CheckKevKeys
            mov eax, dword ptr [gTimers+0x1e4]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x1e0]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x1e8]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L00492470
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            jmp L0049247b
    L00492470:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
    L0049247b:
            mov edx, ecx
            pop edi
            shl edx, 3
            sub edx, ecx
            pop esi
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov eax, dword ptr [gTimers_stack_size]
            dec eax
            mov dword ptr [gTimers_stack_size], eax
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
    }
}
