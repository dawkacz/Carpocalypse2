/* Original assembly of S3CalculateRandomizedFields. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00564200
void C2_NAKED C2_HOOK_FASTCALL S3CalculateRandomizedFields(tS3_channel* chan, tS3_descriptor* desc) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0xc
            mov dword ptr [ebp - 0xc], edx
            mov dword ptr [ebp - 8], ecx
            push 0x80
            mov eax, dword ptr [ebp - 0xc]
            mov edx, dword ptr [eax + 0x14]
            mov ecx, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [ecx + 0x10]
            call S3IRandomBetween
            mov dword ptr [ebp - 4], eax
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [edx + 0x50], eax
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 4]
            mov dword ptr [ecx + 0x24], edx
            mov eax, dword ptr [ebp - 8]
            mov dword ptr [eax + 0x28], 0
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 4], 0
            jne L00564274
            mov edx, dword ptr [ebp - 0xc]
            cmp dword ptr [edx + 0x40], 0
            je L00564274
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x40]
            mov edx, dword ptr [ecx + 4]
            push edx
            mov eax, dword ptr [ebp - 0xc]
            mov edx, dword ptr [eax + 0x1c]
            mov ecx, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [ecx + 0x18]
            call S3IRandomBetweenLog__dup
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [edx + 0x10], eax
    L00564274:
            mov esp, ebp
            pop ebp
            ret
    }
}
