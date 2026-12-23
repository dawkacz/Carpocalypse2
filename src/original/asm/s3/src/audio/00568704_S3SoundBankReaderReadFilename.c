/* Original assembly of S3SoundBankReaderReadFilename. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00568704
int C2_NAKED C2_HOOK_FASTCALL S3SoundBankReaderReadFilename(char** pPath, tS3_soundbank_read_ctx* pContext, const char* pDir_name) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x18
            mov dword ptr [ebp - 0x14], edx
            mov dword ptr [ebp - 0x10], ecx
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [ebp - 0xc], ecx
            mov edx, dword ptr [ebp + 8]
            push edx
            call strlen
            add esp, 4
            mov dword ptr [ebp - 4], eax
    L00568728:
            mov eax, dword ptr [ebp - 0x14]
            cmp dword ptr [eax], 0
            je L00568782
            _emit 0x83
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
        _emit 0x01
            jle L00568752
            push 8
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ecx + 0xc]
            movsx eax, byte ptr [edx]
            push eax
            call _isctype
            add esp, 8
            mov dword ptr [ebp - 0x18], eax
            jmp L0056876d
    L00568752:
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ecx + 0xc]
            movsx eax, byte ptr [edx]
            _emit 0x8b
        _emit 0x0d
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            xor edx, edx
            mov dx, word ptr [ecx + eax*2]
            and edx, 8
            mov dword ptr [ebp - 0x18], edx
    L0056876d:
            cmp dword ptr [ebp - 0x18], 0
            jne L00568782
            mov edx, 1
            mov ecx, dword ptr [ebp - 0x14]
            call S3SoundBankReaderAdvance
            jmp L00568728
    L00568782:
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [eax + 0xc]
            sub ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ebp - 8], ecx
            cmp dword ptr [ebp - 8], 0
            jne L00568798
            xor eax, eax
            jmp L005687f9
    L00568798:
            mov dl, 0xdf
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 4]
            lea ecx, [ecx + eax + 1]
            call S3MemAllocate
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx], eax
            mov eax, dword ptr [ebp - 0x10]
            cmp dword ptr [eax], 0
            jne L005687ba
            xor eax, eax
            jmp L005687f9
    L005687ba:
            mov ecx, dword ptr [ebp + 8]
            push ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [edx]
            push eax
            call strcpy
            add esp, 8
            mov ecx, dword ptr [ebp - 8]
            push ecx
            mov edx, dword ptr [ebp - 0xc]
            push edx
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax]
            add ecx, dword ptr [ebp - 4]
            push ecx
            call memmove
            add esp, 0xc
            mov edx, dword ptr [ebp - 4]
            add edx, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax]
            mov byte ptr [ecx + edx], 0
            mov eax, 1
    L005687f9:
            mov esp, ebp
            pop ebp
            ret 4
    }
}
