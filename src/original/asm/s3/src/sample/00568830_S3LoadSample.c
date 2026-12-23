/* Original assembly of S3LoadSample. sample.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00568830
tS3_error_codes C2_NAKED C2_HOOK_FASTCALL S3LoadSample(int pSample_id) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x214
            mov dword ptr [ebp - 0x214], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00568923
            mov ecx, dword ptr [ebp - 0x214]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 0xc], eax
            cmp dword ptr [ebp - 0xc], 0
            jne L0056886a
            mov eax, 6
            jmp L00568925
    L0056886a:
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 4], 0
            jne L00568923
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 0x40], 0
            je L00568887
            xor eax, eax
            jmp L00568925
    L00568887:
            mov byte ptr [ebp - 0x20c], 0
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x44]
            push eax
            lea ecx, [ebp - 0x20c]
            push ecx
            call strcpy
            add esp, 8
            mov dl, 0xe0
            mov ecx, 0x18
            call S3MemAllocate
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L005688c0
            mov eax, 3
            jmp L00568925
    L005688c0:
            push 0x18
            push 0
            mov edx, dword ptr [ebp - 4]
            push edx
            call memset
            add esp, 0xc
            mov edx, dword ptr [ebp - 4]
            lea ecx, [ebp - 0x20c]
            call S3BufferWav
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ecx + 0x48], eax
            mov edx, dword ptr [ebp - 0xc]
            cmp dword ptr [edx + 0x48], 0
            jne L00568910
            lea eax, [ebp - 0x20c]
            push eax
            push offset gMatchFloat_0067359c
            call BrFailure
            add esp, 8
            mov ecx, dword ptr [ebp - 4]
            call S3MemFree
            mov eax, dword ptr [gS3_last_error]
            jmp L00568925
    L00568910:
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ecx + 0x38], 0
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [edx + 0x40], eax
    L00568923:
            xor eax, eax
    L00568925:
            mov esp, ebp
            pop ebp
            ret
    }
}
