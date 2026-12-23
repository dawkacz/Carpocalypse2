/* Original assembly of S3UpdateSoundSource. 3d.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00567875
void C2_NAKED C2_HOOK_FASTCALL S3UpdateSoundSource(tS3_outlet* outlet, tS3_sound_tag tag, tS3_sound_source* src, float pMax_distance_squared, int pPeriod, tS3_repeats pAmbient_repeats, tS3_volume pVolume, int pPitch, tS3_speed pSpeed) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x1c
            mov dword ptr [ebp - 0x14], edx
            mov dword ptr [ebp - 0x10], ecx
            mov dword ptr [ebp - 4], 0
            cmp dword ptr [gS3_enabled], 0
            je L00567ab2
            cmp dword ptr [ebp + 8], 0
            jne L005678a0
            jmp L00567ab2
    L005678a0:
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax]
            mov dword ptr [ebp - 0xc], ecx
            cmp dword ptr [ebp - 0x14], -1
            je L0056790f
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + 0x28]
            cmp eax, dword ptr [ebp - 0x14]
            je L0056790f
            mov ecx, dword ptr [ebp - 0x14]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 8], 0
            jne L005678cf
            jmp L00567ab2
    L005678cf:
            mov ecx, dword ptr [ebp - 8]
            cmp dword ptr [ecx + 4], 0
            jne L0056790f
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp - 0x14]
            mov dword ptr [edx + 0x28], eax
            mov ecx, dword ptr [ebp - 8]
            cmp dword ptr [ecx + 0x40], 0
            je L005678f7
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L00567908
    L005678f7:
            mov ecx, dword ptr [ebp - 0x14]
            call S3LoadSample
            test eax, eax
            jne L00567908
            jmp L00567ab2
    L00567908:
            mov dword ptr [ebp - 4], 1
    L0056790f:
            cmp dword ptr [ebp + 0x20], -1
            je L0056792b
            cmp dword ptr [ebp + 0x20], 1
            jge L00567922
            mov dword ptr [ebp + 0x20], 0x10000
    L00567922:
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x20]
            mov dword ptr [ecx + 0x3c], edx
    L0056792b:
            cmp dword ptr [ebp + 0x1c], -1
            je L005679bd
            cmp dword ptr [ebp + 0x1c], 1
            jge L00567942
            mov dword ptr [ebp + 0x1c], 0x10000
    L00567942:
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp + 0x1c]
            mov dword ptr [eax + 0x38], ecx
            cmp dword ptr [ebp - 0xc], 0
            je L005679bd
            mov edx, dword ptr [ebp - 0xc]
            cmp dword ptr [edx + 0x60], 0
            je L005679bd
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x60]
            cmp dword ptr [ecx + 4], 0
            jne L005679bd
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [eax + 0x40]
            mov edx, dword ptr [ecx + 4]
            push edx
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x1c]
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [eax + 0x60]
            mov ecx, dword ptr [ecx + 0x18]
            call S3IRandomBetweenLog
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 0x54], eax
            mov eax, dword ptr [ebp - 0xc]
            fild dword ptr [eax + 0x54]
            fstp qword ptr [ebp - 0x1c]
            push -0x10
            mov ecx, dword ptr [ebp + 8]
            fild dword ptr [ecx + 0x38]
            sub esp, 8
            fstp qword ptr [esp]
            call ldexp
            add esp, 0xc
            fmul qword ptr [ebp - 0x1c]
            call _ftol
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 0x54], eax
    L005679bd:
            cmp dword ptr [ebp + 0x14], -1
            je L005679e8
            xor eax, eax
            cmp dword ptr [ebp + 0x14], 0
            setle al
            dec eax
            and eax, dword ptr [ebp + 0x14]
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [ecx + 0x20], eax
            cmp dword ptr [ebp - 0xc], 0
            je L005679e8
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + 0x20]
            mov dword ptr [edx + 0xc], ecx
    L005679e8:
            cmp dword ptr [ebp + 0xc], 0xbf800000
            je L00567a09
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0xc]
            mov dword ptr [edx + 0x2c], eax
            cmp dword ptr [ebp - 0xc], 0
            je L00567a09
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [ecx + 0x58], edx
    L00567a09:
            cmp dword ptr [ebp + 0x10], -1
            je L00567a18
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp + 0x10]
            mov dword ptr [eax + 0x30], ecx
    L00567a18:
            cmp dword ptr [ebp + 0x18], -1
            je L00567a5e
            cmp dword ptr [ebp + 0x18], 0xff
            jle L00567a2e
            mov dword ptr [ebp + 0x18], 0xff
    L00567a2e:
            cmp dword ptr [ebp + 0x18], 0
            jge L00567a3b
            mov dword ptr [ebp + 0x18], 0
    L00567a3b:
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + 0x34]
            cmp eax, dword ptr [ebp + 0x18]
            je L00567a4f
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x18]
            mov dword ptr [ecx + 0x34], edx
    L00567a4f:
            cmp dword ptr [ebp - 0xc], 0
            je L00567a5e
            mov eax, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [ebp + 0x18]
            mov dword ptr [eax + 0x24], ecx
    L00567a5e:
            cmp dword ptr [ebp - 0xc], 0
            je L00567ab2
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x74]
            cmp eax, dword ptr [ebp + 8]
            je L00567a77
            mov ecx, dword ptr [ebp - 0xc]
            call S3StopChannel
    L00567a77:
            cmp dword ptr [ebp + 0x18], 0
            je L00567a83
            cmp dword ptr [ebp - 4], 0
            je L00567ab2
    L00567a83:
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [ecx + 0x14], 0
            mov edx, dword ptr [ebp - 0xc]
            mov dword ptr [edx + 8], 1
            mov ecx, dword ptr [ebp - 0xc]
            call S3StopChannel
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [eax], 0
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [ecx + 0x40], 0
    L00567ab2:
            mov esp, ebp
            pop ebp
            ret 0x1c
    }
}
