/* Original assembly of S3CreateSoundSourceInternal. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005665d4
C2_NAKED tS3_sound_source* C2_HOOK_FASTCALL S3CreateSoundSourceInternal(void* pPosition, void* pVelocity, tS3_outlet* pBound_outlet) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x10
            mov dword ptr [ebp - 0x10], edx
            mov dword ptr [ebp - 0xc], ecx
            mov dl, 0xe9
            mov ecx, 0x44
            call S3MemAllocate
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 8], 0
            jne L00566603
            mov dword ptr [gS3_last_error], 3
            xor eax, eax
            jmp L00566680
    L00566603:
            push 0x44
            push 0
            mov eax, dword ptr [ebp - 8]
            push eax
            call memset
            add esp, 0xc
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0xc], eax
            mov ecx, dword ptr [gS3_state+0x10]
            mov dword ptr [ebp - 4], ecx
            cmp dword ptr [ebp - 4], 0
            jne L00566648
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [gS3_state+0x10], edx
            jmp L0056666e
    L00566648:
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax + 0x18], 0
            je L0056665c
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [ebp - 4], edx
            jmp L00566648
    L0056665c:
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [eax + 0x18], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [edx + 0x14], eax
    L0056666e:
            mov ecx, dword ptr [gS3_state+0x4]
            add ecx, 1
            mov dword ptr [gS3_state+0x4], ecx
            mov eax, dword ptr [ebp - 8]
    L00566680:
            mov esp, ebp
            pop ebp
            ret 4
    }
}
