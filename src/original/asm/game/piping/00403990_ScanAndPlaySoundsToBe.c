/* Original assembly of ScanAndPlaySoundsToBe. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00403990
void C2_NAKED C2_HOOK_FASTCALL ScanAndPlaySoundsToBe(tPipe_chunk* pSession, tU32 pOldest_time, tU32 pYoungest_time) {
    __asm {
            mov eax, dword ptr [gDisable_sound]
            sub esp, 0xc
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov esi, edx
            jne L00403c3a
            fld dword ptr [gReplay_rate]
            mov eax, dword ptr [esp + 0x20]
            mov edi, ecx
            fabs
            fmul qword ptr [gDouble_00589338]
            mov dword ptr [gPipe_UNK_00676904], eax
            mov dword ptr [gPipe_UNK_006768b0], esi
            call _ftol
            mov dword ptr [gPipe_UNK_006768a8], eax
            mov dword ptr [esp + 0x10], esi
    L004039d3:
            mov eax, dword ptr [gPipe_play_ptr]
            mov ecx, dword ptr [gPipe_record_ptr]
            cmp eax, ecx
            jne L004039e6
            xor eax, eax
            jmp L00403a33
    L004039e6:
            cmp eax, dword ptr [gPipe_buffer_oldest]
            jne L004039f5
            mov eax, 1
            jmp L00403a33
    L004039f5:
            fld dword ptr [gReplay_rate]
            fcomp dword ptr [gFLOAT_00589330]
            fnstsw ax
            test ah, 0x40
            jne L00403a26
            fld dword ptr [gReplay_rate]
            fcomp dword ptr [gFLOAT_00589330]
            fnstsw ax
            test ah, 0x41
            jne L00403a22
            mov eax, 1
            jmp L00403a33
    L00403a22:
            xor eax, eax
            jmp L00403a33
    L00403a26:
            mov edx, dword ptr [gPlay_direction]
            xor eax, eax
            test edx, edx
            setg al
    L00403a33:
            test eax, eax
            je L00403a94
            mov eax, dword ptr [edi + 4]
            xor ebx, ebx
            xor esi, esi
            test eax, eax
            jbe L00403a57
    L00403a42:
            mov edx, dword ptr [edi]
            lea ecx, [ebx + edi + 8]
            call LengthOfChunk
            add ebx, eax
            mov eax, dword ptr [edi + 4]
            inc esi
            cmp esi, eax
            jb L00403a42
    L00403a57:
            add ebx, 0xa
            test bl, 1
            je L00403a69
            push 0x62
            call FatalError
            add esp, 4
    L00403a69:
            mov eax, dword ptr [gPipe_buffer_working_end]
            add edi, ebx
            cmp edi, eax
            jb L00403a86
            cmp edi, dword ptr [gPipe_record_ptr]
            je L00403c3a
            mov edi, dword ptr [gPipe_buffer_start]
    L00403a86:
            cmp edi, dword ptr [gPipe_record_ptr]
            je L00403c3a
            jmp L00403abc
    L00403a94:
            cmp edi, dword ptr [gPipe_buffer_oldest]
            jne L00403aa4
            cmp edi, ecx
            jne L00403c3a
    L00403aa4:
            cmp edi, dword ptr [gPipe_buffer_start]
            jne L00403ab2
            mov edi, dword ptr [gPipe_buffer_working_end]
    L00403ab2:
            sub edi, 2
            xor ecx, ecx
            mov cx, word ptr [edi]
            sub edi, ecx
    L00403abc:
            mov eax, dword ptr [edi + 4]
            xor ebx, ebx
            xor ebp, ebp
            test eax, eax
            jbe L00403b04
            mov edx, dword ptr [gPipe_callbacks]
    L00403acd:
            mov eax, dword ptr [edi]
            lea ecx, [ebx + edi + 8]
            lea esi, [eax + eax*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L00403af3
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L00403afa
    L00403af3:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L00403afa:
            mov eax, dword ptr [edi + 4]
            add ebx, esi
            inc ebp
            cmp ebp, eax
            jb L00403acd
    L00403b04:
            add ebx, 0xa
            test bl, 1
            je L00403b16
            push 0x62
            call FatalError
            add esp, 4
    L00403b16:
            lea edx, [ebx + edi - 2]
            mov dword ptr [gPipe_buffer_end_marker], edx
            mov eax, dword ptr [edi]
            test eax, eax
            jne L00403b32
            mov eax, dword ptr [edi + 0xc]
            mov dword ptr [esp + 0x10], eax
            jmp L00403c03
    L00403b32:
            cmp eax, 2
            jne L00403c03
            mov eax, dword ptr [edi + 4]
            lea esi, [edi + 8]
            test eax, eax
            mov dword ptr [esp + 0x20], esi
            jle L00403c03
            mov ebp, eax
    L00403b4f:
            mov ecx, dword ptr [esi]
            call FUN_00564e5e
            mov esi, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x18], eax
            mov ecx, dword ptr [esi + 4]
            cmp ecx, 1
            mov dword ptr [esp + 0x14], ecx
            jle L00403b7f
            fild dword ptr [esp + 0x18]
            fild dword ptr [esp + 0x14]
            fmul qword ptr [gDouble_00589340]
            fdivp st(1), st(0)
            call _ftol
    L00403b7f:
            mov ecx, dword ptr [esp + 0x10]
            add eax, ecx
            mov ecx, dword ptr [gPipe_UNK_00676904]
            cmp eax, ecx
            jb L00403bb0
            cmp eax, dword ptr [gPipe_UNK_006768b0]
            jae L00403bb0
            mov edx, dword ptr [gPipe_callbacks]
            mov eax, dword ptr [edx + 0x3c]
            test eax, eax
            je L00403bfc
            lea ecx, [esp + 0x20]
            call eax
            mov esi, dword ptr [esp + 0x20]
            jmp L00403bfc
    L00403bb0:
            mov eax, dword ptr [gPipe_undo_enabled]
            mov ebx, esi
            test eax, eax
            jne L00403bfc
            mov ecx, dword ptr [gPipe_callbacks]
            mov eax, dword ptr [ecx + 0x38]
            test eax, eax
            je L00403bdf
            mov ecx, esi
            call eax
            mov ecx, dword ptr [gPipe_callbacks]
            mov esi, dword ptr [esp + 0x20]
            mov edx, dword ptr [ecx + 0x34]
            lea eax, [eax + edx + 4]
            jmp L00403be5
    L00403bdf:
            mov eax, dword ptr [ecx + 0x34]
            add eax, 4
    L00403be5:
            add esi, eax
            mov eax, dword ptr [gPipe_buffer_end_marker]
            cmp esi, eax
            mov dword ptr [esp + 0x20], esi
            je L00403bf6
            jle L00403bfc
    L00403bf6:
            mov esi, ebx
            mov dword ptr [esp + 0x20], esi
    L00403bfc:
            dec ebp
            jne L00403b4f
    L00403c03:
            mov eax, offset SoundTimeout
            test eax, eax
            je L004039d3
            mov eax, dword ptr [gPipe_UNK_00676904]
            mov ecx, dword ptr [esp + 0x10]
            cmp eax, ecx
            jb L00403c2d
            sub eax, ecx
            mov ecx, dword ptr [gPipe_UNK_006768a8]
            cmp eax, ecx
            jb L00403c2d
            xor eax, eax
            jmp L00403c32
    L00403c2d:
            mov eax, 1
    L00403c32:
            test eax, eax
            jne L004039d3
    L00403c3a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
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
