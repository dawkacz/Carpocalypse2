/* Original assembly of S3PlaySample. sample.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569865
int C2_NAKED C2_HOOK_FASTCALL S3PlaySample(tS3_channel* pChannel, tS3_descriptor* pDescriptor) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            mov dword ptr [ebp - 0x14], edx
            mov dword ptr [ebp - 0x10], ecx
            mov dword ptr [ebp - 8], 0
            mov dword ptr [ebp - 0xc], 0
            mov eax, dword ptr [ebp - 0x10]
            cmp dword ptr [eax + 0x60], 0
            je L005698e3
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ecx + 0x60]
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [edx + 4]
            cmp ecx, dword ptr [eax + 0x20]
            jne L005698e3
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [eax + 0x48]
            mov dword ptr [ebp - 4], ecx
            cmp dword ptr [ebp - 4], 0
            je L005698e3
            mov edx, dword ptr [ebp - 0x10]
            cmp dword ptr [edx + 0xc], 0
            jne L005698bb
            mov dword ptr [ebp - 0xc], 1
    L005698bb:
            mov eax, dword ptr [ebp - 0xc]
            push eax
            push 0
            push 0
            mov ecx, dword ptr [ebp - 4]
            push ecx
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx]
            call dword ptr [eax + 0x30]
            cmp dword ptr [ebp - 0xc], 0
            jne L005698e3
            push 0
            mov ecx, dword ptr [ebp - 4]
            push ecx
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx]
            call dword ptr [eax + 0x34]
    L005698e3:
            mov ecx, dword ptr [ebp - 0x10]
            call PDS3UpdateChannelVolume
            mov ecx, dword ptr [ebp - 0x10]
            call PDS3UpdateChannelFrequency
            mov eax, 1
            mov esp, ebp
            pop ebp
            ret
    }
}
