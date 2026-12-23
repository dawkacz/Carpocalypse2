/* Original assembly of S3StopOutletSound. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056575b
int C2_NAKED C2_HOOK_FASTCALL S3StopOutletSound(tS3_outlet* pOutlet) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 8], ecx
            cmp dword ptr [gS3_enabled], 0
            je L005657b7
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 4], ecx
    L00565776:
            cmp dword ptr [ebp - 4], 0
            je L005657b3
            mov ecx, dword ptr [ebp - 4]
            call S3ServiceSpatialSound
            mov edx, dword ptr [ebp - 4]
            cmp dword ptr [edx], 0
            je L005657a8
            mov eax, dword ptr [ebp - 4]
            mov dword ptr [eax + 0x14], 0
            mov ecx, dword ptr [ebp - 4]
            call S3StopChannel
            mov ecx, dword ptr [ebp - 4]
            mov dword ptr [ecx + 8], 1
    L005657a8:
            mov edx, dword ptr [ebp - 4]
            mov eax, dword ptr [edx + 0x64]
            mov dword ptr [ebp - 4], eax
            jmp L00565776
    L005657b3:
            xor eax, eax
            jmp L005657b9
    L005657b7:
            xor eax, eax
    L005657b9:
            mov esp, ebp
            pop ebp
            ret
    }
}
