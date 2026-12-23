/* Original assembly of S3LoadSoundBankFile. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00568c2c
C2_NAKED void* C2_HOOK_FASTCALL S3LoadSoundBankFile(const char* pPath) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x638
            mov dword ptr [ebp - 0x638], ecx
            cmp dword ptr [gS3_low_memory_mode], 0
            je L00568d60
            mov dword ptr [gS3_last_error], 4
            mov eax, dword ptr [ebp - 0x638]
            push eax
            push offset gS3_path_separator
            push offset gS3_path_separator
            push offset gMatchFloat_006735b8
            lea ecx, [ebp - 0x400]
            push ecx
            call sprintf
            add esp, 0x14
            mov edx, offset gMatchData_006735cc
            lea ecx, [ebp - 0x400]
            call S3_low_memory_fopen
            mov dword ptr [ebp - 0x634], eax
            cmp dword ptr [ebp - 0x634], 0
            jne L00568c9d
            xor eax, eax
            jmp L00568ec7
    L00568c9d:
            mov ecx, dword ptr [ebp - 0x634]
            call S3GetFileSize
            mov dword ptr [ebp - 0x630], eax
            mov dl, 0xe1
            mov ecx, dword ptr [ebp - 0x630]
            add ecx, 1
            call S3MemAllocate
            mov dword ptr [ebp - 0x628], eax
            cmp dword ptr [ebp - 0x628], 0
            jne L00568ced
            mov edx, dword ptr [ebp - 0x634]
            push edx
            call fclose
            add esp, 4
            mov dword ptr [gS3_last_error], 3
            xor eax, eax
            jmp L00568ec7
    L00568ced:
            mov eax, dword ptr [ebp - 0x628]
            add eax, dword ptr [ebp - 0x630]
            mov byte ptr [eax], 0
            mov ecx, dword ptr [ebp - 0x634]
            push ecx
            mov edx, dword ptr [ebp - 0x630]
            push edx
            push 1
            mov eax, dword ptr [ebp - 0x628]
            push eax
            call fread
            add esp, 0x10
            cmp eax, dword ptr [ebp - 0x630]
            je L00568d34
            mov dword ptr [gS3_last_error], 4
            xor eax, eax
            jmp L00568ec7
    L00568d34:
            mov ecx, dword ptr [ebp - 0x628]
            mov dword ptr [gS3_soundbank_buffer], ecx
            mov edx, dword ptr [ebp - 0x630]
            mov dword ptr [gS3_soundbank_buffer_len], edx
            mov eax, dword ptr [ebp - 0x634]
            push eax
            call fclose
            add esp, 4
            jmp L00568ec1
    L00568d60:
            movsx ecx, byte ptr [gS3_sound_dirname]
            test ecx, ecx
            je L00568dbd
            mov edx, dword ptr [ebp - 0x638]
            lea ecx, [ebp - 0x200]
            call PDExtractFilename
            lea edx, [ebp - 0x200]
            push edx
            push offset gS3_path_separator
            push offset gS3_sound_dirname
            push offset gMatchString_006735d0
            lea eax, [ebp - 0x600]
            push eax
            call sprintf
            add esp, 0x14
            push 0x8000
            lea ecx, [ebp - 0x600]
            push ecx
            call _open
            add esp, 8
            mov dword ptr [ebp - 0x62c], eax
            jmp L00568dd7
    L00568dbd:
            push 0x8000
            mov edx, dword ptr [ebp - 0x638]
            push edx
            call _open
            add esp, 8
            mov dword ptr [ebp - 0x62c], eax
    L00568dd7:
            cmp dword ptr [ebp - 0x62c], -1
            jne L00568df1
            mov dword ptr [gS3_last_error], 4
            xor eax, eax
            jmp L00568ec7
    L00568df1:
            lea eax, [ebp - 0x624]
            push eax
            mov ecx, dword ptr [ebp - 0x62c]
            push ecx
            call _fstat
            add esp, 8
            test eax, eax
            je L00568e1c
            mov dword ptr [gS3_last_error], 4
            xor eax, eax
            jmp L00568ec7
    L00568e1c:
            mov dl, 0xe1
            mov ecx, dword ptr [ebp - 0x610]
            add ecx, 1
            call S3MemAllocate
            mov dword ptr [ebp - 0x628], eax
            cmp dword ptr [ebp - 0x628], 0
            jne L00568e58
            mov edx, dword ptr [ebp - 0x62c]
            push edx
            call _close
            add esp, 4
            mov dword ptr [gS3_last_error], 3
            xor eax, eax
            jmp L00568ec7
    L00568e58:
            mov eax, dword ptr [ebp - 0x628]
            add eax, dword ptr [ebp - 0x610]
            mov byte ptr [eax], 0
            mov ecx, dword ptr [ebp - 0x610]
            push ecx
            mov edx, dword ptr [ebp - 0x628]
            push edx
            mov eax, dword ptr [ebp - 0x62c]
            push eax
            call read
            add esp, 0xc
            cmp eax, dword ptr [ebp - 0x610]
            je L00568e9a
            mov dword ptr [gS3_last_error], 4
            xor eax, eax
            jmp L00568ec7
    L00568e9a:
            mov ecx, dword ptr [ebp - 0x628]
            mov dword ptr [gS3_soundbank_buffer], ecx
            mov edx, dword ptr [ebp - 0x610]
            mov dword ptr [gS3_soundbank_buffer_len], edx
            mov eax, dword ptr [ebp - 0x62c]
            push eax
            call _close
            add esp, 4
    L00568ec1:
            mov eax, dword ptr [ebp - 0x628]
    L00568ec7:
            mov esp, ebp
            pop ebp
            ret
    }
}
