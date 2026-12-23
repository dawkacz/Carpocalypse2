/* Original assembly of PDS3StopSampleChannel. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005697ef
int C2_NAKED C2_HOOK_FASTCALL PDS3StopSampleChannel(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 8], ecx
            mov eax, dword ptr [ebp - 8]
            cmp dword ptr [eax + 0x60], 0
            je L0056984a
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx + 0x60]
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [edx + 4]
            cmp ecx, dword ptr [eax + 0x20]
            jne L0056984a
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [eax + 0x48]
            mov dword ptr [ebp - 4], ecx
            cmp dword ptr [ebp - 4], 0
            je L0056984a
            mov edx, dword ptr [ebp - 4]
            push edx
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax]
            call dword ptr [ecx + 0x48]
            cmp dword ptr [gS3_callbacks+0x4], 0
            je L0056984a
            mov edx, dword ptr [ebp - 8]
            cmp dword ptr [edx], 0
            je L0056984a
            mov ecx, dword ptr [ebp - 8]
            call dword ptr [gS3_callbacks+0x4]
    L0056984a:
            mov eax, dword ptr [ebp - 8]
            cmp dword ptr [eax], 0
            je L0056985c
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 8], 1
    L0056985c:
            mov eax, 1
            mov esp, ebp
            pop ebp
            ret
    }
}
