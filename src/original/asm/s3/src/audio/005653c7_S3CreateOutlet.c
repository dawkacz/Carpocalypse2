/* Original assembly of S3CreateOutlet. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005653c7
C2_NAKED tS3_outlet* C2_HOOK_FASTCALL S3CreateOutlet(int pCount_channels_1, int pCount_channels_2) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x1c
            mov dword ptr [ebp - 0x1c], edx
            mov dword ptr [ebp - 0x18], ecx
            mov edx, dword ptr [ebp - 0x1c]
            mov ecx, dword ptr [ebp - 0x18]
            call S3GetCountChannels
            mov dword ptr [ebp - 0xc], eax
            cmp dword ptr [ebp - 0xc], 0
            jne L005653f8
            mov dword ptr [gS3_last_error], 0xa
            xor eax, eax
            jmp L005654de
    L005653f8:
            mov dl, 0xe5
            mov ecx, 0x20
            call S3MemAllocate
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 8], 0
            jne L0056541e
            mov dword ptr [gS3_last_error], 3
            xor eax, eax
            jmp L005654de
    L0056541e:
            push 0x20
            push 0
            mov eax, dword ptr [ebp - 8]
            push eax
            call memset
            add esp, 0xc
            mov edx, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [ebp - 8]
            call S3CreateOutletChannels
            mov dword ptr [ebp - 4], eax
            mov ecx, dword ptr [ebp - 4]
            cmp ecx, dword ptr [ebp - 0xc]
            jne L00565453
            mov ecx, dword ptr [ebp - 8]
            call S3MemFree
            xor eax, eax
            jmp L005654de
    L00565453:
            mov edx, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 0x14], edx
            cmp dword ptr [ebp - 0x14], 0
            jne L0056546c
            mov eax, dword ptr [ebp - 8]
            mov dword ptr [gS3_state+0xc], eax
            jmp L00565492
    L0056546c:
            mov ecx, dword ptr [ebp - 0x14]
            cmp dword ptr [ecx + 0x18], 0
            je L00565480
            mov edx, dword ptr [ebp - 0x14]
            mov eax, dword ptr [edx + 0x18]
            mov dword ptr [ebp - 0x14], eax
            jmp L0056546c
    L00565480:
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x18], edx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0x14]
            mov dword ptr [eax + 0x14], ecx
    L00565492:
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [edx + 8], 0xff
            mov eax, dword ptr [ebp - 0xc]
            sub eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [gS3_state+0x8]
            mov dword ptr [edx], eax
            mov ecx, dword ptr [gS3_state+0x8]
            add ecx, 1
            mov dword ptr [gS3_state+0x8], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [gPD_S3_config+0x1c]
            mov dword ptr [edx + 0xc], eax
            mov ecx, dword ptr [gS3_state]
            add ecx, 1
            mov dword ptr [gS3_state], ecx
            mov eax, dword ptr [ebp - 8]
    L005654de:
            mov esp, ebp
            pop ebp
            ret
    }
}
