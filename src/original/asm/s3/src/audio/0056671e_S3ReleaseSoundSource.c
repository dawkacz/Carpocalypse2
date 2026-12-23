/* Original assembly of S3ReleaseSoundSource. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056671e
int C2_NAKED C2_HOOK_FASTCALL S3ReleaseSoundSource(tS3_sound_source* src) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0xc
            mov dword ptr [ebp - 0xc], ecx
            cmp dword ptr [gS3_enabled], 0
            je L005667a9
            cmp dword ptr [ebp - 0xc], 0
            je L005667a9
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x14]
            mov dword ptr [ebp - 8], ecx
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x18]
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 8], 0
            je L00566759
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 4]
            mov dword ptr [ecx + 0x18], edx
            jmp L00566761
    L00566759:
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [gS3_state+0x10], eax
    L00566761:
            cmp dword ptr [ebp - 4], 0
            je L00566770
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x14], edx
    L00566770:
            cmp dword ptr [gS3_state+0x4], 0
            je L00566799
            mov eax, dword ptr [gS3_state+0x4]
            sub eax, 1
            mov dword ptr [gS3_state+0x4], eax
            cmp dword ptr [gS3_state+0x4], 0
            jne L00566799
            mov dword ptr [gS3_state+0x10], 0
    L00566799:
            mov ecx, dword ptr [ebp - 0xc]
            call S3StopSoundSource
            mov ecx, dword ptr [ebp - 0xc]
            call S3MemFree
    L005667a9:
            xor eax, eax
            mov esp, ebp
            pop ebp
            ret
    }
}
