/* Original assembly of S3ServiceChannel. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569752
int C2_NAKED C2_HOOK_FASTCALL S3ServiceChannel(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0xc
            mov dword ptr [ebp - 0xc], ecx
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x20], 0
            jne L005697c1
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 0x60], 0
            je L005697b5
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [eax + 4]
            cmp edx, dword ptr [ecx + 0x20]
            jne L005697b5
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x48]
            mov dword ptr [ebp - 4], edx
            cmp dword ptr [ebp - 4], 0
            je L005697b5
            lea eax, [ebp - 8]
            push eax
            mov ecx, dword ptr [ebp - 4]
            push ecx
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx]
            call dword ptr [eax + 0x24]
            test eax, eax
            jl L005697b5
            mov ecx, dword ptr [ebp - 8]
            and ecx, 1
            test ecx, ecx
            je L005697b5
            mov eax, 1
            jmp L005697eb
    L005697b5:
            mov ecx, dword ptr [ebp - 0xc]
            call PDS3StopSampleChannel
            xor eax, eax
            jmp L005697eb
    L005697c1:
            mov edx, dword ptr [ebp - 0xc]
            cmp dword ptr [edx + 0x20], 1
            jne L005697d9
            mov ecx, dword ptr [ebp - 0xc]
            call PDS3IsMIDIStopped
            neg eax
            sbb eax, eax
            inc eax
            jmp L005697eb
    L005697d9:
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x20], 2
            jne L005697e9
            call PDS3IsCDAPlaying
            jmp L005697eb
    L005697e9:
            xor eax, eax
    L005697eb:
            mov esp, ebp
            pop ebp
            ret
    }
}
