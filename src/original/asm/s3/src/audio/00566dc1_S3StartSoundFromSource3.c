/* Original assembly of S3StartSoundFromSource3. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00566dc1
tS3_sound_tag C2_NAKED C2_HOOK_FASTCALL S3StartSoundFromSource3(tS3_sound_id pSound, tS3_sound_source* pSource, tS3_repeats pRepeats, tS3_volume pVolume, tS3_pitch pPitch, tS3_speed pSpeed) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x28
            mov dword ptr [ebp - 0x18], edx
            mov dword ptr [ebp - 0x14], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00567114
            cmp dword ptr [ebp - 0x18], 0
            jne L00566de7
            xor eax, eax
            jmp L00567116
    L00566de7:
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0xc], ecx
            mov ecx, dword ptr [ebp - 0x14]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L00566e12
            mov dword ptr [gS3_last_error], 6
            xor eax, eax
            jmp L00567116
    L00566e12:
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx + 4], 0
            je L00566e22
            xor eax, eax
            jmp L00567116
    L00566e22:
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax + 0x40], 0
            jne L00566e35
            mov eax, 0x13
            jmp L00567116
    L00566e35:
            cmp dword ptr [ebp + 0xc], 0xff
            jle L00566e45
            mov dword ptr [ebp + 0xc], 0xff
    L00566e45:
            cmp dword ptr [ebp + 0xc], 0
            jge L00566e64
            push 0x80
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0x14]
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0x10]
            call S3IRandomBetween__dup
            mov dword ptr [ebp + 0xc], eax
    L00566e64:
            push 0x78
            push 0
            push offset gS3_channel_template
            call memset
            add esp, 0xc
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [gS3_channel_template+0x50], ecx
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [gS3_channel_template+0x24], edx
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0x40]
            mov edx, dword ptr [ecx + 4]
            push edx
            mov eax, dword ptr [ebp - 4]
            mov edx, dword ptr [eax + 0x1c]
            mov ecx, dword ptr [ebp - 4]
            mov ecx, dword ptr [ecx + 0x18]
            call S3IRandomBetweenLog
            mov dword ptr [gS3_channel_template+0x10], eax
            cmp dword ptr [ebp + 0x10], -1
            jne L00566eb4
            mov dword ptr [ebp + 0x10], 0x10000
    L00566eb4:
            cmp dword ptr [ebp + 0x14], -1
            jne L00566ec1
            mov dword ptr [ebp + 0x14], 0x10000
    L00566ec1:
            fild dword ptr [gS3_channel_template+0x10]
            fstp dword ptr [ebp - 0x1c]
            push -0x10
            fild dword ptr [ebp + 0x10]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fst dword ptr [ebp - 0x20]
            fmul dword ptr [ebp - 0x1c]
            call _ftol
            mov dword ptr [gS3_channel_template+0x10], eax
            mov edx, dword ptr [ebp - 0xc]
            cmp dword ptr [edx + 0xc], 0
            jne L00566f22
            fild dword ptr [gS3_channel_template+0x10]
            fstp dword ptr [ebp - 0x24]
            push -0x10
            fild dword ptr [ebp + 0x14]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fst dword ptr [ebp - 0x28]
            fmul dword ptr [ebp - 0x24]
            call _ftol
            mov dword ptr [gS3_channel_template+0x10], eax
    L00566f22:
            mov eax, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [gS3_channel_template+0x54], eax
            mov ecx, dword ptr [ebp - 0x18]
            mov dword ptr [gS3_channel_template+0x74], ecx
            mov edx, dword ptr [ebp - 0x18]
            cmp dword ptr [edx + 0xc], 0
            jne L00566f55
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + 4]
            push ecx
            mov edx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [edx + 8]
            mov ecx, offset gS3_channel_template+0x44
            call S3CopyVector3
    L00566f55:
            mov dword ptr [gS3_channel_template+0x58], 0x43160000
            xor edx, edx
            mov ecx, offset gS3_channel_template
            call S3Calculate3D
            test eax, eax
            je L00567114
            mov eax, dword ptr [ebp - 4]
            mov edx, dword ptr [eax + 8]
            mov ecx, dword ptr [gS3_channel_template+0x24]
            call S3CalculatePriority
            mov dword ptr [ebp - 8], eax
            mov edx, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0xc]
            call S3AllocateChannel
            mov dword ptr [ebp - 0x10], eax
            cmp dword ptr [ebp - 0x10], 0
            jne L00566fac
            mov dword ptr [gS3_last_error], 0xa
            xor eax, eax
            jmp L00567116
    L00566fac:
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x40], 0
            je L00566fc2
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L00566fe9
    L00566fc2:
            mov ecx, dword ptr [ebp - 0x14]
            call S3LoadSample
            test eax, eax
            jne L00566fe9
            mov dword ptr [gS3_last_error], 8
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 8], 1
            xor eax, eax
            jmp L00567116
    L00566fe9:
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [gS3_channel_template+0x24]
            mov dword ptr [edx + 0x24], eax
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [gS3_channel_template+0x28]
            mov dword ptr [ecx + 0x28], edx
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [ebp - 0x10]
            add edx, 0x2c
            mov eax, dword ptr [gS3_channel_template+0x2c]
            mov dword ptr [edx], eax
            mov ecx, dword ptr [gS3_channel_template+0x30]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [gS3_channel_template+0x34]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp - 0x10]
            add ecx, 0x38
            mov edx, dword ptr [gS3_channel_template+0x38]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [gS3_channel_template+0x3c]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gS3_channel_template+0x40]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [ebp - 0x10]
            add eax, 0x44
            mov ecx, dword ptr [gS3_channel_template+0x44]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gS3_channel_template+0x48]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [gS3_channel_template+0x4c]
            mov dword ptr [eax + 8], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [gS3_channel_template+0x50]
            mov dword ptr [edx + 0x50], eax
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [gS3_channel_template+0x54]
            mov dword ptr [ecx + 0x54], edx
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [gS3_channel_template+0x58]
            mov dword ptr [eax + 0x58], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0x14], 1
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [ebp - 0x18]
            mov dword ptr [eax + 0x74], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [edx + 0x60], eax
            mov ecx, dword ptr [ebp - 0xc]
            call S3GenerateTag
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 0x1c], eax
            xor edx, edx
            cmp dword ptr [ebp + 8], 0
            setle dl
            dec edx
            and edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 0xc], edx
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 8], 0
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 4], 0
            mov ecx, dword ptr [ebp - 0x10]
            call S3ExecuteSampleFilterFuncs
            mov edx, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 0x10]
            call S3PlaySample
            test eax, eax
            jne L0056710c
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 8], 1
            mov dword ptr [gS3_last_error], 9
            xor eax, eax
            jmp L00567116
    L0056710c:
            mov ecx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ecx + 0x1c]
            jmp L00567116
    L00567114:
            xor eax, eax
    L00567116:
            mov esp, ebp
            pop ebp
            ret 0x10
    }
}
