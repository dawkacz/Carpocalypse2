/* Original assembly of S3ReleaseSound. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00568929
int C2_NAKED C2_HOOK_FASTCALL S3ReleaseSound(int pSound_id) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            mov dword ptr [ebp - 0x14], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00568a0b
            mov ecx, dword ptr [ebp - 0x14]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 8], 0
            jne L0056895a
            mov eax, 6
            jmp L00568a0d
    L0056895a:
            mov eax, dword ptr [ebp - 8]
            cmp dword ptr [eax + 4], 1
            jne L005689be
            mov ecx, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 0xc], ecx
            jmp L00568977
    L0056896e:
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x18]
            mov dword ptr [ebp - 0xc], eax
    L00568977:
            cmp dword ptr [ebp - 0xc], 0
            je L005689bc
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [ebp - 0x10], edx
            jmp L00568991
    L00568988:
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax + 0x64]
            mov dword ptr [ebp - 0x10], ecx
    L00568991:
            cmp dword ptr [ebp - 0x10], 0
            je L005689ba
            mov edx, dword ptr [ebp - 0x10]
            cmp dword ptr [edx + 0x60], 0
            je L005689b8
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx]
            cmp edx, dword ptr [ebp - 0x14]
            jne L005689b8
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax + 0x1c]
            call S3ClearBufferOfMidiChannel
    L005689b8:
            jmp L00568988
    L005689ba:
            jmp L0056896e
    L005689bc:
            jmp L00568a0b
    L005689be:
            mov ecx, dword ptr [ebp - 8]
            cmp dword ptr [ecx + 4], 0
            jne L00568a0b
            mov edx, dword ptr [ebp - 8]
            cmp dword ptr [edx + 0x40], 0
            jne L005689d4
            xor eax, eax
            jmp L00568a0d
    L005689d4:
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x40]
            mov dword ptr [ebp - 4], ecx
            mov ecx, dword ptr [ebp - 8]
            call PDS3ReleaseSound
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 0x14], 0
            je L005689f9
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0x14]
            call S3MemFree
    L005689f9:
            mov ecx, dword ptr [ebp - 4]
            call S3MemFree
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x40], 0
    L00568a0b:
            xor eax, eax
    L00568a0d:
            mov esp, ebp
            pop ebp
            ret
    }
}
