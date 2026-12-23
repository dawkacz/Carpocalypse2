/* Original assembly of S3FreeUnboundChannels. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005656b7
int C2_NAKED C2_HOOK_FASTCALL S3FreeUnboundChannels(void) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov eax, dword ptr [gS3_unbound_channels]
            mov dword ptr [ebp - 8], eax
    L005656c5:
            cmp dword ptr [ebp - 8], 0
            je L005656e4
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx + 0x64]
            mov dword ptr [ebp - 4], edx
            mov ecx, dword ptr [ebp - 8]
            call S3MemFree
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [ebp - 8], eax
            jmp L005656c5
    L005656e4:
            xor eax, eax
            mov esp, ebp
            pop ebp
            ret
    }
}
