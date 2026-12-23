/* Original assembly of S3BufferWav. sample.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056907c
C2_NAKED void* C2_HOOK_FASTCALL S3BufferWav(const char* pPath, tS3_buffer_desc* pBuffer_desc) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x444
            mov dword ptr [ebp - 0x444], edx
            mov dword ptr [ebp - 0x440], ecx
            mov dword ptr [ebp - 0x204], 0
            mov dword ptr [ebp - 0x438], 0
            mov dword ptr [ebp - 0x230], 0
            cmp dword ptr [gS3_low_memory_mode], 0
            je L005690f5
            mov eax, dword ptr [ebp - 0x440]
            push eax
            push offset gS3_path_separator
            push offset gS3_path_separator
            push offset gMatchFloat_00673630
            lea ecx, [ebp - 0x200]
            push ecx
            call sprintf
            add esp, 0x14
            mov edx, offset gMatchData_00673644
            lea ecx, [ebp - 0x200]
            call S3_low_memory_fopen
            mov dword ptr [ebp - 0x43c], eax
            jmp L00569167
    L005690f5:
            movsx edx, byte ptr [gS3_sound_dirname]
            test edx, edx
            je L0056914d
            mov edx, dword ptr [ebp - 0x440]
            lea ecx, [ebp - 0x430]
            call PDExtractFilename
            lea eax, [ebp - 0x430]
            push eax
            push offset gS3_sound_dirname
            push offset gMatchString_00673648
            lea ecx, [ebp - 0x200]
            push ecx
            call sprintf
            add esp, 0x10
            push offset gMatchData_00673650
            lea edx, [ebp - 0x200]
            push edx
            call fopen
            add esp, 8
            mov dword ptr [ebp - 0x43c], eax
            jmp L00569167
    L0056914d:
            push offset gMatchData_00673654
            mov eax, dword ptr [ebp - 0x440]
            push eax
            call fopen
            add esp, 8
            mov dword ptr [ebp - 0x43c], eax
    L00569167:
            cmp dword ptr [ebp - 0x43c], 0
            jne L00569181
            mov dword ptr [gS3_last_error], 4
            xor eax, eax
            jmp L005693d5
    L00569181:
            mov ecx, dword ptr [ebp - 0x43c]
            call S3GetFileSize
            mov dword ptr [ebp - 0x434], eax
            cmp dword ptr [ebp - 0x434], 0
            jne L005691bb
            mov ecx, dword ptr [ebp - 0x43c]
            push ecx
            call fclose
            add esp, 4
            mov dword ptr [gS3_last_error], 4
            xor eax, eax
            jmp L005693d5
    L005691bb:
            mov dl, 0xef
            mov ecx, dword ptr [ebp - 0x434]
            call S3MemAllocate
            mov dword ptr [ebp - 0x22c], eax
            cmp dword ptr [ebp - 0x22c], 0
            jne L005691f7
            mov edx, dword ptr [ebp - 0x43c]
            push edx
            call fclose
            add esp, 4
            mov dword ptr [gS3_last_error], 3
            xor eax, eax
            jmp L005693d5
    L005691f7:
            mov eax, dword ptr [ebp - 0x43c]
            push eax
            mov ecx, dword ptr [ebp - 0x434]
            push ecx
            push 1
            mov edx, dword ptr [ebp - 0x22c]
            push edx
            call fread
            add esp, 0x10
            mov eax, dword ptr [ebp - 0x43c]
            push eax
            call fclose
            add esp, 4
            push 0xc
            push 0
            lea ecx, [ebp - 0x210]
            push ecx
            call memset
            add esp, 0xc
            lea edx, [ebp - 0x210]
            push edx
            lea eax, [ebp - 0x208]
            push eax
            lea edx, [ebp - 0x20c]
            mov ecx, dword ptr [ebp - 0x22c]
            call S3CheckWavHeader
            test eax, eax
            jne L00569280
            mov dword ptr [gS3_last_error], 4
            lea ecx, [ebp - 0x200]
            push ecx
            push offset gMatchFloat_00673658
            call s3_dprintf
            add esp, 8
            xor eax, eax
            jmp L005693d5
    L00569280:
            mov edx, dword ptr [ebp - 0x444]
            mov dword ptr [edx + 0x14], 0
            mov eax, dword ptr [ebp - 0x444]
            mov dword ptr [eax + 0x10], 0
            mov ecx, dword ptr [ebp - 0x444]
            mov edx, dword ptr [ebp - 0x210]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [ebp - 0x444]
            mov ecx, dword ptr [ebp - 0x20c]
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edx
            mov eax, dword ptr [ebp - 0x444]
            mov ecx, dword ptr [ebp - 0x20c]
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], edx
            mov eax, dword ptr [ebp - 0x20c]
            xor ecx, ecx
            mov cx, word ptr [eax + 2]
            mov edx, dword ptr [ebp - 0x444]
            mov dword ptr [edx + 0xc], ecx
            push 0x14
            push 0
            lea eax, [ebp - 0x224]
            push eax
            call memset
            add esp, 0xc
            mov dword ptr [ebp - 0x224], 0x14
            mov dword ptr [ebp - 0x220], 0x100e2
            mov ecx, dword ptr [ebp - 0x210]
            mov dword ptr [ebp - 0x21c], ecx
            mov edx, dword ptr [ebp - 0x20c]
            mov dword ptr [ebp - 0x214], edx
            push 0
            lea eax, [ebp - 0x228]
            push eax
            lea ecx, [ebp - 0x224]
            push ecx
            mov edx, dword ptr [gPD_S3_direct_sound]
            push edx
            mov eax, dword ptr [gPD_S3_direct_sound]
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0xc]
            test eax, eax
            jge L0056934c
            xor eax, eax
            jmp L005693d5
    L0056934c:
            push 0
            push 0
            push 0
            lea edx, [ebp - 0x230]
            push edx
            lea eax, [ebp - 0x204]
            push eax
            mov ecx, dword ptr [ebp - 0x210]
            push ecx
            push 0
            mov edx, dword ptr [ebp - 0x228]
            push edx
            mov eax, dword ptr [ebp - 0x228]
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x2c]
            test eax, eax
            jge L00569383
            xor eax, eax
            jmp L005693d5
    L00569383:
            mov edx, dword ptr [ebp - 0x230]
            push edx
            mov eax, dword ptr [ebp - 0x208]
            push eax
            mov ecx, dword ptr [ebp - 0x204]
            push ecx
            call memmove
            add esp, 0xc
            mov ecx, dword ptr [ebp - 0x22c]
            call S3MemFree
            push 0
            push 0
            mov edx, dword ptr [ebp - 0x230]
            push edx
            mov eax, dword ptr [ebp - 0x204]
            push eax
            mov ecx, dword ptr [ebp - 0x228]
            push ecx
            mov edx, dword ptr [ebp - 0x228]
            mov eax, dword ptr [edx]
            call dword ptr [eax + 0x4c]
            mov eax, dword ptr [ebp - 0x228]
    L005693d5:
            mov esp, ebp
            pop ebp
            ret
    }
}
