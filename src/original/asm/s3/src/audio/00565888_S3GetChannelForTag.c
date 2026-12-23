/* Original assembly of S3GetChannelForTag. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00565888
C2_NAKED tS3_channel* C2_HOOK_FASTCALL S3GetChannelForTag(int pTag) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x10
            mov dword ptr [ebp - 0x10], ecx
            cmp dword ptr [ebp - 0x10], 0
            jne L0056589b
            xor eax, eax
            jmp L00565900
    L0056589b:
            mov eax, dword ptr [ebp - 0x10]
            and eax, 0xff
            mov dword ptr [ebp - 8], eax
            mov ecx, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 4], ecx
    L005658af:
            cmp dword ptr [ebp - 4], 0
            je L005658ca
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx]
            cmp eax, dword ptr [ebp - 8]
            je L005658ca
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [ebp - 4], edx
            jmp L005658af
    L005658ca:
            cmp dword ptr [ebp - 4], 0
            jne L005658d4
            xor eax, eax
            jmp L00565900
    L005658d4:
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0xc], ecx
    L005658dd:
            cmp dword ptr [ebp - 0xc], 0
            je L005658fe
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x1c]
            cmp eax, dword ptr [ebp - 0x10]
            jne L005658f3
            mov eax, dword ptr [ebp - 0xc]
            jmp L00565900
    L005658f3:
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ecx + 0x64]
            mov dword ptr [ebp - 0xc], edx
            jmp L005658dd
    L005658fe:
            xor eax, eax
    L00565900:
            mov esp, ebp
            pop ebp
            ret
    }
}
