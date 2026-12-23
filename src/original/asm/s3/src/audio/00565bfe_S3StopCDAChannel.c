/* Original assembly of S3StopCDAChannel. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00565bfe
int C2_NAKED C2_HOOK_FASTCALL S3StopCDAChannel(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 8], ecx
            cmp dword ptr [gS3_CDA_enabled], 0
            je L00565c1b
            mov ecx, dword ptr [ebp - 8]
            call PDS3StopCDAChannel
            mov dword ptr [ebp - 4], eax
    L00565c1b:
            mov eax, dword ptr [ebp - 4]
            mov esp, ebp
            pop ebp
            ret
    }
}
