/* Original assembly of S3Init. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005651d0
int C2_NAKED C2_HOOK_FASTCALL S3Init(const char* pPath, int pLow_memory_mode, const char* pSound_dirname) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x10c
            mov dword ptr [ebp - 0x10c], edx
            mov dword ptr [ebp - 0x108], ecx
            call s3_debug_init
            push 0x1c
            push 0
            push offset gS3_state
            call memset
            add esp, 0xc
            push 0x10
            push 0
            push offset gS3_callbacks
            call memset
            add esp, 0xc
            call S3Disable
            call S3StopMidi
            call S3StopCDA
            mov dword ptr [gS3_effects_enabled], 0
            mov dword ptr [gS3_sample_filter_func], 0
            mov dword ptr [gS3_sample_filter_disable_func], 0
            call PDS3Init
            test eax, eax
            jne L0056524c
            mov eax, 1
            jmp L00565327
    L0056524c:
            mov dword ptr [gS3_opened_output_devices], 1
            mov dl, 0xe4
            mov ecx, 0x4c
            call S3MemAllocate
            mov dword ptr [ebp - 0x104], eax
            cmp dword ptr [ebp - 0x104], 0
            jne L0056527b
            mov eax, 3
            jmp L00565327
    L0056527b:
            push 0x4c
            push 0
            mov eax, dword ptr [ebp - 0x104]
            push eax
            call memset
            add esp, 0xc
            mov ecx, dword ptr [ebp - 0x104]
            mov dword ptr [ecx], 0x261269
            mov edx, dword ptr [ebp - 0x104]
            mov dword ptr [gS3_state+0x18], edx
            mov eax, dword ptr [gS3_state+0x18]
            mov dword ptr [gS3_state+0x14], eax
            mov byte ptr [gS3_sound_dirname], 0
            cmp dword ptr [ebp + 8], 0
            je L005652eb
            mov edx, dword ptr [ebp - 0x108]
            lea ecx, [ebp - 0x100]
            call PDExtractDirectory
            mov ecx, dword ptr [ebp + 8]
            push ecx
            lea edx, [ebp - 0x100]
            push edx
            push offset gMatchString_006734fc
            push offset gS3_sound_dirname
            call sprintf
            add esp, 0x10
    L005652eb:
            mov edx, dword ptr [ebp - 0x10c]
            mov ecx, dword ptr [ebp - 0x108]
            call S3LoadSoundbank
            test eax, eax
            je L00565307
            mov eax, 5
            jmp L00565327
    L00565307:
            call PDGetTotalTime
            mov dword ptr [gS3_last_service_time], eax
            mov dword ptr [gS3_unbound_channels], 0
            mov dword ptr [gS3_last_unbound_channel], 0
            xor eax, eax
    L00565327:
            mov esp, ebp
            pop ebp
            ret 4
    }
}
