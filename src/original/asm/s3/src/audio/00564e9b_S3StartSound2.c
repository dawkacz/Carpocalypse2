/* Original assembly of S3StartSound2. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00564e9b
int C2_NAKED C2_HOOK_FASTCALL S3StartSound2(tS3_outlet* pOutlet, tS3_sound_id pSound, unsigned int pRepeats, int pLeft_volume, int pRight_volume,  tS32 pLeft_pitch, tS32 pRight_pitch) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x2c
            push esi
            mov dword ptr [ebp - 0x18], edx
            mov dword ptr [ebp - 0x14], ecx
            cmp dword ptr [gS3_enabled], 0
            je L005651bb
            mov ecx, dword ptr [ebp - 0x18]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 8], 0
            jne L00564ed7
            mov dword ptr [gS3_last_error], 6
            xor eax, eax
            jmp L005651bd
    L00564ed7:
            cmp dword ptr [ebp + 0xc], 0
            jge L00564ee4
            mov dword ptr [ebp + 0xc], 0x80
    L00564ee4:
            cmp dword ptr [ebp + 0x10], 0
            jge L00564ef1
            mov dword ptr [ebp + 0x10], 0x80
    L00564ef1:
            cmp dword ptr [ebp + 0xc], 0xff
            jle L00564f01
            mov dword ptr [ebp + 0xc], 0xff
    L00564f01:
            cmp dword ptr [ebp + 0x10], 0xff
            jle L00564f11
            mov dword ptr [ebp + 0x10], 0xff
    L00564f11:
            mov eax, dword ptr [ebp + 0x10]
            sub eax, dword ptr [ebp + 0xc]
            mov dword ptr [ebp - 0x1c], eax
            fild dword ptr [ebp - 0x1c]
            fdiv dword ptr [gMatchFloat_0058d4d0]
            fstp dword ptr [ebp - 4]
            mov ecx, dword ptr [ebp - 8]
            mov esi, dword ptr [ecx + 8]
            mov eax, dword ptr [ebp + 0xc]
            add eax, dword ptr [ebp + 0x10]
            cdq
            sub eax, edx
            mov ecx, eax
            sar ecx, 1
            mov edx, esi
            call S3CalculatePriority
            mov dword ptr [ebp - 0xc], eax
            mov edx, dword ptr [ebp - 0xc]
            mov ecx, dword ptr [ebp - 0x14]
            call S3AllocateChannel
            mov dword ptr [ebp - 0x10], eax
            cmp dword ptr [ebp - 0x10], 0
            jne L00564f68
            mov dword ptr [gS3_last_error], 0xa
            xor eax, eax
            jmp L005651bd
    L00564f68:
            mov edx, dword ptr [ebp - 8]
            cmp dword ptr [edx + 4], 2
            jne L00564f73
            jmp L00564fb9
    L00564f73:
            mov eax, dword ptr [ebp - 8]
            cmp dword ptr [eax + 4], 0
            jne L00564fb9
            mov ecx, dword ptr [ebp - 8]
            cmp dword ptr [ecx + 0x40], 0
            jne L00564fb9
            mov ecx, dword ptr [ebp - 0x18]
            call S3LoadSample
            test eax, eax
            je L00564f9e
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L00564fb9
    L00564f9e:
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 8], 1
            mov dword ptr [gS3_last_error], 8
            xor eax, eax
            jmp L005651bd
    L00564fb9:
            mov edx, dword ptr [ebp - 0x10]
            cmp dword ptr [edx + 0x60], 0
            je L00564fe6
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [eax + 0x60]
            cmp dword ptr [ecx + 4], 1
            jne L00564fe6
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [edx + 0x60]
            mov ecx, dword ptr [eax]
            cmp ecx, dword ptr [ebp - 0x18]
            je L00564fe6
            mov edx, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [edx + 0x1c]
            call S3ClearBufferOfMidiChannel
    L00564fe6:
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 0x14], 0
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x60], edx
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 8], 0
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 4], 0
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [edx + 0x20], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0x74], 0
            xor eax, eax
            cmp dword ptr [ebp + 8], 0
            setle al
            dec eax
            and eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 0xc], eax
            mov edx, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0x10]
            call S3CalculateRandomizedFields
            mov eax, dword ptr [ebp + 0xc]
            add eax, dword ptr [ebp + 0x10]
            cdq
            sub eax, edx
            sar eax, 1
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0x24], eax
            mov eax, dword ptr [ebp - 0x10]
            mov ecx, dword ptr [ebp - 4]
            mov dword ptr [eax + 0x28], ecx
            mov ecx, dword ptr [ebp - 0x14]
            call S3GenerateTag
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 0x1c], eax
            cmp dword ptr [ebp + 0x14], -1
            jne L00565076
            mov dword ptr [ebp + 0x14], 0x10000
    L00565076:
            cmp dword ptr [ebp + 0x18], -1
            jne L00565083
            mov dword ptr [ebp + 0x18], 0x10000
    L00565083:
            mov eax, dword ptr [ebp - 0x10]
            fild dword ptr [eax + 0x10]
            fstp qword ptr [ebp - 0x24]
            push -0x10
            fild dword ptr [ebp + 0x14]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call ldexp
            add esp, 0xc
            fmul qword ptr [ebp - 0x24]
            call _ftol
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 0x10], eax
            mov edx, dword ptr [ebp - 0x14]
            cmp dword ptr [edx + 0xc], 0
            jne L005650e0
            mov eax, dword ptr [ebp - 0x10]
            fild dword ptr [eax + 0x10]
            fstp qword ptr [ebp - 0x2c]
            push -0x10
            fild dword ptr [ebp + 0x18]
            sub esp, 8
            _emit 0xdd
        _emit 0x1c
        _emit 0x24
            call ldexp
            add esp, 0xc
            fmul qword ptr [ebp - 0x2c]
            call _ftol
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 0x10], eax
    L005650e0:
            mov edx, dword ptr [ebp - 8]
            cmp dword ptr [edx + 4], 1
            jne L0056510f
            mov eax, dword ptr [ebp - 8]
            cmp dword ptr [eax + 0x40], 0
            jne L0056510f
            mov ecx, dword ptr [ebp - 0x10]
            call S3MIDILoadSong
            test eax, eax
            je L0056510f
            mov ecx, dword ptr [ebp - 0x10]
            mov dword ptr [ecx + 8], 1
            xor eax, eax
            jmp L005651bd
    L0056510f:
            mov edx, dword ptr [ebp - 0x10]
            cmp dword ptr [edx + 0x20], 0
            jne L00565149
            mov ecx, dword ptr [ebp - 0x10]
            call S3ExecuteSampleFilterFuncs
            mov edx, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0x10]
            call S3PlaySample
            test eax, eax
            jne L00565147
            mov eax, dword ptr [ebp - 0x10]
            mov dword ptr [eax + 8], 1
            mov dword ptr [gS3_last_error], 9
            xor eax, eax
            jmp L005651bd
    L00565147:
            jmp L005651b3
    L00565149:
            mov ecx, dword ptr [ebp - 0x10]
            cmp dword ptr [ecx + 0x20], 1
            jne L00565186
            mov ecx, dword ptr [ebp - 0x10]
            call S3PlayMIDI
            test eax, eax
            je L00565176
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 8], 1
            mov dword ptr [gS3_last_error], 0xf
            xor eax, eax
            jmp L005651bd
    L00565176:
            mov eax, dword ptr [ebp - 0x10]
            mov edx, dword ptr [eax + 0x24]
            mov ecx, dword ptr [ebp - 0x10]
            call S3SetMIDIVolume
            jmp L005651b3
    L00565186:
            mov ecx, dword ptr [ebp - 0x10]
            cmp dword ptr [ecx + 0x20], 2
            jne L005651b3
            mov ecx, dword ptr [ebp - 0x10]
            call S3PlayCDA
            test eax, eax
            je L005651b3
            mov edx, dword ptr [ebp - 0x10]
            mov dword ptr [edx + 8], 1
            mov dword ptr [gS3_last_error], 0x10
            xor eax, eax
            jmp L005651bd
    L005651b3:
            mov eax, dword ptr [ebp - 0x10]
            mov eax, dword ptr [eax + 0x1c]
            jmp L005651bd
    L005651bb:
            xor eax, eax
    L005651bd:
            pop esi
            mov esp, ebp
            pop ebp
            ret 0x14
    }
}
