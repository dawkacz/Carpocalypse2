/* Original assembly of FUN_005667af. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005667af
int C2_NAKED C2_HOOK_FASTCALL FUN_005667af(int pSound_id, tS3_sound_source* pSource) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x1c
            mov dword ptr [ebp - 0x18], edx
            mov dword ptr [ebp - 0x14], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00566a4e
            cmp dword ptr [ebp - 0x18], 0
            jne L005667d5
            xor eax, eax
            jmp L00566a50
    L005667d5:
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0xc], ecx
            mov ecx, dword ptr [ebp - 0x14]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L00566800
            mov dword ptr [gS3_last_error], 6
            xor eax, eax
            jmp L00566a50
    L00566800:
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 0x40], 0
            jne L00566813
            mov eax, 0x13
            jmp L00566a50
    L00566813:
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax + 4], 0
            je L00566823
            xor eax, eax
            jmp L00566a50
    L00566823:
            push 0x78
            push 0
            push offset gS3_channel_template
            call memset
            add esp, 0xc
            mov ecx, dword ptr [ebp - 0x18]
            mov dword ptr [gS3_channel_template+0x74], ecx
            mov edx, dword ptr [ebp - 0x18]
            cmp dword ptr [edx + 0xc], 0
            jne L0056685d
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 4]
            push ecx
            mov edx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [edx + 8]
            mov ecx, offset gS3_channel_template+0x44
            call S3CopyVector3
    L0056685d:
            mov edx, dword ptr [ebp - 4]
            mov ecx, offset gS3_channel_template
            call S3CalculateRandomizedFields
            mov dword ptr [gS3_channel_template+0x58], 0x43160000
            mov eax, dword ptr [gS3_channel_template+0x50]
            mov dword ptr [gS3_channel_template+0x50], eax
            mov ecx, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [gS3_channel_template+0x54], ecx
            xor edx, edx
            mov ecx, offset gS3_channel_template
            call S3Calculate3D
            test eax, eax
            je L00566a4e
            mov edx, dword ptr [ebp - 4]
            mov edx, dword ptr [edx + 8]
            mov ecx, dword ptr [gS3_channel_template+0x24]
            call S3CalculatePriority
            mov dword ptr [ebp - 8], eax
            mov edx, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0xc]
            call S3AllocateChannel
            mov dword ptr [ebp - 0x10], eax
            cmp dword ptr [ebp - 0x10], 0
            jne L005668d7
            mov dword ptr [gS3_last_error], 0xa
            xor eax, eax
            jmp L00566a50
    L005668d7:
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [gS3_channel_template+0x24]
            mov dword ptr [eax + 0x24], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [gS3_channel_template+0x28]
            mov dword ptr [edx + 0x28], eax
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [ebp - 0x10]
            add eax, 0x2c
            mov ecx, dword ptr [gS3_channel_template+0x2c]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gS3_channel_template+0x30]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [gS3_channel_template+0x34]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [ebp - 0x10]
            add edx, 0x38
            mov eax, dword ptr [gS3_channel_template+0x38]
            mov dword ptr [edx], eax
            mov ecx, dword ptr [gS3_channel_template+0x3c]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [gS3_channel_template+0x40]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp - 0x10]
            add ecx, 0x44
            mov edx, dword ptr [gS3_channel_template+0x44]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [gS3_channel_template+0x48]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gS3_channel_template+0x4c]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [gS3_channel_template+0x50]
            mov dword ptr [eax + 0x50], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [gS3_channel_template+0x54]
            mov dword ptr [edx + 0x54], eax
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x40], 0
            je L00566984
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L005669ab
    L00566984:
            mov ecx, dword ptr [ebp - 0x14]
            call S3LoadSample
            test eax, eax
            jne L005669ab
            mov dword ptr [gS3_last_error], 8
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 8], 1
            xor eax, eax
            jmp L00566a50
    L005669ab:
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0x58], 0x43160000
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 0x14], 1
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ebp - 0x18]
            mov dword ptr [ecx + 0x74], edx
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [ebp - 4]
            mov dword ptr [eax + 0x60], ecx
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 0xc], 0
            jg L005669e3
            mov dword ptr [ebp - 0x1c], 0
            jmp L005669ec
    L005669e3:
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [ebp - 0x1c], ecx
    L005669ec:
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp - 0x1c]
            mov dword ptr [edx + 0xc], eax
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 8], 0
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 4], 0
            mov ecx, dword ptr [ebp - 0xc]
            call S3GenerateTag
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 0x1c], eax
            mov ecx, dword ptr [ebp - 0x10]
            call S3ExecuteSampleFilterFuncs
            mov edx, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 0x10]
            call S3PlaySample
            test eax, eax
            jne L00566a46
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 8], 1
            mov dword ptr [gS3_last_error], 9
            xor eax, eax
            jmp L00566a50
    L00566a46:
            mov eax, dword ptr [ebp - 0x10]
            mov eax, dword ptr [eax + 0x1c]
            jmp L00566a50
    L00566a4e:
            xor eax, eax
    L00566a50:
            mov esp, ebp
            pop ebp
            ret
    }
}
