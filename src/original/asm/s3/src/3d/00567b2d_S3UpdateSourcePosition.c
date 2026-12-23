/* Original assembly of S3UpdateSourcePosition. 3d.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00567b2d
int C2_NAKED C2_HOOK_FASTCALL S3UpdateSourcePosition(tS3_sound_source *pSource) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x24
            mov dword ptr [ebp - 0x14], ecx
            cmp dword ptr [ebp - 0x14], 0
            jne L00567b43
            xor eax, eax
            jmp L00567ea1
    L00567b43:
            cmp dword ptr [gS3_enabled], 0
            je L00567e8c
            mov eax, dword ptr [ebp - 0x14]
            cmp dword ptr [eax + 0x1c], 0
            je L00567e8c
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ecx + 0x10]
            mov dword ptr [ebp - 0xc], edx
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [eax + 0x28]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L00567b8b
            mov dword ptr [gS3_last_error], 6
            xor eax, eax
            jmp L00567ea1
    L00567b8b:
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x40], 0
            jne L00567b9e
            mov eax, 0x13
            jmp L00567ea1
    L00567b9e:
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 4], 0
            je L00567bae
            xor eax, eax
            jmp L00567ea1
    L00567bae:
            push 0x78
            push 0
            push offset gS3_channel_template
            call memset
            add esp, 0xc
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [eax + 0x34]
            mov dword ptr [gS3_channel_template+0x50], ecx
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x40]
            mov ecx, dword ptr [eax + 4]
            push ecx
            mov edx, dword ptr [ebp - 4]
            mov edx, dword ptr [edx + 0x1c]
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0x18]
            call S3IRandomBetweenLog
            mov dword ptr [gS3_channel_template+0x10], eax
            mov ecx, dword ptr [ebp - 0x14]
            cmp dword ptr [ecx + 0x38], 0
            jge L00567bfe
            mov edx, dword ptr [ebp - 0x14]
            mov dword ptr [edx + 0x38], 0x10000
    L00567bfe:
            mov eax, dword ptr [ebp - 0x14]
            cmp dword ptr [eax + 0x3c], 0
            jge L00567c11
            mov ecx, dword ptr [ebp - 0x14]
            mov dword ptr [ecx + 0x3c], 0x10000
    L00567c11:
            fild dword ptr [gS3_channel_template+0x10]
            fstp qword ptr [ebp - 0x1c]
            push -0x10
            mov edx, dword ptr [ebp - 0x14]
            fild dword ptr [edx + 0x38]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fmul qword ptr [ebp - 0x1c]
            call _ftol
            mov dword ptr [gS3_channel_template+0x10], eax
            mov eax, dword ptr [ebp - 0xc]
            cmp dword ptr [eax + 0xc], 0
            jne L00567c72
            fild dword ptr [gS3_channel_template+0x10]
            fstp qword ptr [ebp - 0x24]
            push -0x10
            mov ecx, dword ptr [ebp - 0x14]
            fild dword ptr [ecx + 0x3c]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fmul qword ptr [ebp - 0x24]
            call _ftol
            mov dword ptr [gS3_channel_template+0x10], eax
    L00567c72:
            mov edx, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [gS3_channel_template+0x54], edx
            mov eax, dword ptr [ebp - 0x14]
            mov dword ptr [gS3_channel_template+0x74], eax
            mov ecx, dword ptr [ebp - 0x14]
            cmp dword ptr [ecx + 0xc], 0
            jne L00567ca6
            mov edx, dword ptr [ebp - 0x14]
            mov eax, dword ptr [edx + 4]
            push eax
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ecx + 8]
            mov ecx, offset gS3_channel_template+0x44
            call S3CopyVector3
    L00567ca6:
            mov edx, dword ptr [ebp - 0x14]
            mov eax, dword ptr [edx + 0x2c]
            mov dword ptr [gS3_channel_template+0x58], eax
            mov edx, 1
            mov ecx, offset gS3_channel_template
            call S3Calculate3D
            test eax, eax
            je L00567e8c
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [gS3_channel_template+0x24]
            call S3CalculatePriority
            mov dword ptr [ebp - 8], eax
            mov edx, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0xc]
            call S3AllocateChannel
            mov dword ptr [ebp - 0x10], eax
            cmp dword ptr [ebp - 0x10], 0
            jne L00567d14
            mov dword ptr [gS3_last_error], 0xa
            mov edx, dword ptr [ebp - 0x14]
            mov dword ptr [edx + 0x40], 0
            mov eax, dword ptr [ebp - 0x14]
            mov dword ptr [eax], 0
            xor eax, eax
            jmp L00567ea1
    L00567d14:
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x40], 0
            je L00567d2a
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L00567d54
    L00567d2a:
            mov ecx, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [ecx + 0x28]
            call S3LoadSample
            test eax, eax
            jne L00567d54
            mov dword ptr [gS3_last_error], 8
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 8], 1
            xor eax, eax
            jmp L00567ea1
    L00567d54:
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
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [gS3_channel_template+0x58]
            mov dword ptr [ecx + 0x58], edx
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 0x14], 2
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ebp - 0x14]
            mov dword ptr [ecx + 0x74], edx
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [ebp - 4]
            mov dword ptr [eax + 0x60], ecx
            mov ecx, dword ptr [ebp - 0xc]
            call S3GenerateTag
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0x1c], eax
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [ebp - 0x14]
            mov edx, dword ptr [ecx + 0x20]
            mov dword ptr [eax + 0xc], edx
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 8], 0
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 4], 0
            mov ecx, dword ptr [ebp - 0x10]
            call S3ExecuteSampleFilterFuncs
            mov edx, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 0x10]
            call S3PlaySample
            test eax, eax
            jne L00567e70
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 8], 1
            mov dword ptr [gS3_last_error], 9
            xor eax, eax
            jmp L00567ea1
    L00567e70:
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ecx + 0x1c]
            mov dword ptr [eax + 0x40], edx
            mov eax, dword ptr [ebp - 0x14]
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [edx + 0x1c]
            jmp L00567ea1
    L00567e8c:
            mov eax, dword ptr [ebp - 0x14]
            mov dword ptr [eax + 0x40], 0
            mov ecx, dword ptr [ebp - 0x14]
            mov dword ptr [ecx], 0
            xor eax, eax
    L00567ea1:
            mov esp, ebp
            pop ebp
            ret
    }
}
