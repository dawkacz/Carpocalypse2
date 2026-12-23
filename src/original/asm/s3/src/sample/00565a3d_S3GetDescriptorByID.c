/* Original assembly of S3GetDescriptorByID. sample.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00565a3d
C2_NAKED tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id) {
    __asm {
    L00565a3d:
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 8], ecx
            mov eax, dword ptr [gS3_state+0x14]
            mov dword ptr [ebp - 4], eax
    L00565a4e:
            cmp dword ptr [ebp - 4], 0
            je L00565a84
            mov ecx, dword ptr [ebp - 4]
            mov edx, dword ptr [ecx]
            cmp edx, dword ptr [ebp - 8]
            jne L00565a79
            mov eax, dword ptr [ebp - 4]
            cmp dword ptr [eax + 0x3c], 0
            jl L00565a74
            mov ecx, dword ptr [ebp - 4]
            mov ecx, dword ptr [ecx + 0x3c]
            call L00565a3d
            jmp L00565a86
    L00565a74:
            mov eax, dword ptr [ebp - 4]
            jmp L00565a86
    L00565a79:
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x2c]
            mov dword ptr [ebp - 4], eax
            jmp L00565a4e
    L00565a84:
            xor eax, eax
    L00565a86:
            mov esp, ebp
            pop ebp
            ret
    }
}
