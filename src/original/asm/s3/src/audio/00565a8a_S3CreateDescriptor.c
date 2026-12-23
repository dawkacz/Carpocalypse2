/* Original assembly of S3CreateDescriptor. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00565a8a
C2_NAKED tS3_descriptor* C2_HOOK_FASTCALL S3CreateDescriptor(void) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dl, 0xe7
            mov ecx, 0x4c
            call S3MemAllocate
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L00565ab3
            mov dword ptr [gS3_last_error], 3
            xor eax, eax
            jmp L00565ae9
    L00565ab3:
            push 0x4c
            push 0
            mov eax, dword ptr [ebp - 4]
            push eax
            call memset
            add esp, 0xc
            mov ecx, dword ptr [gS3_state+0x18]
            mov dword ptr [ebp - 8], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [edx + 0x2c], eax
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x28], edx
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [gS3_state+0x18], eax
            mov eax, dword ptr [ebp - 4]
    L00565ae9:
            mov esp, ebp
            pop ebp
            ret
    }
}
