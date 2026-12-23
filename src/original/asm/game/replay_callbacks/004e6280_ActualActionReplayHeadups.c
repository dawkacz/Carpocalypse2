/* Original assembly of ActualActionReplayHeadups. replay_callbacks.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e6280
void C2_NAKED C2_HOOK_FASTCALL ActualActionReplayHeadups(int pSpecial_zappy_bastard) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [gBack_screen]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov edx, 4
            mov cl, byte ptr [eax + 0x2c]
            mov ebx, 0x51
            cmp cl, 3
            push edi
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x14], 2
            mov dword ptr [esp + 0x1c], 0x52
            mov dword ptr [esp + 0x10], ebx
            je L004e6302
            mov ecx, dword ptr [gRender_palette]
            call PaletteEntry16Bit
            mov ecx, dword ptr [gRender_palette]
            mov edx, 2
            mov dword ptr [esp + 0x18], eax
            call PaletteEntry16Bit
            mov ecx, dword ptr [gRender_palette]
            mov edx, 0x52
            mov dword ptr [esp + 0x14], eax
            call PaletteEntry16Bit
            mov ecx, dword ptr [gRender_palette]
            mov edx, ebx
            mov dword ptr [esp + 0x1c], eax
            call PaletteEntry16Bit
            mov dword ptr [esp + 0x10], eax
            mov ebx, eax
    L004e6302:
            call PDGetTotalTime
            xor ecx, ecx
            mov dword ptr [esp + 0x24], eax
            call PDKeyDown
            test eax, eax
            jne L004e68d8
            mov ecx, 1
            call PossibleLock
            mov ecx, dword ptr [gReplay_headup_graphics+0x4]
            mov eax, dword ptr [gCurrent_graf_data]
            push ecx
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            call DRPixelmapBlit
            call GetNextReplayRecordState
            test eax, eax
            je L004e6379
            mov edx, dword ptr [gReplay_headup_graphics+0x28]
            mov eax, dword ptr [gCurrent_graf_data]
            push edx
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x35c]
            add cx, word ptr [eax + 0x358]
            call DRPixelmapBlit
    L004e6379:
            test esi, esi
            jge L004e63a9
            mov eax, dword ptr [gReplay_headup_graphics+0x8]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov dx, word ptr [eax + 0x314]
            mov cx, word ptr [eax + 0x310]
            add dx, word ptr [eax + 0x304]
            add cx, word ptr [eax + 0x300]
            jmp L004e64f4
    L004e63a9:
            jle L004e63d8
            mov eax, dword ptr [gCurrent_graf_data]
            mov ecx, dword ptr [gReplay_headup_graphics+0x20]
            push ecx
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x344]
            add cx, word ptr [eax + 0x340]
            jmp L004e64f4
    L004e63d8:
            call ARGetReplayRate
            fcomp dword ptr [gMatchFloat_0058adb8]
            fnstsw ax
            test ah, 1
            je L004e6417
            mov edx, dword ptr [gReplay_headup_graphics+0xc]
            mov eax, dword ptr [gCurrent_graf_data]
            push edx
            mov dx, word ptr [eax + 0x31c]
            mov cx, word ptr [eax + 0x318]
            add dx, word ptr [eax + 0x304]
            add cx, word ptr [eax + 0x300]
            jmp L004e64f4
    L004e6417:
            call ARGetReplayRate
            fcomp dword ptr [gMatchFloat_0058adbc]
            fnstsw ax
            test ah, 0x41
            jne L004e6455
            mov eax, dword ptr [gReplay_headup_graphics+0x1c]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x33c]
            add cx, word ptr [eax + 0x338]
            jmp L004e64f4
    L004e6455:
            call ARGetReplayRate
            fcomp dword ptr [gMatchFloat_0058adbc]
            fnstsw ax
            test ah, 0x40
            je L004e6491
            mov eax, dword ptr [gCurrent_graf_data]
            mov ecx, dword ptr [gReplay_headup_graphics+0x18]
            push ecx
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x334]
            add cx, word ptr [eax + 0x330]
            jmp L004e64f4
    L004e6491:
            call ARGetReplayRate
            fcomp dword ptr [gMatchFloat_0058adb8]
            fnstsw ax
            test ah, 0x40
            je L004e64cd
            mov edx, dword ptr [gReplay_headup_graphics+0x10]
            mov eax, dword ptr [gCurrent_graf_data]
            push edx
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x324]
            add cx, word ptr [eax + 0x320]
            jmp L004e64f4
    L004e64cd:
            mov eax, dword ptr [gReplay_headup_graphics+0x14]
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x32c]
            add cx, word ptr [eax + 0x328]
    L004e64f4:
            call DRPixelmapBlit
            mov ecx, dword ptr [gLast_replay_frame_time]
            mov eax, dword ptr [gUnk_006a2360]
            mov edx, dword ptr [gUnk_006a2364]
            sub ecx, eax
            mov dword ptr [esp + 0x20], ecx
            sub edx, eax
            fild dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x20], edx
            mov esi, dword ptr [gReal_graf_data_index]
            fild dword ptr [esp + 0x20]
            mov ebp, dword ptr [esi*4 + gReplay_timeline_x1]
            mov eax, dword ptr [esi*4 + gReplay_timeline_x2]
            fdivp st(1), st(0)
            sub eax, ebp
            mov dword ptr [esp + 0x20], eax
            fimul dword ptr [esp + 0x20]
            call _ftol
            mov edi, eax
            add edi, ebp
            cmp edi, ebp
            jle L004e65f3
            mov eax, dword ptr [esp + 0x14]
            mov esi, dword ptr [esi*4 + gReplay_timeline_y]
            mov ecx, dword ptr [gBack_screen]
            and eax, 0xffff
            lea ebx, [edi - 1]
            push eax
            push esi
            push ebx
            push esi
            push ebp
            push ecx
            mov dword ptr [esp + 0x38], eax
            call BrPixelmapLine
            mov ebp, dword ptr [esp + 0x30]
            add esp, 0x18
            mov esi, 1
            and ebp, 0xffff
    L004e6589:
            mov ecx, dword ptr [gReal_graf_data_index]
            push ebp
            mov edx, dword ptr [ecx*4 + gReplay_timeline_y]
            lea eax, [edx + esi]
            push eax
            push ebx
            push eax
            mov eax, dword ptr [ecx*4 + gReplay_timeline_x1]
            mov ecx, dword ptr [gBack_screen]
            push eax
            push ecx
            call BrPixelmapLine
            add esp, 0x18
            inc esi
            cmp esi, 6
            jl L004e6589
            mov ecx, dword ptr [gReal_graf_data_index]
            mov edx, dword ptr [esp + 0x20]
            push edx
            mov eax, dword ptr [ecx*4 + gReplay_timeline_y]
            add eax, 6
            push eax
            push ebx
            push eax
            mov eax, dword ptr [ecx*4 + gReplay_timeline_x1]
            mov ecx, dword ptr [gBack_screen]
            push eax
            push ecx
            call BrPixelmapLine
            mov esi, dword ptr [gReal_graf_data_index]
            mov ebx, dword ptr [esp + 0x28]
            add esp, 0x18
    L004e65f3:
            mov eax, dword ptr [esi*4 + gReplay_timeline_x2]
            cmp edi, eax
            jge L004e669c
            mov esi, dword ptr [esi*4 + gReplay_timeline_y]
            mov edx, dword ptr [gBack_screen]
            mov ebp, ebx
            and ebp, 0xffff
            dec eax
            push ebp
            push esi
            push eax
            push esi
            push edi
            push edx
            call BrPixelmapLine
            mov ebx, dword ptr [esp + 0x34]
            add esp, 0x18
            mov esi, 1
            and ebx, 0xffff
    L004e6635:
            mov ecx, dword ptr [gReal_graf_data_index]
            mov edx, dword ptr [gBack_screen]
            push ebx
            mov eax, dword ptr [ecx*4 + gReplay_timeline_y]
            mov ecx, dword ptr [ecx*4 + gReplay_timeline_x2]
            add eax, esi
            dec ecx
            push eax
            push ecx
            push eax
            push edi
            push edx
            call BrPixelmapLine
            add esp, 0x18
            inc esi
            cmp esi, 6
            jl L004e6635
            mov ecx, dword ptr [gReal_graf_data_index]
            mov edx, dword ptr [gBack_screen]
            push ebp
            mov eax, dword ptr [ecx*4 + gReplay_timeline_y]
            mov ecx, dword ptr [ecx*4 + gReplay_timeline_x2]
            add eax, 6
            dec ecx
            push eax
            push ecx
            push eax
            push edi
            push edx
            call BrPixelmapLine
            mov esi, dword ptr [gReal_graf_data_index]
            mov ebx, dword ptr [esp + 0x28]
            add esp, 0x18
    L004e669c:
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esi*4 + gReplay_timeline_y]
            mov esi, dword ptr [esi*4 + gReplay_timeline_x1]
            and edx, 0xffff
            push edx
            lea edx, [eax + 6]
            lea ecx, [esi - 1]
            push edx
            push ecx
            push eax
            mov eax, dword ptr [gBack_screen]
            push ecx
            push eax
            call BrPixelmapLine
            mov ecx, dword ptr [gReal_graf_data_index]
            add esp, 0x18
            and ebx, 0xffff
            mov eax, dword ptr [ecx*4 + gReplay_timeline_y]
            mov ecx, dword ptr [ecx*4 + gReplay_timeline_x2]
            push ebx
            lea edx, [eax + 6]
            push edx
            push ecx
            push eax
            mov eax, dword ptr [gBack_screen]
            push ecx
            push eax
            call BrPixelmapLine
            mov eax, dword ptr [gReplay_show_controls]
            add esp, 0x18
            test eax, eax
            je L004e6733
            mov ecx, dword ptr [gReplay_headup_graphics+0x24]
            mov eax, dword ptr [gCurrent_graf_data]
            push ecx
            mov dx, word ptr [eax + 0x304]
            mov cx, word ptr [eax + 0x300]
            add dx, word ptr [eax + 0x34c]
            add cx, word ptr [eax + 0x348]
            call DRPixelmapBlit
    L004e6733:
            mov ecx, 1
            call PossibleUnlock
            mov edi, dword ptr [esp + 0x24]
            mov ecx, dword ptr [gUnk_006a23c8]
            mov edx, edi
            xor esi, esi
            sub edx, ecx
            cmp edx, 0x7d0
            jae L004e679c
            mov eax, dword ptr [gCurrent_graf_data]
            mov edx, dword ptr [gAction_replay_camera_mode]
            mov esi, 1
            mov ecx, dword ptr [eax + 0x350]
            shl ecx, 1
            push ecx
            lea ecx, [edx + 0x106]
            call GetMiscString
            push eax
            mov eax, dword ptr [gCurrent_graf_data]
            push offset gFonts+0x3a0
            mov ecx, dword ptr [eax + 0x354]
            mov edx, dword ptr [eax + 0x350]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapText
    L004e679c:
            call GetNextReplayRecordState
            test eax, eax
            je L004e686b
            mov eax, dword ptr [gShow_status_message]
            test eax, eax
            je L004e68ad
            cmp dword ptr [gNext_replay_record_state], 4
            jne L004e6808
            mov eax, dword ptr [gCurrent_graf_data]
            test esi, esi
            mov edi, dword ptr [eax + 0x350]
            mov ebx, dword ptr [eax + 0x354]
            jne L004e68ad
            mov eax, dword ptr [gBack_screen]
            mov ecx, dword ptr [gStatus_message_1]
            xor edx, edx
            mov dx, word ptr [eax + 0x34]
            push edx
            call GetMiscString
            mov ecx, dword ptr [gBack_screen]
            mov edx, edi
            push eax
            push offset gFonts+0x3a0
            push ebx
            call DRPixelmapText
            jmp L004e68ad
    L004e6808:
            mov ecx, dword ptr [gCurrent_graf_data]
            mov eax, dword ptr [ecx]
            cdq
            sub eax, edx
            mov esi, eax
            mov eax, dword ptr [ecx + 4]
            mov ecx, dword ptr [gStatus_message_1]
            cdq
            sub eax, edx
            mov edi, eax
            sar esi, 1
            sar edi, 1
            call GetMiscString
            lea ecx, [edi - 0x40]
            mov edx, esi
            push eax
            push offset gFonts+0xe80
            push ecx
            mov ecx, dword ptr [gBack_screen]
            call DRPixelmapCentredText
            mov ecx, dword ptr [gStatus_message_2]
            test ecx, ecx
            je L004e68ad
            call GetMiscString
            mov ecx, dword ptr [gBack_screen]
            add edi, -0x20
            push eax
            push offset gFonts+0x15c0
            push edi
            mov edx, esi
            call DRPixelmapCentredText
            jmp L004e68ad
    L004e686b:
            mov eax, 0x51eb851f
            mul edi
            shr edx, 7
            test dl, 1
            je L004e68ad
            mov ecx, 1
            call PossibleLock
            mov edx, dword ptr [gReplay_headup_graphics]
            mov eax, dword ptr [gCurrent_graf_data]
            push edx
            mov dx, word ptr [eax + 0x2fc]
            mov cx, word ptr [eax + 0x2f8]
            call DRPixelmapBlit
            mov ecx, 1
            call PossibleUnlock
    L004e68ad:
            mov eax, dword ptr [gRecording_mouse_disabled]
            test eax, eax
            jne L004e68d8
            call GetNextReplayRecordState
            test eax, eax
            jne L004e68d8
            mov ecx, 1
            call PossibleLock
            call DoMouseCursor
            mov ecx, 1
            call PossibleUnlock
    L004e68d8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret
    }
}
