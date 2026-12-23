/* Original assembly of S3SoundBankReaderSkipWhitespace. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056818f
void C2_NAKED C2_HOOK_FASTCALL S3SoundBankReaderSkipWhitespace(tS3_soundbank_read_ctx* pContext) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 4], ecx
    L00568198:
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax], 0
            je L00568201
            _emit 0x83
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
        _emit 0x01
            jle L005681c5
            push 0x107
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0xc]
            movsx eax, byte ptr [edx]
            push eax
            call _isctype
            add esp, 8
            mov dword ptr [ebp - 8], eax
            jmp L005681e3
    L005681c5:
            mov ecx, dword ptr [ebp - 4]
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
            and edx, 0x107
            mov dword ptr [ebp - 8], edx
    L005681e3:
            cmp dword ptr [ebp - 8], 0
            jne L00568201
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0xc]
            movsx edx, byte ptr [ecx]
            cmp edx, 0x2d
            je L00568201
            mov ecx, dword ptr [ebp - 4]
            call S3SoundBankReaderSkipToNewline
            jmp L00568198
    L00568201:
            mov esp, ebp
            pop ebp
            ret
    }
}
