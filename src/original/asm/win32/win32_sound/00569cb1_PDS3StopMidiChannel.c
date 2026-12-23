/* Original assembly of PDS3StopMidiChannel. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569cb1
int C2_NAKED C2_HOOK_FASTCALL PDS3StopMidiChannel(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 8], ecx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [ebp - 4], ecx
            cmp dword ptr [gPDS3_midi_playing], 0
            je L00569ce9
            mov dword ptr [gPDS3_midi_playing], 0
            push 0
            push 0
            push 0x804
            mov edx, dword ptr [ebp - 4]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
    L00569ce9:
            mov eax, dword ptr [ebp - 8]
            cmp dword ptr [eax], 0
            je L00569cfb
            mov ecx, dword ptr [ebp - 8]
            mov dword ptr [ecx + 8], 1
    L00569cfb:
            xor eax, eax
            mov esp, ebp
            pop ebp
            ret
    }
}
