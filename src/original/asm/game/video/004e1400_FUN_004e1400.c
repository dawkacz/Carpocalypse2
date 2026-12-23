/* Original assembly of FUN_004e1400. video.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e1400
void C2_NAKED C2_HOOK_FASTCALL FUN_004e1400(void* pFrame_pixmap_handle, br_pixelmap* pScreen) {
    __asm {
            mov eax, dword ptr [gQuicktime_frame_pixel_conversion_table]
            sub esp, 0x14
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            jne L004e14b4
            push 0xfd
            push 0x20000
            call BrMemAllocate
            mov dword ptr [gQuicktime_frame_pixel_conversion_table], eax
            mov eax, dword ptr [gNbPixelBits]
            add esp, 8
            cmp eax, 0x10
            jne L004e1464
            xor ecx, ecx
    L004e1439:
            mov eax, ecx
            mov dl, cl
            shr eax, 1
            and eax, 0x7fe0
            and edx, 0x1f
            or eax, edx
            xor edx, edx
            mov dl, ah
            inc ecx
            mov dh, al
            mov eax, dword ptr [gQuicktime_frame_pixel_conversion_table]
            cmp ecx, 0x10000
            mov word ptr [eax + ecx*2 - 2], dx
            jl L004e1439
            jmp L004e14b4
    L004e1464:
            xor ebx, ebx
            xor esi, esi
    L004e1468:
            mov ecx, dword ptr [gRender_palette]
            add esi, 4
            add ebx, 2
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + esi - 4]
            mov eax, ecx
            mov edx, ecx
            shr eax, 0x13
            and eax, 0x1f
            shr edx, 0xb
            and edx, 0x1f
            shl eax, 5
            shr ecx, 3
            or eax, edx
            mov edx, dword ptr [gQuicktime_frame_pixel_conversion_table]
            and ecx, 0x1f
            shl eax, 5
            or eax, ecx
            xor ecx, ecx
            mov cl, ah
            cmp esi, 0x400
            mov ch, al
            mov word ptr [edx + ebx - 2], cx
            jl L004e1468
    L004e14b4:
            mov ecx, 1
            call PossibleLock
            mov esi, dword ptr [gNbPixelBits]
            mov ecx, dword ptr [gCurrent_graf_data]
            cmp esi, 0x10
            jne L004e14da
            mov eax, dword ptr [ecx]
            cdq
            sub eax, edx
            mov ebp, eax
            sar ebp, 1
            jmp L004e14dc
    L004e14da:
            mov ebp, dword ptr [ecx]
    L004e14dc:
            mov eax, dword ptr [ecx + 4]
            cmp esi, 0x10
            mov dword ptr [esp + 0x20], ebp
            jne L004e14ed
            cdq
            sub eax, edx
            sar eax, 1
    L004e14ed:
            cmp esi, 0x10
            mov dword ptr [esp + 0x14], eax
            mov ebx, 2
            jne L004e15bb
            cmp word ptr [edi + 0x36], 0xc8
            jne L004e151c
            mov eax, 0xc8
            mov ecx, 0x14
            mov dword ptr [esp + 0x14], eax
            mov ebx, 1
            jmp L004e151e
    L004e151c:
            xor ecx, ecx
    L004e151e:
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L004e1620
            imul ecx, ebp
            shl ecx, 1
            mov dword ptr [esp + 0x18], ecx
    L004e1537:
            test ebp, ebp
            jle L004e158e
            mov ecx, dword ptr [esp + 0x18]
            xor esi, esi
            mov dword ptr [esp + 0x1c], ebp
    L004e1545:
            mov eax, ebx
            xor ebp, ebp
            imul eax, dword ptr [esp + 0x10]
            movsx edx, word ptr [edi + 0x28]
            imul eax, edx
            cdq
            sub eax, edx
            mov edx, dword ptr [edi + 8]
            sar eax, 1
            add eax, esi
            add ecx, 2
            add esi, ebx
            mov bp, word ptr [edx + eax*2]
            mov eax, dword ptr [gQuicktime_frame_pixel_conversion_table]
            mov dx, word ptr [eax + ebp*2]
            mov eax, dword ptr [gQuicktime_frame_pixels]
            mov word ptr [eax + ecx - 2], dx
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L004e1545
            mov eax, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x20]
    L004e158e:
            mov edx, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x18]
            lea ecx, [ebp + ebp]
            inc edx
            add esi, ecx
            cmp edx, eax
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x18], esi
            jl L004e1537
            mov ecx, 1
            call PossibleUnlock
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004e15bb:
            xor eax, eax
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x18], eax
    L004e15c5:
            xor eax, eax
            test ebp, ebp
            jle L004e1601
            mov ecx, dword ptr [esp + 0x18]
    L004e15cf:
            movsx edx, word ptr [edi + 0x28]
            mov esi, dword ptr [esp + 0x10]
            xor ebx, ebx
            imul esi, edx
            mov edx, dword ptr [edi + 8]
            add esi, eax
            inc eax
            add ecx, 2
            mov bl, byte ptr [esi + edx]
            mov edx, dword ptr [gQuicktime_frame_pixel_conversion_table]
            mov esi, dword ptr [gQuicktime_frame_pixels]
            cmp eax, ebp
            mov dx, word ptr [edx + ebx*2]
            mov word ptr [esi + ecx - 2], dx
            jl L004e15cf
    L004e1601:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x18]
            lea eax, [ebp + ebp]
            inc ecx
            add edx, eax
            cmp ecx, 0xc8
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x18], edx
            jl L004e15c5
    L004e1620:
            mov ecx, 1
            call PossibleUnlock
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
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
            nop
            nop
            nop
            nop
            mov ax, word ptr [gQuicktime_movie_file]
            sub esp, 0x104
            test ax, ax
            je L004e165a
            push eax
            call CloseMovieFile
            add esp, 4
    L004e165a:
            mov eax, dword ptr [gQuicktime_movie]
            push eax
            call CloseMovieFile
            add esp, 4
            mov edx, 1
            mov ecx, offset gQuick_time_temp_path
            call PDFileDelete
            lea ecx, [esp]
            push offset gQuick_time_temp_path
            push offset gMatchString_0065ef90
            push ecx
            call sprintf
            add esp, 0xc
            mov edx, 1
            lea ecx, [esp]
            call PDFileDelete
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            test eax, eax
            je L004e16b8
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], 0
    L004e16b8:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            test eax, eax
            je L004e16d4
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], 0
    L004e16d4:
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            test eax, eax
            je L004e16f0
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], 0
    L004e16f0:
            add esp, 0x104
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
