/* Original assembly of MovieStopRecordingIfNecessary. movie.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e1a20
int C2_NAKED C2_HOOK_FASTCALL MovieStopRecordingIfNecessary(void) {
    __asm {
            mov eax, dword ptr [gNext_replay_record_state]
            sub esp, 0x310
            push ebx
            xor ebx, ebx
            push esi
            cmp eax, 4
            push edi
            jne L004e1c16
            mov ecx, 1
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11a
            mov dword ptr [gStatus_message_2], 0x118
            mov dword ptr [gNext_replay_record_state], 0x14
            call RenderAFrame
            mov ecx, 1
            call RenderAFrame
            mov dword ptr [gNext_replay_record_state], 5
            _emit 0xe8
        _emit 0xcc
        _emit 0xf7
        _emit 0xff
        _emit 0xff
            mov eax, dword ptr [gQuicktime_image_sequence]
            mov dword ptr [gNext_replay_record_state], ebx
            push eax
            call CDSequenceEnd
            mov ecx, dword ptr [gQuicktime_media]
            add esp, 4
            push ecx
            call EndMediaEdits
            mov edx, dword ptr [gQuicktime_media]
            add esp, 4
            push edx
            call GetMediaDuration
            add esp, 4
            cmp eax, ebx
            je L004e1ad0
            push 0x10000
            push eax
            mov eax, dword ptr [gQuicktime_track]
            push ebx
            push ebx
            push eax
            call InsertMediaIntoTrack
            add esp, 0x14
    L004e1ad0:
            mov ax, word ptr [gQuicktime_movie_file]
            cmp ax, bx
            je L004e1ae4
            push eax
            call CloseMovieFile
            add esp, 4
    L004e1ae4:
            mov ecx, dword ptr [gQuicktime_movie_counter]
            lea edx, [esp + 0x218]
            push ecx
            push offset gQuick_time_movie_path_stub
            push offset gMatchString_0065efa8
            push edx
            call sprintf
            mov ecx, dword ptr [gQuicktime_movie_counter]
            add esp, 0x10
            inc ecx
            lea edi, [esp + 0x218]
            mov dword ptr [gQuicktime_movie_counter], ecx
            or ecx, 0xffffffff
            xor eax, eax
            lea edx, [esp + 0x12]
            repne scasb
            not ecx
            sub edi, ecx
            mov word ptr [esp + 0xc], bx
            mov eax, ecx
            mov esi, edi
            mov edi, edx
            mov dword ptr [esp + 0xe], ebx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            and ecx, 3
            rep movsb
            lea ecx, [esp + 0x12]
            push ecx
            call c2pstr
            mov eax, dword ptr [gQuicktime_movie]
            add esp, 4
            lea edx, [esp + 0xc]
            push 0x80000000
            push -1
            push 0x54564f44
            push edx
            push 1
            push eax
            call FlattenMovieData
            mov ax, word ptr [gQuicktime_movie_file]
            add esp, 0x18
            cmp ax, bx
            je L004e1b85
            push eax
            call CloseMovieFile
            add esp, 4
    L004e1b85:
            mov ecx, dword ptr [gQuicktime_movie]
            push ecx
            call CloseMovieFile
            add esp, 4
            mov edx, 1
            mov ecx, offset gQuick_time_temp_path
            call PDFileDelete
            lea edx, [esp + 0x114]
            push offset gQuick_time_temp_path
            push offset gMatchString_0065ef90
            push edx
            call sprintf
            add esp, 0xc
            mov edx, 1
            lea ecx, [esp + 0x114]
            call PDFileDelete
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            cmp eax, ebx
            je L004e1be6
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], ebx
    L004e1be6:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            cmp eax, ebx
            je L004e1bfe
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], ebx
    L004e1bfe:
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            cmp eax, ebx
            je L004e1c16
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], ebx
    L004e1c16:
            pop edi
            mov dword ptr [gShow_status_message], ebx
            pop esi
            pop ebx
            add esp, 0x310
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
