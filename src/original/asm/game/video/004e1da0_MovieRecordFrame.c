/* Original assembly of MovieRecordFrame. video.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e1da0
int C2_NAKED C2_HOOK_FASTCALL MovieRecordFrame(br_pixelmap *pScreen, int pFrame_period) {
    __asm {
            mov eax, dword ptr [gNext_replay_record_state]
            sub esp, 0x104
            dec eax
            push ebx
            push esi
            push edi
            cmp eax, 0x13
            mov esi, edx
            mov edi, ecx
            ja L004e20bb
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x4e20e8]
            jmp dword ptr [ecx*4 + 0x4e20c8]
            mov dword ptr [gNext_replay_record_state], 2
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov ecx, 0x7d0
            call WaitFor
            mov esi, dword ptr [gNbPixelBits]
            mov ecx, dword ptr [gCurrent_graf_data]
            xor ebx, ebx
            cmp esi, 0x10
            mov word ptr [gQuicktime_rect], bx
            mov word ptr [gQuicktime_rect+0x2], bx
            mov eax, dword ptr [ecx]
            jne L004e1e13
            cdq
            sub eax, edx
            sar eax, 1
    L004e1e13:
            mov word ptr [gQuicktime_rect+0x6], ax
            mov eax, dword ptr [ecx + 4]
            cmp esi, 0x10
            jne L004e1e26
            cdq
            sub eax, edx
            sar eax, 1
    L004e1e26:
            push offset gQuicktime_movie
            push offset gQuicktime_movie_file
            push 0x80000000
            push -2
            push 0x54564f44
            push offset gQt_file_spec
            mov word ptr [gQuicktime_rect+0x4], ax
            call CreateMovieFile
            add esp, 0x18
            cmp ax, bx
            je L004e1edc
            push 0x65ef40
            mov edx, offset gApplication_path
            mov ecx, offset gQuick_time_temp_path
            call PathCat
            mov edx, offset gApplication_path
            mov ecx, offset gQuick_time_movie_path_stub
            push 0x65ef38
            call PathCat
            push offset gQuicktime_movie
            push offset gQuicktime_movie_file
            push 0x80000000
            push -2
            push 0x54564f44
            push offset gQt_file_spec
            call CreateMovieFile
            add esp, 0x18
            cmp ax, bx
            je L004e1edc
            mov dword ptr [gNext_replay_record_state], 0xa
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11c
            mov dword ptr [gStatus_message_2], 0x11d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
    L004e1edc:
            mov dword ptr [gNext_replay_record_state], 3
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x115
            mov dword ptr [gStatus_message_2], 0x118
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            call CreateMovie
            xor ebx, ebx
            cmp ax, bx
            je L004e1f50
            mov dword ptr [gNext_replay_record_state], 0xa
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11c
            mov dword ptr [gStatus_message_2], 0x11d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
    L004e1f50:
            mov dword ptr [gNext_replay_record_state], 4
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x117
            mov dword ptr [gStatus_message_2], ebx
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov eax, dword ptr [gRecording_paused]
            xor ebx, ebx
            cmp eax, ebx
            jne L004e20bb
            add esi, dword ptr [gRecording_time]
            cmp esi, 0x37
            jb L004e1fae
    L004e1f9a:
            mov ecx, edi
            call GenerateOneMovieFrame
            cmp ax, bx
            jne L004e1fc0
            sub esi, 0x37
            cmp esi, 0x37
            jae L004e1f9a
    L004e1fae:
            mov dword ptr [gRecording_time], esi
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
    L004e1fc0:
            mov dword ptr [gNext_replay_record_state], 0xa
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11c
            mov dword ptr [gStatus_message_2], 0x11d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov ecx, 0x7d0
            call WaitFor
            mov ax, word ptr [gQuicktime_movie_file]
            xor ebx, ebx
            cmp ax, bx
            mov dword ptr [gNext_replay_record_state], ebx
            je L004e201a
            push eax
            call CloseMovieFile
            add esp, 4
    L004e201a:
            mov edx, dword ptr [gQuicktime_movie]
            push edx
            call CloseMovieFile
            add esp, 4
            mov edx, 1
            mov ecx, offset gQuick_time_temp_path
            call PDFileDelete
            lea eax, [esp + 0xc]
            push offset gQuick_time_temp_path
            push offset gMatchString_0065ef90
            push eax
            call sprintf
            add esp, 0xc
            mov edx, 1
            lea ecx, [esp + 0xc]
            call PDFileDelete
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            cmp eax, ebx
            je L004e2075
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], ebx
    L004e2075:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            cmp eax, ebx
            je L004e208d
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], ebx
    L004e208d:
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            cmp eax, ebx
            je L004e20bb
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], ebx
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov dword ptr [gRecording_mouse_disabled], 0
    L004e20bb:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            add esp, 0x104
            ret
            nop
            _emit 0xcb
            _emit 0x1d
            _emit 0x4e
            _emit 0x00
            _emit 0xe1
            _emit 0x1d
            _emit 0x4e
            _emit 0x00
            _emit 0x10
            _emit 0x1f
            _emit 0x4e
            _emit 0x00
            _emit 0x80
            _emit 0x1f
            _emit 0x4e
            _emit 0x00
            _emit 0xb1
            _emit 0x20
            _emit 0x4e
            _emit 0x00
            _emit 0xf4
            _emit 0x1f
            _emit 0x4e
            _emit 0x00
            _emit 0xbb
            _emit 0x20
            _emit 0x4e
            _emit 0x00
            _emit 0xbb
            _emit 0x20
            _emit 0x4e
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x05
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x06
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
