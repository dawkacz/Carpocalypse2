/* Original assembly of S3ReverseSample. audio.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00564d4a
void C2_NAKED C2_HOOK_FASTCALL S3ReverseSample(tS3_effect_tag pEffect, tS3_sound_tag pTag) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x20
            mov dword ptr [ebp - 0x20], edx
            mov dword ptr [ebp - 0x1c], ecx
            mov ecx, dword ptr [ebp - 0x20]
            call S3GetChannelForTag
            mov dword ptr [ebp - 0x14], eax
            cmp dword ptr [ebp - 0x14], 0
            jne L00564d69
            jmp L00564d71
    L00564d69:
            mov ecx, dword ptr [ebp - 0x14]
            call PDReverseAudio
    L00564d71:
            mov esp, ebp
            pop ebp
            ret
    }
}
