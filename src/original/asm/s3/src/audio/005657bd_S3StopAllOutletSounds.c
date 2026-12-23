/* Original assembly of S3StopAllOutletSounds. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005657bd
int C2_NAKED C2_HOOK_FASTCALL S3StopAllOutletSounds(void) {
    __asm {
            push ebp
            mov ebp, esp
            push ecx
            cmp dword ptr [gS3_enabled], 0
            je L005657ef
            mov eax, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 4], eax
    L005657d2:
            cmp dword ptr [ebp - 4], 0
            je L005657eb
            mov ecx, dword ptr [ebp - 4]
            call S3StopOutletSound
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [ebp - 4], edx
            jmp L005657d2
    L005657eb:
            xor eax, eax
            jmp L005657f1
    L005657ef:
            xor eax, eax
    L005657f1:
            mov esp, ebp
            pop ebp
            ret
    }
}
