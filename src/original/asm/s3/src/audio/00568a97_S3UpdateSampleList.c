/* Original assembly of S3UpdateSampleList. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00568a97
void C2_NAKED C2_HOOK_FASTCALL S3UpdateSampleList(int* pOld_sample_ids, int pOld_count, int* pNew_sample_ids, int pNew_count) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x1c
            mov dword ptr [ebp - 0x1c], edx
            mov dword ptr [ebp - 0x18], ecx
            cmp dword ptr [gS3_enabled], 0
            je L00568bd6
            mov eax, dword ptr [ebp - 0x1c]
            mov dword ptr [ebp - 8], eax
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 0x18]
            mov eax, dword ptr [edx + ecx*4 - 4]
            mov dword ptr [ebp - 0x14], eax
    L00568ac3:
            cmp dword ptr [ebp - 8], 0
            je L00568b43
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [ebp - 0x10], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + edx*4 - 4]
            mov dword ptr [ebp - 4], ecx
            mov dword ptr [ebp - 0xc], 0
    L00568ae3:
            cmp dword ptr [ebp - 0x10], 0
            je L00568b16
            cmp dword ptr [ebp - 0xc], 0
            jne L00568b16
            mov edx, dword ptr [ebp - 0x14]
            cmp edx, dword ptr [ebp - 4]
            jne L00568afe
            mov dword ptr [ebp - 0xc], 1
    L00568afe:
            mov eax, dword ptr [ebp - 0x10]
            sub eax, 1
            mov dword ptr [ebp - 0x10], eax
            mov ecx, dword ptr [ebp - 0x10]
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [edx + ecx*4 - 4]
            mov dword ptr [ebp - 4], eax
            jmp L00568ae3
    L00568b16:
            cmp dword ptr [ebp - 0xc], 0
            jne L00568b2b
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [edx + ecx*4 - 4]
            call S3ReleaseSound
    L00568b2b:
            mov eax, dword ptr [ebp - 8]
            sub eax, 1
            mov dword ptr [ebp - 8], eax
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ebp - 0x18]
            mov eax, dword ptr [edx + ecx*4 - 4]
            mov dword ptr [ebp - 0x14], eax
            jmp L00568ac3
    L00568b43:
            mov ecx, dword ptr [ebp + 0xc]
            mov dword ptr [ebp - 0x10], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + edx*4 - 4]
            mov dword ptr [ebp - 4], ecx
    L00568b56:
            cmp dword ptr [ebp - 0x10], 0
            je L00568bd6
            mov edx, dword ptr [ebp - 0x1c]
            mov dword ptr [ebp - 8], edx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [ebp - 0x18]
            mov edx, dword ptr [ecx + eax*4 - 4]
            mov dword ptr [ebp - 0x14], edx
            mov dword ptr [ebp - 0xc], 0
    L00568b76:
            cmp dword ptr [ebp - 8], 0
            je L00568ba9
            cmp dword ptr [ebp - 0xc], 0
            jne L00568ba9
            mov eax, dword ptr [ebp - 4]
            cmp eax, dword ptr [ebp - 0x14]
            jne L00568b91
            mov dword ptr [ebp - 0xc], 1
    L00568b91:
            mov ecx, dword ptr [ebp - 8]
            sub ecx, 1
            mov dword ptr [ebp - 8], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [ebp - 0x18]
            mov ecx, dword ptr [eax + edx*4 - 4]
            mov dword ptr [ebp - 0x14], ecx
            jmp L00568b76
    L00568ba9:
            cmp dword ptr [ebp - 0xc], 0
            jne L00568bbe
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + edx*4 - 4]
            call S3LoadSample
    L00568bbe:
            mov ecx, dword ptr [ebp - 0x10]
            sub ecx, 1
            mov dword ptr [ebp - 0x10], ecx
            mov edx, dword ptr [ebp - 0x10]
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [eax + edx*4 - 4]
            mov dword ptr [ebp - 4], ecx
            jmp L00568b56
    L00568bd6:
            mov esp, ebp
            pop ebp
            ret 8
    }
}
