/* Original assembly of MovieRecordButtonPressed. movie.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004e1810
void C2_NAKED C2_HOOK_FASTCALL MovieRecordButtonPressed(void) {
    __asm {
            mov eax, dword ptr [gQuickTime_initialized]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            je L004e19f9
            mov eax, dword ptr [gNext_replay_record_state]
            cmp eax, 4
            jne L004e18b5
            mov edx, dword ptr [gRecording_paused]
            xor eax, eax
            cmp edx, ebx
            sete al
            cmp eax, ebx
            mov dword ptr [gRecording_paused], eax
            je L004e1886
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0x232b
            call DRS3StartSound
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0x157c
            call DRS3StartSound
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x119
            mov dword ptr [gStatus_message_2], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004e1886:
            mov ecx, dword ptr [gEffects_outlet]
            mov edx, 0x2333
            call DRS3StartSound
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x117
            mov dword ptr [gStatus_message_2], ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004e18b5:
            cmp eax, ebx
            jne L004e19f9
            mov eax, 1
            mov dword ptr [gStatus_message_1], 0x116
            mov dword ptr [gNext_replay_record_state], eax
            mov dword ptr [gShow_status_message], eax
            mov eax, dword ptr [gQuickTime_quality_code]
            mov dword ptr [gStatus_message_2], 0x118
            cmp eax, -1
            mov word ptr [gQuicktime_movie_file], bx
            mov dword ptr [gRecording_paused], ebx
            jne L004e194c
            xor ebp, ebp
            mov edi, offset gQuickTime_quality_options
    L004e18fe:
            mov esi, offset gQuick_time_quality
            mov eax, edi
    L004e1905:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004e1929
            cmp cl, bl
            je L004e1925
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004e1929
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L004e1905
    L004e1925:
            xor eax, eax
            jmp L004e192e
    L004e1929:
            sbb eax, eax
            sbb eax, -1
    L004e192e:
            cmp eax, ebx
            je L004e19fe
            add edi, 0x24
            inc ebp
            cmp edi, offset gQuickTime_quality_code
            jb L004e18fe
            mov dword ptr [gQuickTime_quality_code], 0x100
    L004e194c:
            cmp dword ptr [gQuickTime_compressor_code], ebx
            jne L004e19ba
            xor ebp, ebp
            mov edi, offset gQuickTime_compressor_options
    L004e195b:
            mov esi, offset gQuick_time_compressor
            mov eax, edi
    L004e1962:
            mov dl, byte ptr [eax]
            mov cl, dl
            cmp dl, byte ptr [esi]
            jne L004e1986
            cmp cl, bl
            je L004e1982
            mov dl, byte ptr [eax + 1]
            mov cl, dl
            cmp dl, byte ptr [esi + 1]
            jne L004e1986
            add eax, 2
            add esi, 2
            cmp cl, bl
            jne L004e1962
    L004e1982:
            xor eax, eax
            jmp L004e198b
    L004e1986:
            sbb eax, eax
            sbb eax, -1
    L004e198b:
            cmp eax, ebx
            je L004e199d
            add edi, 0x24
            inc ebp
            cmp edi, offset gQuickTime_quality_options
            jb L004e195b
            jmp L004e19b0
    L004e199d:
            lea eax, [ebp + ebp*8]
            mov ecx, dword ptr [eax*4 + gQuickTime_compressor_options+0x20]
            mov dword ptr [gQuickTime_compressor_code], ecx
            jmp L004e19ba
    L004e19b0:
            mov dword ptr [gQuickTime_compressor_code], 0x726c6520
    L004e19ba:
            mov edi, offset gQuick_time_temp_path
            or ecx, 0xffffffff
            xor eax, eax
            mov word ptr [gQt_file_spec], bx
            repne scasb
            not ecx
            sub edi, ecx
            mov dword ptr [gQt_file_spec+0x2], ebx
            mov edx, ecx
            mov esi, edi
            mov edi, offset gQt_file_spec+0x6
            push offset gQt_file_spec+0x6
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            call c2pstr
            add esp, 4
    L004e19f9:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004e19fe:
            lea eax, [ebp + ebp*8]
            mov ecx, dword ptr [eax*4 + gQuickTime_quality_options+0x20]
            mov dword ptr [gQuickTime_quality_code], ecx
            jmp L004e194c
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
    }
}
