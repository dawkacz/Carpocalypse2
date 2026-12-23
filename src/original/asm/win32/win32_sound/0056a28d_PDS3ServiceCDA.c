/* Original assembly of PDS3ServiceCDA. win32_sound.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0056a28d
void C2_NAKED C2_HOOK_FASTCALL PDS3ServiceCDA(tS32 pDelta_time) {
    __asm {
            push ebp
            mov ebp, esp
            sub esp, 0x10
            mov dword ptr [ebp - 0x10], ecx
            mov eax, dword ptr [gS3_state+0xc]
            mov dword ptr [ebp - 8], eax
            jmp L0056a2a9
    L0056a2a0:
            mov ecx, dword ptr [ebp - 8]
            mov edx, dword ptr [ecx + 0x18]
            mov dword ptr [ebp - 8], edx
    L0056a2a9:
            cmp dword ptr [ebp - 8], 0
            je L0056a2d5
            mov eax, dword ptr [ebp - 8]
            mov ecx, dword ptr [eax + 0x10]
            mov dword ptr [ebp - 0xc], ecx
            jmp L0056a2c3
    L0056a2ba:
            mov edx, dword ptr [ebp - 0xc]
            mov eax, dword ptr [edx + 0x64]
            mov dword ptr [ebp - 0xc], eax
    L0056a2c3:
            cmp dword ptr [ebp - 0xc], 0
            je L0056a2d3
            mov ecx, dword ptr [ebp - 0xc]
            call S3ServiceChannel
            jmp L0056a2ba
    L0056a2d3:
            jmp L0056a2a0
    L0056a2d5:
            cmp dword ptr [gPDS3_cda_initialized], 0
            je L0056a345
            call PDGetTotalTime
            mov dword ptr [ebp - 4], eax
            mov ecx, dword ptr [gPDS3_last_cda_status_update]
            add ecx, 0xbb8
            cmp dword ptr [ebp - 4], ecx
            jbe L0056a345
            mov edx, dword ptr [ebp - 4]
            mov dword ptr [gPDS3_last_cda_status_update], edx
            mov eax, dword ptr [gHWnd]
            mov dword ptr [gPDS3_cda_status_parms], eax
            mov dword ptr [gPDS3_cda_status_parms+0x8], 4
            push offset gPDS3_cda_status_parms
            push 0x101
            push 0x814
            mov ecx, dword ptr [gPDS3_mci_open_parms+0x4]
            push ecx
            _emit 0xff
        _emit 0x15
        _emit 0xf8
        _emit 0x20
        _emit 0x7a
        _emit 0x00
            xor edx, edx
            cmp dword ptr [gPDS3_cda_status_parms+0x4], 0x20e
            sete dl
            mov dword ptr [gPDS3_cda_is_playing], edx
    L0056a345:
            mov esp, ebp
            pop ebp
            ret
    }
}
