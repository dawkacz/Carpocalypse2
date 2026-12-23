/* Original assembly of CreateMovie. video.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e0fe0
int C2_NAKED C2_HOOK_FASTCALL CreateMovie(void) {
    __asm {
            push esi
            mov esi, dword ptr [gCurrent_graf_data]
            push edi
            mov edi, dword ptr [gNbPixelBits]
            cmp edi, 0x10
            jne L004e0fff
            mov eax, dword ptr [esi + 4]
            cdq
            sub eax, edx
            mov ecx, eax
            sar ecx, 1
            jmp L004e1002
    L004e0fff:
            mov ecx, dword ptr [esi + 4]
    L004e1002:
            cmp edi, 0x10
            jne L004e1012
            mov eax, dword ptr [esi]
            cdq
            sub eax, edx
            mov esi, eax
            sar esi, 1
            jmp L004e1014
    L004e1012:
            mov esi, dword ptr [esi]
    L004e1014:
            push 0x100
            lea eax, [ecx + ecx]
            push 1
            push eax
            call FUN_0056fde0
            add esp, 8
            lea ecx, [esi + esi]
            push eax
            push 1
            push ecx
            call FUN_0056fde0
            mov edx, dword ptr [gQuicktime_movie]
            add esp, 8
            push eax
            push edx
            call FUN_0056c640
            add esp, 0x10
            mov dword ptr [gQuicktime_track], eax
            call FUN_0056a920
            test ax, ax
            jne L004e124b
            mov eax, dword ptr [gQuicktime_track]
            push 0
            push 0
            push 0x3e8
            push 0x76696465
            push eax
            call FUN_0056c6e0
            add esp, 0x14
            mov dword ptr [gQuicktime_media], eax
            call FUN_0056a920
            test ax, ax
            jne L004e124b
            mov ecx, dword ptr [gQuicktime_media]
            push ecx
            call BeginMediaEdits
            add esp, 4
            test ax, ax
            jne L004e124b
            push 0x32
            call FUN_00570600
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], eax
            call FUN_005705c0
            test ax, ax
            jne L004e124b
            mov edx, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, 0xc
            xor eax, eax
            push offset gQuicktime_max_compression_size
            mov edi, dword ptr [edx]
            push -2
            rep stosd
            stosw
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, dword ptr [eax]
            mov word ptr [ecx + 0x1e], 0x10
            mov edx, dword ptr [gQuicktime_frame_pixmap_handle]
            mov eax, dword ptr [edx]
            mov word ptr [eax + 0x20], 0x10
            mov ecx, dword ptr [gQuicktime_frame_pixmap_handle]
            mov edx, dword ptr [ecx]
            mov word ptr [edx + 0x22], 3
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, dword ptr [eax]
            mov word ptr [ecx + 0x24], 5
            mov edx, dword ptr [gQuickTime_compressor_code]
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            push edx
            push 0x200
            push 0
            push offset gQuicktime_rect
            push eax
            call FUN_0056d7e0
            add esp, 0x1c
            test ax, ax
            jne L004e124b
            mov ecx, dword ptr [gQuicktime_max_compression_size]
            push ecx
            call FUN_00570600
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], eax
            call FUN_005705c0
            test ax, ax
            jne L004e124b
            mov edx, dword ptr [gQuicktime_compressed_frame_handle]
            push edx
            call FUN_00570a40
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            add esp, 4
            push eax
            call FUN_005707e0
            mov ecx, dword ptr [gQuicktime_compressed_frame_handle]
            add esp, 4
            mov edx, dword ptr [ecx]
            push 4
            mov dword ptr [gQuicktime_compressed_frame_pixels], edx
            call FUN_00570600
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], eax
            call FUN_005705c0
            test ax, ax
            jne L004e124b
            mov eax, dword ptr [gQuicktime_frame_pixels]
            test eax, eax
            jne L004e11f8
            mov edi, dword ptr [gNbPixelBits]
            mov esi, dword ptr [gCurrent_graf_data]
            cmp edi, 0x10
            jne L004e11c6
            mov eax, dword ptr [esi]
            cdq
            sub eax, edx
            mov ecx, eax
            sar ecx, 1
            jmp L004e11c8
    L004e11c6:
            mov ecx, dword ptr [esi]
    L004e11c8:
            mov eax, dword ptr [esi + 4]
            cmp edi, 0x10
            jne L004e11d5
            cdq
            sub eax, edx
            sar eax, 1
    L004e11d5:
            imul eax, ecx
            shl eax, 1
            push 0xfd
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [gQuicktime_frame_pixels], eax
            test eax, eax
            jne L004e11f8
            mov ax, 1
            pop edi
            pop esi
            ret
    L004e11f8:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            mov ecx, dword ptr [gQuickTime_compressor_code]
            mov dx, word ptr [DAT_0065ef34]
            push eax
            push 0xc0
            push 0
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            push 0xf
            push 0x200
            push 0x200
            push -2
            push ecx
            push edx
            push offset gQuicktime_rect
            push offset gQuicktime_rect
            push 0
            push eax
            push offset gQuicktime_image_sequence
            call FUN_0056d8a0
            add esp, 0x38
            test ax, ax
            jne L004e124b
            call L004e1250
    L004e124b:
            pop edi
            pop esi
            ret
            nop
            nop
    L004e1250:
            mov eax, dword ptr [gQuick_time_banner_number]
            sub esp, 8
            test eax, eax
            push ebx
            push esi
            push edi
            je L004e13e4
            mov ecx, offset gQuick_time_banner_texture_name
            call LoadPixelmap
            mov esi, eax
            test esi, esi
            je L004e13e4
            cmp word ptr [esi + 0x34], 0x140
            jne L004e1287
            cmp word ptr [esi + 0x36], 0xc8
            je L004e1294
    L004e1287:
            push offset gMatchFloat_0065ef70
            call BrFailure
            add esp, 4
    L004e1294:
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov edx, dword ptr [gQuicktime_frame_pixels]
            mov ecx, dword ptr [eax]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [gNbPixelBits]
            cmp eax, 0x10
            jne L004e12bb
            mov eax, dword ptr [gCurrent_graf_data]
            mov eax, dword ptr [eax]
            cdq
            sub eax, edx
            sar eax, 1
            jmp L004e12c3
    L004e12bb:
            mov ecx, dword ptr [gCurrent_graf_data]
            mov eax, dword ptr [ecx]
    L004e12c3:
            lea edx, [eax + eax]
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, dword ptr [eax]
            mov word ptr [ecx + 4], dx
            mov ebx, dword ptr [gNbPixelBits]
            mov ecx, dword ptr [gCurrent_graf_data]
            cmp ebx, 0x10
            jne L004e12ed
            mov eax, dword ptr [ecx]
            cdq
            sub eax, edx
            mov edi, eax
            sar edi, 1
            jmp L004e12ef
    L004e12ed:
            mov edi, dword ptr [ecx]
    L004e12ef:
            mov eax, dword ptr [ecx + 4]
            cmp ebx, 0x10
            jne L004e12fc
            cdq
            sub eax, edx
            sar eax, 1
    L004e12fc:
            mov ecx, eax
            xor eax, eax
            imul ecx, edi
            mov edi, dword ptr [gQuicktime_frame_pixels]
            shl ecx, 1
            mov edx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, edx
            xor edx, edx
            and ecx, 3
            rep stosb
            mov dx, word ptr [esi + 0x34]
            xor eax, eax
            mov al, byte ptr [esi + 0x2c]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x36]
            push eax
            push ecx
            push edx
            push offset gMatchData_0065ef48
            call dr_dprintf
            mov ecx, dword ptr [gQuicktime_frame_pixmap_handle]
            add esp, 0x10
            mov edx, esi
            call FUN_004e1400
            xor esi, esi
    L004e1349:
            mov edx, dword ptr [gQuicktime_compressed_frame_handle]
            lea eax, [esp + 0xf]
            push 0
            push eax
            mov eax, dword ptr [edx]
            mov edx, dword ptr [gQuicktime_image_sequence]
            lea ecx, [esp + 0x18]
            push ecx
            mov ecx, dword ptr [gQuicktime_frame_pixmap_handle]
            push eax
            push 0xc0
            push offset gQuicktime_rect
            push ecx
            push edx
            call FUN_0056d8c0
            add esp, 0x20
            test ax, ax
            jne L004e13da
            mov eax, dword ptr [gQuicktime_image_description_handle]
            mov edx, dword ptr [esp + 0x10]
            push 0
            push 0
            mov ecx, dword ptr [eax]
            push 1
            mov dword ptr [ecx + 0x2c], edx
            mov eax, dword ptr [gQuicktime_image_description_handle]
            mov edx, dword ptr [gQuicktime_compressed_frame_handle]
            push eax
            mov eax, dword ptr [eax]
            push 0x37
            mov ecx, dword ptr [eax + 0x2c]
            mov eax, dword ptr [gQuicktime_media]
            push ecx
            push 0
            push edx
            push eax
            call FUN_0056b440
            add esp, 0x24
            test ax, ax
            jne L004e13da
            inc esi
            cmp esi, 0x12
            jl L004e1349
            mov dword ptr [gQuicktime_frame_flags], 1
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
    L004e13da:
            movsx eax, ax
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
    L004e13e4:
            pop edi
            pop esi
            mov dword ptr [gQuicktime_frame_flags], 1
            xor eax, eax
            pop ebx
            add esp, 8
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
    }
}
