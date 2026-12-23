/* Original assembly of RaceCompleted. structur.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005030b0
void C2_NAKED C2_HOOK_FASTCALL RaceCompleted(tRace_over_reason pReason) {
    __asm {
            mov eax, dword ptr [gRace_finished]
            push esi
            test eax, eax
            mov esi, ecx
            jne L0050323c
            cmp dword ptr [gNet_mode], 2
            jne L005030db
            cmp esi, 8
            jge L005030db
            mov ecx, dword ptr [gCurrent_net_game]
            mov edx, esi
            call NetFinishRace
    L005030db:
            cmp esi, 5
            je L005030f1
            cmp esi, 7
            je L005030f1
            cmp esi, 4
            jge L005030fb
            mov ecx, 0x22
            jmp L005030f6
    L005030f1:
            mov ecx, 0x23
    L005030f6:
            call ChangeAmbientPratcam
    L005030fb:
            mov eax, dword ptr [gMap_view]
            mov dword ptr [gRace_over_reason], esi
            cmp eax, 2
            jne L00503116
            call ToggleMap
            mov esi, dword ptr [gRace_over_reason]
    L00503116:
            cmp esi, 9
            ja L00503224
            jmp dword ptr [esi*4 + 0x503240]
            mov ecx, 0x22
            call ChangeAmbientPratcam
            mov ecx, 0x1d
            jmp L0050321f
            mov ecx, 0x24
            call ChangeAmbientPratcam
            mov ecx, 0x1a
            jmp L0050321f
            mov ecx, 0x23
            call ChangeAmbientPratcam
            mov eax, dword ptr [gCurrent_race+0x98]
            mov ecx, dword ptr [eax + 0x190]
            test ecx, ecx
            mov ecx, 0x21
            jne L00503171
            mov ecx, 0x16
    L00503171:
            call DoFancyHeadup
            mov ecx, dword ptr [gPedestrians_outlet]
            mov edx, 0x1f4a
            call DRS3StartSound
            jmp L00503224
            mov ecx, 0x23
            call ChangeAmbientPratcam
            mov ecx, 0x23
            jmp L0050321f
            mov ecx, 0x22
            call ChangeAmbientPratcam
            mov ecx, dword ptr [gCurrent_race+0x98]
            mov eax, dword ptr [ecx + 0x190]
            mov ecx, 0x22
            test eax, eax
            jne L005031c3
            mov ecx, 0x17
    L005031c3:
            call DoFancyHeadup
            mov ecx, dword ptr [gPedestrians_outlet]
            mov edx, 0x1f4b
            call DRS3StartSound
            jmp L00503224
            cmp dword ptr [gNet_mode], 3
            jne L00503224
            xor edx, edx
            mov ecx, 0x57
            mov dword ptr [gHost_abandon_game], 1
            call NetFullScreenMessage
            jmp L00503224
            mov ecx, 0x24
            call ChangeAmbientPratcam
            mov edx, dword ptr [gCurrent_race+0x98]
            mov ecx, 0x21
            mov eax, dword ptr [edx + 0x190]
            test eax, eax
            jne L0050321f
            mov ecx, 0x18
    L0050321f:
            call DoFancyHeadup
    L00503224:
            mov eax, dword ptr [gNet_mode]
            neg eax
            sbb eax, eax
            and eax, 0xfffff830
            add eax, 0x2710
            mov dword ptr [gRace_finished], eax
    L0050323c:
            pop esi
            ret
            mov edi, edi
            _emit 0x9f
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x9f
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x9f
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x9f
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0xda
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x4e
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0xfb
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x8b
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x26
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x3a
            _emit 0x31
            _emit 0x50
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
