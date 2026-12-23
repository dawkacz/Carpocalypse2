/* Original assembly of S3BindAmbientSoundToOutlet. 3d.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056773c
int C2_NAKED C2_HOOK_FASTCALL S3BindAmbientSoundToOutlet(tS3_outlet* pOutlet, int pSound, tS3_sound_source* source, float pMax_distance, int pPeriod, int pRepeats, int pVolume, int pPitch, int pSpeed) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0xc
            mov dword ptr [ebp - 0xc], edx
            mov dword ptr [ebp - 8], ecx
            cmp dword ptr [gS3_enabled], 0
            je L0056786d
            cmp dword ptr [ebp + 8], 0
            jne L00567765
            mov eax, 0x13
            jmp L0056786f
    L00567765:
            mov ecx, dword ptr [ebp - 0xc]
            call S3GetDescriptorByID
            mov dword ptr [ebp - 4], eax
            cmp dword ptr [ebp - 4], 0
            jne L00567780
            mov eax, 6
            jmp L0056786f
    L00567780:
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax + 4], 0
            jne L005677b7
            mov ecx, dword ptr [ebp - 4]
            cmp dword ptr [ecx + 0x40], 0
            je L0056779f
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x30]
            and eax, 2
            test eax, eax
            je L005677b5
    L0056779f:
            mov ecx, dword ptr [ebp - 0xc]
            call S3LoadSample
            test eax, eax
            jne L005677b5
            mov eax, 8
            jmp L0056786f
    L005677b5:
            jmp L005677be
    L005677b7:
            xor eax, eax
            jmp L0056786f
    L005677be:
            cmp dword ptr [ebp + 0x18], 0xff
            jle L005677ce
            mov dword ptr [ebp + 0x18], 0xff
    L005677ce:
            cmp dword ptr [ebp + 0x18], 0
            jge L005677db
            mov dword ptr [ebp + 0x18], 0x80
    L005677db:
            cmp dword ptr [ebp + 0x1c], 0
            jge L005677e8
            mov dword ptr [ebp + 0x1c], 0x10000
    L005677e8:
            cmp dword ptr [ebp + 0x20], 0
            jge L005677f5
            mov dword ptr [ebp + 0x20], 0x10000
    L005677f5:
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 0x10], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [eax + 0x28], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x18]
            mov dword ptr [edx + 0x34], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [ecx + 0x2c], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp + 0x10]
            mov dword ptr [eax + 0x30], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x1c]
            mov dword ptr [edx + 0x38], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp + 0x20]
            mov dword ptr [ecx + 0x3c], edx
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [eax + 0x1c], 1
            xor ecx, ecx
            cmp dword ptr [ebp + 0x14], 0
            setle cl
            dec ecx
            and ecx, dword ptr [ebp + 0x14]
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [edx + 0x20], ecx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebp + 0x10]
            mov dword ptr [eax + 0x24], ecx
            mov edx, dword ptr [ebp + 8]
            mov dword ptr [edx], 0
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [eax + 0x40], 0
    L0056786d:
            xor eax, eax
    L0056786f:
            mov esp, ebp
            pop ebp
            ret 0x1c
    }
}
