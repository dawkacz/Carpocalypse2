/* Original assembly of ToggleMap. controls.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00444610
void C2_NAKED C2_HOOK_FASTCALL ToggleMap(void) {
    __asm {
            mov ecx, dword ptr [gMap_view]
            mov eax, 2
            cmp ecx, eax
            jne L00444643
            mov ecx, dword ptr [gCurrent_race+0xf04]
            mov eax, dword ptr [old_indent]
            test ecx, ecx
            mov dword ptr [gMap_view], 1
            mov dword ptr [gRender_indent], eax
            je L004446c7
            jmp L004446c2
    L00444643:
            mov ecx, dword ptr [gPed_676914]
            test ecx, ecx
            jne L004446c7
            mov ecx, dword ptr [gNet_mode]
            test ecx, ecx
            je L00444693
            mov ecx, dword ptr [gCurrent_net_game]
            cmp dword ptr [ecx + 0x74], 7
            jne L00444693
            mov edx, dword ptr [gThis_net_player_index]
            mov ecx, dword ptr [gIt_or_fox]
            cmp edx, ecx
            jne L00444693
            mov ecx, 0xd6
            call GetMiscString
            xor edx, edx
            mov ecx, 4
            push eax
            push -4
            push 0x3e8
            call NewTextHeadupSlot
            jmp L004446c7
    L00444693:
            mov ecx, dword ptr [gRender_indent]
            mov dword ptr [gRender_indent], 0
            mov dword ptr [old_indent], ecx
            mov dword ptr [gMap_view], eax
            call PDGetTotalTime
            mov ecx, dword ptr [gCurrent_race+0xf04]
            mov dword ptr [gMap_time], eax
            test ecx, ecx
            je L004446c7
    L004446c2:
            call PixelmapSwapByteOrder
    L004446c7:
            jmp AdjustRenderScreenSize
            nop
            nop
            nop
            nop
    }
}
