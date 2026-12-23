/* Original assembly of DoVerifyQuit. mainmenu.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00494450
int C2_NAKED C2_HOOK_FASTCALL DoVerifyQuit(int pReplace_background) {
    __asm {
            mov eax, dword ptr [gAusterity_mode]
            push esi
            xor esi, esi
            push edi
            test eax, eax
            mov edi, ecx
            je L00494467
            mov eax, 1
            pop edi
            pop esi
            ret
    L00494467:
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L0049448e
            call FadePaletteDown
            call ClearEntireScreen
            call GoingToInterfaceFromRace
            mov esi, 1
            mov dword ptr [gProgram_state+0x28], 0
    L0049448e:
            mov edx, 3
            mov ecx, 1
            call IRandomBetween
            dec eax
            je L004944be
            dec eax
            je L004944b2
            dec eax
            jne L004944c8
            mov dword ptr [gMatchData_00659274], 0x84
            jmp L004944c8
    L004944b2:
            mov dword ptr [gMatchData_00659274], 0x83
            jmp L004944c8
    L004944be:
            mov dword ptr [gMatchData_00659274], 0x82
    L004944c8:
            mov eax, dword ptr [gMouse_started]
            test eax, eax
            mov dword ptr [gMouse_was_started__mainmenu], eax
            je L004944e5
            mov ecx, 1
            call RemoveTransientBitmaps
            call EndMouseCursor
    L004944e5:
            call TurnOffPanelFlics
            mov ecx, dword ptr [gEffects_outlet]
            mov dword ptr [gReplace_background], edi
            call DRS3StopOutletSound
            mov ecx, esi
            call LoadInterfaceStuff
            xor edx, edx
            mov ecx, offset gMatchData_00659270
            push 0
            call DoInterfaceScreen
            mov edi, eax
            mov eax, dword ptr [gMouse_was_started__mainmenu]
            test eax, eax
            je L00494527
            mov ecx, esi
            call LoadInterfaceStuff
            call StartMouseCursor
    L00494527:
            test esi, esi
            je L0049453a
            call GoingBackToRaceFromInterface
            mov dword ptr [gProgram_state+0x28], 1
    L0049453a:
            mov eax, edi
            pop edi
            pop esi
            ret
            nop
    }
}
