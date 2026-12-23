/* Original assembly of ARDoActionReplay. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00403260
void C2_NAKED C2_HOOK_FASTCALL ARDoActionReplay(int pStep_count, tARDoActionReplay_step_callback* pStep_callback, tARDoActionReplay_frame_callback* pFrame_start_callback, tARDoActionReplay_frame_callback* pFrame_end_callback) {
    __asm {
            sub esp, 0x34
            mov eax, dword ptr [gPipe_play_ptr]
            push ebx
            push ebp
            push esi
            mov ebx, ecx
            push edi
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x24], ebx
            xor esi, esi
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x40], eax
            call GetTotalTime
            mov dword ptr [esp + 0x3c], eax
            mov eax, ebx
            cdq
            xor eax, edx
            mov dword ptr [esp + 0x30], esi
            sub eax, edx
            test eax, eax
            mov dword ptr [esp + 0x38], eax
            jle L0040365b
    L004032a0:
            cmp esi, dword ptr [esp + 0x10]
            je L0040365b
            xor ecx, ecx
            call KeyIsDown
            test eax, eax
            jne L0040365b
            mov esi, dword ptr [esp + 0x10]
            test ebx, ebx
            jle L0040330d
            mov edx, dword ptr [gPipe_record_ptr]
            mov eax, dword ptr [gPipe_play_ptr]
            cmp eax, edx
            je L00403362
            cmp dword ptr [esi], 0
            je L00403303
    L004032d9:
            mov ecx, esi
            call LengthOfSession
            mov edx, dword ptr [gPipe_record_ptr]
            add esi, eax
            cmp esi, dword ptr [gPipe_buffer_working_end]
            jb L004032fa
            cmp esi, edx
            je L00403362
            mov esi, dword ptr [gPipe_buffer_start]
    L004032fa:
            cmp esi, edx
            je L00403362
            cmp dword ptr [esi], 0
            jne L004032d9
    L00403303:
            mov eax, dword ptr [esi + 0xc]
            mov dword ptr [gLast_replay_frame_time], eax
            jmp L00403362
    L0040330d:
            mov edi, dword ptr [gPipe_buffer_oldest]
            mov edx, dword ptr [gPipe_record_ptr]
            cmp esi, edi
            jne L00403321
            cmp esi, edx
            jne L00403362
    L00403321:
            mov eax, dword ptr [gPipe_buffer_start]
            mov ecx, dword ptr [gPipe_buffer_working_end]
            cmp esi, eax
            jne L00403332
            mov esi, ecx
    L00403332:
            sub esi, 2
            xor ebp, ebp
            mov bp, word ptr [esi]
            sub esi, ebp
    L0040333c:
            cmp esi, edi
            jne L00403344
            cmp esi, edx
            jne L00403362
    L00403344:
            cmp esi, eax
            jne L0040334a
            mov esi, ecx
    L0040334a:
            sub esi, 2
            xor ebp, ebp
            mov bp, word ptr [esi]
            sub esi, ebp
            cmp dword ptr [esi], 0
            jne L0040333c
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [gLast_replay_frame_time], ecx
    L00403362:
            mov eax, dword ptr [gPlay_direction]
            test eax, eax
            jle L00403375
            cmp dword ptr [gPipe_play_ptr], edx
            jne L00403386
            test eax, eax
    L00403375:
            jge L004033ae
            mov edx, dword ptr [gPipe_play_ptr]
            mov eax, dword ptr [gPipe_buffer_oldest]
            cmp edx, eax
            je L004033ae
    L00403386:
            mov eax, dword ptr [gPipe_count_callbacks]
            xor edi, edi
            test eax, eax
            jle L004033ae
            xor esi, esi
    L00403393:
            mov eax, dword ptr [gPipe_callbacks]
            mov eax, dword ptr [eax + esi]
            test eax, eax
            je L004033a1
            call eax
    L004033a1:
            mov eax, dword ptr [gPipe_count_callbacks]
            inc edi
            add esi, 0x18
            cmp edi, eax
            jl L00403393
    L004033ae:
            mov ecx, dword ptr [gFrame_period]
            call dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x10]
            test ebx, ebx
            mov dword ptr [esp + 0x34], ecx
            jle L004034c3
    L004033c8:
            cmp ecx, dword ptr [gPipe_record_ptr]
            jne L004033da
            mov eax, 1
            jmp L004034a5
    L004033da:
            mov eax, dword ptr [ecx + 4]
            lea edi, [ecx + 4]
            xor ebx, ebx
            xor esi, esi
            test eax, eax
            mov ebp, ecx
            jbe L0040340c
            add ecx, 8
            mov dword ptr [esp + 0x20], ecx
    L004033f1:
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [ebp]
            add ecx, ebx
            call LengthOfChunk
            add ebx, eax
            mov eax, dword ptr [edi]
            inc esi
            cmp esi, eax
            jb L004033f1
            mov ecx, dword ptr [esp + 0x10]
    L0040340c:
            add ebx, 0xa
            test bl, 1
            je L00403422
            push 0x62
            call FatalError
            mov ecx, dword ptr [esp + 0x14]
            add esp, 4
    L00403422:
            lea edx, [ebx + ecx - 2]
            lea eax, [ecx + 8]
            mov dword ptr [gPipe_buffer_end_marker], edx
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [ecx + 4]
            mov esi, dword ptr [ecx]
            xor edi, edi
            test eax, eax
            jbe L00403470
            lea eax, [esi + esi*2]
            lea ebx, [eax*8 + 0xc]
    L00403448:
            mov ecx, dword ptr [gPipe_callbacks]
            mov eax, dword ptr [ecx + ebx]
            test eax, eax
            je L0040345b
            lea ecx, [esp + 0x1c]
            call eax
    L0040345b:
            mov edx, esi
            lea ecx, [esp + 0x1c]
            call ARAdvanceChunkPtr
            mov ecx, dword ptr [esp + 0x10]
            inc edi
            cmp edi, dword ptr [ecx + 4]
            jb L00403448
    L00403470:
            call LengthOfSession
            mov ecx, dword ptr [esp + 0x10]
            add ecx, eax
            mov eax, dword ptr [gPipe_buffer_working_end]
            cmp ecx, eax
            mov dword ptr [esp + 0x10], ecx
            jb L0040349a
            cmp ecx, dword ptr [gPipe_record_ptr]
            je L0040349a
            mov ecx, dword ptr [gPipe_buffer_start]
            mov dword ptr [esp + 0x10], ecx
    L0040349a:
            mov ebx, dword ptr [esp + 0x24]
            xor eax, eax
            test esi, esi
            sete al
    L004034a5:
            test eax, eax
            jne L004034b8
            mov ecx, ebx
            call dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x10]
            jmp L004033c8
    L004034b8:
            mov dword ptr [gPipe_play_ptr], ecx
            jmp L00403638
    L004034c3:
            jge L00403638
    L004034c9:
            lea ecx, [esp + 0x10]
            call MoveSessionPointerBackOne
            test eax, eax
            je L004034e0
            mov eax, 1
            jmp L00403620
    L004034e0:
            mov ecx, dword ptr [esp + 0x10]
            call LengthOfSession
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x20], 0
            lea edx, [eax + ecx - 2]
            lea eax, [ecx + 8]
            mov dword ptr [gPipe_buffer_end_marker], edx
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ecx + 4]
            mov ebp, dword ptr [ecx]
            test eax, eax
            jbe L004035fc
            mov esi, dword ptr [gPipe_callbacks]
            lea edi, [ebp + ebp*2]
            shl edi, 3
    L00403520:
            mov eax, dword ptr [esi + edi + 0x10]
            mov ebx, dword ptr [gPipe_buffer_end_marker]
            cmp eax, 2
            jl L00403552
            cmp eax, 5
            je L00403552
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [ecx]
            mov ecx, dword ptr [esp + 0x10]
            push edx
            mov edx, dword ptr [ecx]
            call FUN_00403800
            mov esi, dword ptr [gPipe_callbacks]
            mov dword ptr [esp + 0x18], eax
            jmp L00403558
    L00403552:
            xor eax, eax
            mov dword ptr [esp + 0x18], eax
    L00403558:
            mov dword ptr [gPipe_buffer_end_marker], ebx
            mov ecx, dword ptr [esi + edi + 0x10]
            dec ecx
            cmp ecx, 4
            ja L004035e0
            jmp dword ptr [ecx*4 + 0x403708]
            mov eax, dword ptr [esi + edi + 0xc]
            test eax, eax
            je L004035e0
            lea ecx, [esp + 0x14]
            call eax
            jmp L004035cf
            mov ecx, dword ptr [esi + edi + 0xc]
            test ecx, ecx
            je L004035e0
            test eax, eax
            je L004035cf
            jmp L00403599
            mov ebx, dword ptr [esi + edi + 0xc]
            test ebx, ebx
            je L004035e0
            test eax, eax
            je L004035b7
    L00403599:
            lea ecx, [esp + 0x18]
            mov dword ptr [gPipe_undo_enabled], 1
            call dword ptr [esi + edi + 0xc]
            mov dword ptr [gPipe_undo_enabled], 0
            jmp L004035cf
    L004035b7:
            lea ecx, [esp + 0x14]
            call ebx
            jmp L004035da
            mov esi, dword ptr [esi + edi + 0x14]
            test esi, esi
            je L004035cf
            mov edx, eax
            lea ecx, [esp + 0x14]
            call esi
    L004035cf:
            mov edx, ebp
            lea ecx, [esp + 0x14]
            call ARAdvanceChunkPtr
    L004035da:
            mov esi, dword ptr [gPipe_callbacks]
    L004035e0:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x20]
            inc eax
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x20], eax
            cmp eax, edx
            jb L00403520
            mov ebx, dword ptr [esp + 0x24]
    L004035fc:
            mov dword ptr [esp + 0x28], ecx
            lea ecx, [esp + 0x28]
            call MoveSessionPointerBackOne
            test eax, eax
            je L00403614
            mov eax, 1
            jmp L00403620
    L00403614:
            mov edx, dword ptr [esp + 0x28]
            xor eax, eax
            cmp dword ptr [edx], 0
            sete al
    L00403620:
            test eax, eax
            jne L0040362f
            mov ecx, ebx
            call dword ptr [esp + 0x2c]
            jmp L004034c9
    L0040362f:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [gPipe_play_ptr], eax
    L00403638:
            mov ecx, dword ptr [gFrame_period]
            call dword ptr [esp + 0x4c]
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x38]
            mov esi, dword ptr [esp + 0x34]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x30], eax
            jl L004032a0
    L0040365b:
            mov eax, dword ptr [gPipe_play_ptr]
            mov ecx, dword ptr [gPipe_record_ptr]
            cmp eax, ecx
            jne L0040366e
            xor eax, eax
            jmp L004036bb
    L0040366e:
            cmp eax, dword ptr [gPipe_buffer_oldest]
            jne L0040367d
            mov eax, 1
            jmp L004036bb
    L0040367d:
            fld dword ptr [gReplay_rate]
            fcomp dword ptr [gFLOAT_00589330]
            fnstsw ax
            test ah, 0x40
            jne L004036ae
            fld dword ptr [gReplay_rate]
            fcomp dword ptr [gFLOAT_00589330]
            fnstsw ax
            test ah, 0x41
            jne L004036aa
            mov eax, 1
            jmp L004036bb
    L004036aa:
            xor eax, eax
            jmp L004036bb
    L004036ae:
            mov ecx, dword ptr [gPlay_direction]
            xor eax, eax
            test ecx, ecx
            setg al
    L004036bb:
            test eax, eax
            jne L004036d2
            call GetTotalTime
            mov edx, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esp + 0x40]
            push eax
            call ScanAndPlaySoundsToBe
    L004036d2:
            cmp esi, dword ptr [esp + 0x10]
            jne L004036ec
            mov dword ptr [gReplay_rate], 0
            mov dword ptr [gReplay_pause_state], 1
    L004036ec:
            xor ecx, ecx
            call KeyIsDown
            test eax, eax
            je L004036fc
            call WaitForNoKeys
    L004036fc:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret 8
            mov edi, edi
            _emit 0x6f
            _emit 0x35
            _emit 0x40
            _emit 0x00
            _emit 0x7f
            _emit 0x35
            _emit 0x40
            _emit 0x00
            _emit 0x8d
            _emit 0x35
            _emit 0x40
            _emit 0x00
            _emit 0xbf
            _emit 0x35
            _emit 0x40
            _emit 0x00
            _emit 0xbf
            _emit 0x35
            _emit 0x40
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
