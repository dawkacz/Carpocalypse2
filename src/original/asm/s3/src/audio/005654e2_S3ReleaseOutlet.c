/* Original assembly of S3ReleaseOutlet. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005654e2
tS3_error_codes C2_NAKED C2_HOOK_FASTCALL S3ReleaseOutlet(tS3_outlet* pOutlet) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x14
            mov dword ptr [ebp - 0x14], ecx
            cmp dword ptr [ebp - 0x14], 0
            jne L005654f8
            mov eax, 6
            jmp L0056556d
    L005654f8:
            mov ecx, dword ptr [ebp - 0x14]
            call S3UnbindChannels
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [eax + 0x14]
            mov dword ptr [ebp - 4], ecx
            mov edx, dword ptr [ebp - 0x14]
            mov eax, dword ptr [edx + 0x18]
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 4], 0
            je L00565523
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x18], edx
            jmp L0056552b
    L00565523:
            mov eax, dword ptr [ebp - 8]
            mov dword ptr [gS3_state+0xc], eax
    L0056552b:
            cmp dword ptr [ebp - 8], 0
            je L0056553a
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 4]
            mov dword ptr [ecx + 0x14], edx
    L0056553a:
            cmp dword ptr [gS3_state], 0
            je L00565563
            mov eax, dword ptr [gS3_state]
            sub eax, 1
            mov dword ptr [gS3_state], eax
            cmp dword ptr [gS3_state], 0
            jne L00565563
            mov dword ptr [gS3_state+0xc], 0
    L00565563:
            mov ecx, dword ptr [ebp - 0x14]
            call S3MemFree
            xor eax, eax
    L0056556d:
            mov esp, ebp
            pop ebp
            ret
    }
}
