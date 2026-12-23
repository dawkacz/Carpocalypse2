/* Original assembly of PDS3IsMIDIStopped. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569f1b
int C2_NAKED C2_HOOK_FASTCALL PDS3IsMIDIStopped(tS3_channel *pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 8
            mov dword ptr [ebp - 8], ecx
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x18]
            mov dword ptr [ebp - 4], ecx
            mov dword ptr [gPDS3_mci_midi_status_parms+0x8], 4
            push offset gPDS3_mci_midi_status_parms
            push 0x102
            push 0x814
            mov edx, dword ptr [ebp - 4]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            cmp dword ptr [gPDS3_mci_midi_status_parms+0x4], 0x20e
            jne L00569f60
            xor eax, eax
            jmp L00569f65
    L00569f60:
            mov eax, 1
    L00569f65:
            mov esp, ebp
            pop ebp
            ret
    }
}
