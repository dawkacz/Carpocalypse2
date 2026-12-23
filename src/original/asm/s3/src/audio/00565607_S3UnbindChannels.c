/* Original assembly of S3UnbindChannels. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00565607
int C2_NAKED C2_HOOK_FASTCALL S3UnbindChannels(tS3_outlet* pOutlet) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0xc
            mov dword ptr [ebp - 0xc], ecx
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 8], ecx
    L00565619:
            cmp dword ptr [ebp - 8], 0
            je L005656a4
            mov edx, dword ptr [ebp - 8]
            cmp dword ptr [edx], 0
            je L00565647
            mov eax, dword ptr [ebp - 8]
            mov dword ptr [eax + 4], 1
            mov ecx, dword ptr [ebp - 8]
            call S3StopChannel
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 8], 1
    L00565647:
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx + 0x64]
            mov dword ptr [ebp - 4], eax
            mov ecx, dword ptr [ebp - 8]
            call S3NotifyUnbindChannel
            cmp dword ptr [gS3_unbound_channels], 0
            jne L00565675
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [gS3_unbound_channels], ecx
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [gS3_last_unbound_channel], edx
            jmp L00565689
    L00565675:
            mov eax, dword ptr [gS3_last_unbound_channel]
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [eax + 0x64], ecx
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [gS3_last_unbound_channel], edx
    L00565689:
            push 0x78
            push 0
            mov eax, dword ptr [ebp - 8]
            push eax
            call memset
            add esp, 0xc
            mov ecx, dword ptr [ebp - 4]
            mov dword ptr [ebp - 8], ecx
            jmp L00565619
    L005656a4:
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 0x10], 0
            mov eax, 1
            mov esp, ebp
            pop ebp
            ret
    }
}
