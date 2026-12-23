/* Original assembly of S3CheckWavHeader. sample.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00568ee0
int C2_NAKED C2_HOOK_FASTCALL S3CheckWavHeader(tS3_wav_file* pWav_buffer, tS3_wav_chunk_info_header** pWav_format_info_header, void** pSamples, int* pSample_size) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x20
            mov dword ptr [ebp - 0x1c], edx
            mov dword ptr [ebp - 0x18], ecx
            cmp dword ptr [ebp - 0x1c], 0
            je L00568efb
            mov eax, dword ptr [ebp - 0x1c]
            mov dword ptr [eax], 0
    L00568efb:
            cmp dword ptr [ebp + 8], 0
            je L00568f0a
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [ecx], 0
    L00568f0a:
            cmp dword ptr [ebp + 0xc], 0
            je L00568f19
            mov edx, dword ptr [ebp + 0xc]
            mov dword ptr [edx], 0
    L00568f19:
            mov eax, dword ptr [ebp - 0x18]
            mov dword ptr [ebp - 8], eax
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx]
            mov dword ptr [ebp - 0x10], edx
            mov eax, dword ptr [ebp - 8]
            add eax, 4
            mov dword ptr [ebp - 8], eax
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx]
            mov dword ptr [ebp - 0xc], edx
            mov eax, dword ptr [ebp - 8]
            add eax, 4
            mov dword ptr [ebp - 8], eax
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx]
            mov dword ptr [ebp - 4], edx
            mov eax, dword ptr [ebp - 8]
            add eax, 4
            mov dword ptr [ebp - 8], eax
            cmp dword ptr [ebp - 0x10], 0x46464952
            je L00568f62
            xor eax, eax
            jmp L00569076
    L00568f62:
            cmp dword ptr [ebp - 4], 0x45564157
            je L00568f72
            xor eax, eax
            jmp L00569076
    L00568f72:
            mov ecx, dword ptr [ebp - 0xc]
            mov edx, dword ptr [ebp - 8]
            lea eax, [edx + ecx - 4]
            mov dword ptr [ebp - 0x14], eax
    L00568f7f:
            mov ecx, dword ptr [ebp - 8]
            cmp ecx, dword ptr [ebp - 0x14]
            jae L00569074
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx]
            mov dword ptr [ebp - 4], eax
            mov ecx, dword ptr [ebp - 8]
            add ecx, 4
            mov dword ptr [ebp - 8], ecx
            mov edx, dword ptr [ebp - 8]
            mov eax, dword ptr [edx]
            mov dword ptr [ebp - 0xc], eax
            mov ecx, dword ptr [ebp - 8]
            add ecx, 4
            mov dword ptr [ebp - 8], ecx
            mov edx, dword ptr [ebp - 4]
            mov dword ptr [ebp - 0x20], edx
            cmp dword ptr [ebp - 0x20], 0x20746d66
            je L00568fca
            cmp dword ptr [ebp - 0x20], 0x61746164
            je L00569012
            jmp L0056905f
    L00568fca:
            cmp dword ptr [ebp - 0x1c], 0
            je L00569010
            mov eax, dword ptr [ebp - 0x1c]
            cmp dword ptr [eax], 0
            jne L00569010
            cmp dword ptr [ebp - 0xc], 0xe
            jae L00568fe5
            xor eax, eax
            jmp L00569076
    L00568fe5:
            mov ecx, dword ptr [ebp - 0x1c]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx], edx
            cmp dword ptr [ebp + 8], 0
            je L00568ffb
            mov eax, dword ptr [ebp + 8]
            cmp dword ptr [eax], 0
            je L00569010
    L00568ffb:
            cmp dword ptr [ebp + 0xc], 0
            je L00569009
            mov ecx, dword ptr [ebp + 0xc]
            cmp dword ptr [ecx], 0
            je L00569010
    L00569009:
            mov eax, 1
            jmp L00569076
    L00569010:
            jmp L0056905f
    L00569012:
            cmp dword ptr [ebp + 8], 0
            je L00569020
            mov edx, dword ptr [ebp + 8]
            cmp dword ptr [edx], 0
            je L0056902e
    L00569020:
            cmp dword ptr [ebp + 0xc], 0
            je L0056905f
            mov eax, dword ptr [ebp + 0xc]
            cmp dword ptr [eax], 0
            jne L0056905f
    L0056902e:
            cmp dword ptr [ebp + 8], 0
            je L0056903c
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebp - 8]
            mov dword ptr [ecx], edx
    L0056903c:
            cmp dword ptr [ebp + 0xc], 0
            je L0056904a
            mov eax, dword ptr [ebp + 0xc]
            mov ecx, dword ptr [ebp - 0xc]
            mov dword ptr [eax], ecx
    L0056904a:
            cmp dword ptr [ebp - 0x1c], 0
            je L00569058
            mov edx, dword ptr [ebp - 0x1c]
            cmp dword ptr [edx], 0
            je L0056905f
    L00569058:
            mov eax, 1
            jmp L00569076
    L0056905f:
            mov eax, dword ptr [ebp - 0xc]
            add eax, 1
            and al, 0xfe
            mov ecx, dword ptr [ebp - 8]
            add ecx, eax
            mov dword ptr [ebp - 8], ecx
            jmp L00568f7f
    L00569074:
            xor eax, eax
    L00569076:
            mov esp, ebp
            pop ebp
            ret 8
    }
}
