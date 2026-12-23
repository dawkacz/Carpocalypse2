/* Original assembly of PDS3UpdateChannelFrequency. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056967e
int C2_NAKED C2_HOOK_FASTCALL PDS3UpdateChannelFrequency(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x10
            mov dword ptr [ebp - 0xc], ecx
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x20], 0
            jne L005696f0
            mov ecx, dword ptr [ebp - 0xc]
            cmp dword ptr [ecx + 0x60], 0
            je L005696f0
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [eax + 4]
            cmp edx, dword ptr [ecx + 0x20]
            jne L005696f0
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x48]
            mov dword ptr [ebp - 8], edx
            cmp dword ptr [ebp - 8], 0
            je L005696f0
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0x10], 0x186a0
            jge L005696d3
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [ebp - 0x10], edx
            jmp L005696da
    L005696d3:
            mov dword ptr [ebp - 0x10], 0x186a0
    L005696da:
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [ebp - 4], eax
            mov ecx, dword ptr [ebp - 4]
            push ecx
            mov edx, dword ptr [ebp - 8]
            push edx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x44]
    L005696f0:
            mov eax, 1
            mov esp, ebp
            pop ebp
            ret
    }
}
