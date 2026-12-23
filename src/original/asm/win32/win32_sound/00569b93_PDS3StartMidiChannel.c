/* Original assembly of PDS3StartMidiChannel. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00569b93
tS3_error_codes C2_NAKED C2_HOOK_FASTCALL PDS3StartMidiChannel(tS3_channel* pChannel) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x64
            mov dword ptr [ebp - 0x64], ecx
            mov eax, dword ptr [ebp - 0x64]
            mov ecx, dword ptr [eax + 0x60]
            mov edx, dword ptr [ecx + 0x44]
            mov dword ptr [ebp - 0x5c], edx
            mov byte ptr [ebp - 0x50], 0
            mov eax, dword ptr [ebp - 0x5c]
            push eax
            lea ecx, [ebp - 0x50]
            push ecx
            call strcpy
            add esp, 8
            push offset gMatchString_00673684
            lea edx, [ebp - 0x50]
            push edx
            call strcat
            add esp, 8
            lea eax, [ebp - 0x50]
            mov dword ptr [ebp - 0x58], eax
            mov dword ptr [mci_open_params+0x8], 0x67368c
            mov ecx, dword ptr [ebp - 0x58]
            mov dword ptr [mci_open_params+0xc], ecx
            push offset mci_open_params
            push 0x2200
            push 0x803
            push 0
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            mov dword ptr [ebp - 0x60], eax
            cmp dword ptr [ebp - 0x60], 0
            je L00569c10
            mov eax, 0xf
            jmp L00569cad
    L00569c10:
            mov edx, dword ptr [mci_open_params+0x4]
            mov dword ptr [ebp - 0x54], edx
            mov dword ptr [gPDS3_mci_midi_status_parms+0x8], 0x4003
            push offset gPDS3_mci_midi_status_parms
            push 0x100
            push 0x814
            mov eax, dword ptr [ebp - 0x54]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            mov dword ptr [ebp - 0x60], eax
            cmp dword ptr [ebp - 0x60], 0
            je L00569c5f
            push 0
            push 0
            push 0x804
            mov ecx, dword ptr [ebp - 0x54]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            mov eax, 0xf
            jmp L00569cad
    L00569c5f:
            push offset mci_play_parms
            push 0
            push 0x806
            mov edx, dword ptr [ebp - 0x54]
            push edx
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            mov dword ptr [ebp - 0x60], eax
            cmp dword ptr [ebp - 0x60], 0
            je L00569c98
            push 0
            push 0
            push 0x804
            mov eax, dword ptr [ebp - 0x54]
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            mov eax, 0xf
            jmp L00569cad
    L00569c98:
            mov ecx, dword ptr [ebp - 0x64]
            mov edx, dword ptr [ebp - 0x54]
            mov dword ptr [ecx + 0x18], edx
            mov dword ptr [gPDS3_midi_playing], 1
            xor eax, eax
    L00569cad:
            mov esp, ebp
            pop ebp
            ret
    }
}
