/* Original assembly of S3LoadSoundbank. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00567fe0
int C2_NAKED C2_HOOK_FASTCALL S3LoadSoundbank(const char* pPath, int pLow_memory_mode) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x420
            mov dword ptr [ebp - 0x420], edx
            mov dword ptr [ebp - 0x41c], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00568189
            cmp dword ptr [ebp - 0x420], 0x123456
            jne L00568068
            mov dword ptr [gS3_low_memory_mode], 1
            mov dword ptr [ebp - 0x420], 0
            mov eax, dword ptr [ebp - 0x41c]
            push eax
            lea ecx, [ebp - 0x418]
            push ecx
            call strcpy
            add esp, 8
            mov byte ptr [ebp - 0x200], 0
            lea ecx, [ebp - 0x418]
            call S3LoadSoundBankFile
            mov dword ptr [ebp - 0x218], eax
            cmp dword ptr [ebp - 0x218], 0
            jne L00568063
            mov eax, dword ptr [gS3_last_error]
            jmp L0056818b
    L00568063:
            jmp L00568134
    L00568068:
            mov byte ptr [ebp - 0x200], 0
            mov byte ptr [ebp - 0x418], 0
            xor ecx, ecx
            call PDS3GetWorkingDirectory
            mov dword ptr [ebp - 0x204], eax
            mov edx, dword ptr [ebp - 0x204]
            push edx
            lea eax, [ebp - 0x200]
            push eax
            call strcpy
            add esp, 8
            push offset gS3_path_separator
            lea ecx, [ebp - 0x200]
            push ecx
            call strcat
            add esp, 8
            push offset gMatchString_00673514
            lea edx, [ebp - 0x200]
            push edx
            call strcat
            add esp, 8
            push offset gS3_path_separator
            lea eax, [ebp - 0x200]
            push eax
            call strcat
            add esp, 8
            push offset gS3_sound_folder_name
            lea ecx, [ebp - 0x200]
            push ecx
            call strcat
            add esp, 8
            push offset gS3_path_separator
            lea edx, [ebp - 0x200]
            push edx
            call strcat
            add esp, 8
            mov eax, dword ptr [ebp - 0x41c]
            push eax
            lea ecx, [ebp - 0x418]
            push ecx
            call strcpy
            add esp, 8
            lea ecx, [ebp - 0x418]
            call S3LoadSoundBankFile
            mov dword ptr [ebp - 0x218], eax
            cmp dword ptr [ebp - 0x218], 0
            jne L00568134
            mov eax, dword ptr [gS3_last_error]
            jmp L0056818b
    L00568134:
            mov edx, dword ptr [ebp - 0x218]
            mov dword ptr [ebp - 0x208], edx
            mov eax, dword ptr [gS3_soundbank_buffer_len]
            mov dword ptr [ebp - 0x214], eax
            mov dword ptr [ebp - 0x20c], 0
            lea ecx, [ebp - 0x214]
            call S3SoundBankReaderSkipWhitespace
    L00568160:
            mov ecx, dword ptr [ebp - 0x420]
            push ecx
            lea edx, [ebp - 0x200]
            lea ecx, [ebp - 0x214]
            call S3SoundBankReadEntry
            test eax, eax
            je L0056817e
            jmp L00568160
    L0056817e:
            mov ecx, dword ptr [ebp - 0x218]
            call S3MemFree
    L00568189:
            xor eax, eax
    L0056818b:
            mov esp, ebp
            pop ebp
            ret
    }
}
