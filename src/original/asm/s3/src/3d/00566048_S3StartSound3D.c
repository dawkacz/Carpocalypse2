/* Original assembly of S3StartSound3D. 3d.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00566048
int C2_NAKED C2_HOOK_FASTCALL S3StartSound3D(tS3_outlet *pOutlet, int pSound, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x24
            mov dword ptr [ebp - 0x14], edx
            mov dword ptr [ebp - 0x10], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00566398
            mov ecx, dword ptr [ebp - 0x14]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L00566083
            mov dword ptr [gS3_last_error], 6
            xor eax, eax
            jmp L0056639a
    L00566083:
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax + 4], 0
            je L00566093
            xor eax, eax
            jmp L0056639a
    L00566093:
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x40], 0
            je L005660a9
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L005660c6
    L005660a9:
            mov ecx, dword ptr [ebp - 0x14]
            call S3LoadSample
            test eax, eax
            jne L005660c6
            mov dword ptr [gS3_last_error], 8
            xor eax, eax
            jmp L0056639a
    L005660c6:
            cmp dword ptr [ebp + 0x14], 0xff
            jle L005660d6
            mov dword ptr [ebp + 0x14], 0xff
    L005660d6:
            cmp dword ptr [ebp + 0x14], 0
            jge L005660f5
            push 0x80
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 0x14]
            mov eax, dword ptr [ebp - 4]
            mov ecx, dword ptr [eax + 0x10]
            call S3IRandomBetween__dup
            mov dword ptr [ebp + 0x14], eax
    L005660f5:
            push 0x78
            push 0
            push offset gS3_channel_template
            call memset
            add esp, 0xc
            mov dword ptr [gS3_channel_template+0x74], 0
            mov dword ptr [gS3_channel_template+0x58], 0x43160000
            mov ecx, dword ptr [ebp + 0x14]
            mov dword ptr [gS3_channel_template+0x24], ecx
            mov edx, dword ptr [ebp + 0x14]
            mov dword ptr [gS3_channel_template+0x50], edx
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
            cmp dword ptr [ebp + 0x18], -1
            jne L00566159
            mov dword ptr [ebp + 0x18], 0x10000
    L00566159:
            cmp dword ptr [ebp + 0x1c], -1
            jne L00566166
            mov dword ptr [ebp + 0x1c], 0x10000
    L00566166:
            fild dword ptr [gS3_channel_template+0x10]
            fstp dword ptr [ebp - 0x18]
            push -0x10
            fild dword ptr [ebp + 0x18]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fst dword ptr [ebp - 0x1c]
            fmul dword ptr [ebp - 0x18]
            call _ftol
            mov dword ptr [gS3_channel_template+0x10], eax
            mov edx, dword ptr [ebp - 0x10]
            cmp dword ptr [edx + 0xc], 0
            jne L005661c7
            fild dword ptr [gS3_channel_template+0x10]
            fstp dword ptr [ebp - 0x20]
            push -0x10
            fild dword ptr [ebp + 0x1c]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fst dword ptr [ebp - 0x24]
            fmul dword ptr [ebp - 0x20]
            call _ftol
            mov dword ptr [gS3_channel_template+0x10], eax
    L005661c7:
            mov dword ptr [gS3_channel_template+0x28], 0
            mov eax, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [gS3_channel_template+0x54], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ecx]
            mov dword ptr [gS3_channel_template+0x2c], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [gS3_channel_template+0x30], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [gS3_channel_template+0x34], eax
            mov ecx, dword ptr [ebp + 0xc]
            mov edx, dword ptr [ecx]
            mov dword ptr [gS3_channel_template+0x38], edx
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [gS3_channel_template+0x3c], ecx
            mov edx, dword ptr [ebp + 0xc]
            mov eax, dword ptr [edx + 8]
            mov dword ptr [gS3_channel_template+0x40], eax
            xor edx, edx
            mov ecx, offset gS3_channel_template
            call S3Calculate3D
            test eax, eax
            je L00566398
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [gS3_channel_template+0x24]
            call S3CalculatePriority
            mov dword ptr [ebp - 8], eax
            mov edx, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0x10]
            call S3AllocateChannel
            mov dword ptr [ebp - 0xc], eax
            cmp dword ptr [ebp - 0xc], 0
            jne L0056626c
            mov dword ptr [gS3_last_error], 0xa
            xor eax, eax
            jmp L0056639a
    L0056626c:
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [gS3_channel_template+0x24]
            mov dword ptr [edx + 0x24], eax
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [gS3_channel_template+0x28]
            mov dword ptr [ecx + 0x28], edx
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [gS3_channel_template+0x10]
            mov dword ptr [eax + 0x10], ecx
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 0x14], 1
            mov eax, dword ptr [ebp - 0xc]
            mov dword ptr [eax + 0x74], 0
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ebp - 4]
            mov dword ptr [ecx + 0x60], edx
            mov eax, dword ptr [ebp - 0xc]
            mov dword ptr [eax + 8], 0
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ecx + 4], 0
            mov edx, dword ptr [ebp - 0xc]
            add edx, 0x2c
            mov eax, dword ptr [gS3_channel_template+0x2c]
            mov dword ptr [edx], eax
            mov ecx, dword ptr [gS3_channel_template+0x30]
            mov dword ptr [edx + 4], ecx
            mov eax, dword ptr [gS3_channel_template+0x34]
            mov dword ptr [edx + 8], eax
            mov ecx, dword ptr [ebp - 0xc]
            add ecx, 0x44
            mov edx, dword ptr [gS3_channel_template+0x44]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [gS3_channel_template+0x48]
            mov dword ptr [ecx + 4], eax
            mov edx, dword ptr [gS3_channel_template+0x4c]
            mov dword ptr [ecx + 8], edx
            mov eax, dword ptr [ebp - 0xc]
            add eax, 0x38
            mov ecx, dword ptr [gS3_channel_template+0x38]
            mov dword ptr [eax], ecx
            mov edx, dword ptr [gS3_channel_template+0x3c]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [gS3_channel_template+0x40]
            mov dword ptr [eax + 8], ecx
            xor edx, edx
            cmp dword ptr [ebp + 0x10], 0
            setle dl
            dec edx
            and edx, dword ptr [ebp + 0x10]
            mov eax, dword ptr [ebp - 0xc]
            mov dword ptr [eax + 0xc], edx
            mov ecx, dword ptr [ebp - 0x10]
            call S3GenerateTag
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [gS3_channel_template+0x50]
            mov dword ptr [edx + 0x50], eax
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [gS3_channel_template+0x54]
            mov dword ptr [ecx + 0x54], edx
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [gS3_channel_template+0x58]
            mov dword ptr [eax + 0x58], ecx
            mov ecx, dword ptr [ebp - 0xc]
            call S3ExecuteSampleFilterFuncs
            mov edx, dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 0xc]
            call S3PlaySample
            test eax, eax
            jne L00566390
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 8], 1
            mov dword ptr [gS3_last_error], 9
            xor eax, eax
            jmp L0056639a
    L00566390:
            mov eax, dword ptr [ebp - 0xc]
            mov eax, dword ptr [eax + 0x1c]
            jmp L0056639a
    L00566398:
            xor eax, eax
    L0056639a:
            mov esp, ebp
            pop ebp
            ret 0x18
    }
}
