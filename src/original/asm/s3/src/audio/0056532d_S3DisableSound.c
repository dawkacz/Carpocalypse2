/* Original assembly of S3DisableSound. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056532d
int C2_NAKED C2_HOOK_FASTCALL S3DisableSound(void) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            call S3StopAllOutletSounds
            call S3StopMidi
            call S3StopCDA
            cmp dword ptr [gS3_enabled], 0
            je L005653ae
            call S3Disable
            mov eax, dword ptr [gS3_state+0x14]
            mov dword ptr [ebp - 4], eax
    L00565358:
            cmp dword ptr [ebp - 4], 0
            je L00565381
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0x2c]
            mov dword ptr [ebp - 8], edx
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax]
            call S3ReleaseSound
            mov ecx, dword ptr [ebp - 4]
            call S3MemFree
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [ebp - 4], ecx
            jmp L00565358
    L00565381:
            mov edx, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 0x10], edx
    L0056538a:
            cmp dword ptr [ebp - 0x10], 0
            je L005653a9
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [ebp - 0xc], ecx
            mov ecx, dword ptr [ebp - 0x10]
            call S3ReleaseOutlet
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [ebp - 0x10], edx
            jmp L0056538a
    L005653a9:
            call S3FreeUnboundChannels
    L005653ae:
            cmp dword ptr [gS3_opened_output_devices], 0
            je L005653bc
            call PDS3Stop
    L005653bc:
            call s3_debug_disable_sound
            xor eax, eax
            mov esp, ebp
            pop ebp
            ret
    }
}
