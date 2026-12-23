/* Original assembly of ARScanBuffer. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00402e10
int C2_NAKED C2_HOOK_FASTCALL ARScanBuffer(tU8** pPtr, tPipe_chunk_type pType, tU32 pDefault_time, tARScanBuffer_callback* pCallback, tARScanBuffer_time_check* pTime_check) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [esp + 0xc]
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x1c], eax
    L00402e29:
            mov edx, dword ptr [gPipe_callbacks]
    L00402e2f:
            mov eax, dword ptr [gPipe_play_ptr]
            mov edi, dword ptr [gPipe_record_ptr]
            mov ecx, dword ptr [gPipe_buffer_oldest]
            cmp eax, edi
            jne L00402e48
            xor eax, eax
            jmp L00402e91
    L00402e48:
            cmp eax, ecx
            jne L00402e53
            mov eax, 1
            jmp L00402e91
    L00402e53:
            fld dword ptr [gReplay_rate]
            fcomp dword ptr [gFLOAT_00589330]
            fnstsw ax
            test ah, 0x40
            jne L00402e84
            fld dword ptr [gReplay_rate]
            fcomp dword ptr [gFLOAT_00589330]
            fnstsw ax
            test ah, 0x41
            jne L00402e80
            mov eax, 1
            jmp L00402e91
    L00402e80:
            xor eax, eax
            jmp L00402e91
    L00402e84:
            mov ebx, dword ptr [gPlay_direction]
            xor eax, eax
            test ebx, ebx
            setg al
    L00402e91:
            test eax, eax
            je L00402f26
            mov edi, dword ptr [esi]
            xor ebx, ebx
            xor ebp, ebp
            mov eax, dword ptr [edi + 4]
            test eax, eax
            jbe L00402ee1
    L00402ea6:
            mov eax, dword ptr [edi]
            lea ecx, [ebx + edi + 8]
            lea esi, [eax + eax*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L00402ecc
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L00402ed3
    L00402ecc:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L00402ed3:
            mov eax, dword ptr [edi + 4]
            add ebx, esi
            inc ebp
            cmp ebp, eax
            jb L00402ea6
            mov esi, dword ptr [esp + 0x10]
    L00402ee1:
            add ebx, 0xa
            test bl, 1
            je L00402ef3
            push 0x62
            call FatalError
            add esp, 4
    L00402ef3:
            mov edx, dword ptr [esi]
            add edx, ebx
            mov dword ptr [esi], edx
            mov ecx, dword ptr [gPipe_buffer_working_end]
            mov eax, edx
            cmp eax, ecx
            jb L00402f15
            cmp eax, dword ptr [gPipe_record_ptr]
            je L00402f15
            mov edx, dword ptr [gPipe_buffer_start]
            mov dword ptr [esi], edx
    L00402f15:
            mov eax, dword ptr [gPipe_record_ptr]
            mov ecx, dword ptr [esi]
            cmp ecx, eax
            je L00403012
            jmp L00402f56
    L00402f26:
            mov eax, dword ptr [esi]
            cmp eax, ecx
            jne L00402f34
            cmp eax, edi
            jne L00403012
    L00402f34:
            cmp eax, dword ptr [gPipe_buffer_start]
            jne L00402f44
            mov ecx, dword ptr [gPipe_buffer_working_end]
            mov dword ptr [esi], ecx
    L00402f44:
            mov edx, dword ptr [esi]
            add edx, -2
            mov dword ptr [esi], edx
            mov eax, edx
            xor edx, edx
            mov dx, word ptr [eax]
            sub eax, edx
            mov dword ptr [esi], eax
    L00402f56:
            mov edi, dword ptr [esi]
            mov edx, dword ptr [gPipe_callbacks]
            xor ebx, ebx
            xor ebp, ebp
            mov eax, dword ptr [edi + 4]
            test eax, eax
            jbe L00402fa4
    L00402f69:
            mov eax, dword ptr [edi]
            lea ecx, [ebx + edi + 8]
            lea esi, [eax + eax*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L00402f8f
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L00402f96
    L00402f8f:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L00402f96:
            mov eax, dword ptr [edi + 4]
            add ebx, esi
            inc ebp
            cmp ebp, eax
            jb L00402f69
            mov esi, dword ptr [esp + 0x10]
    L00402fa4:
            add ebx, 0xa
            test bl, 1
            je L00402fbc
            push 0x62
            call FatalError
            mov edx, dword ptr [gPipe_callbacks]
            add esp, 4
    L00402fbc:
            mov eax, dword ptr [esi]
            lea ecx, [ebx + eax - 2]
            mov dword ptr [gPipe_buffer_end_marker], ecx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax]
            test ecx, ecx
            jne L00402fd9
            mov eax, dword ptr [eax + 0xc]
            mov dword ptr [esp + 0x1c], eax
            jmp L00402ff8
    L00402fd9:
            cmp ecx, dword ptr [esp + 0x14]
            jne L00402ff8
            mov ecx, dword ptr [esp + 0x1c]
            mov edx, dword ptr [eax + 4]
            push ecx
            lea ecx, [eax + 8]
            call dword ptr [esp + 0x24]
            test eax, eax
            jne L00403012
            mov edx, dword ptr [gPipe_callbacks]
    L00402ff8:
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L00402e2f
            mov ecx, dword ptr [esp + 0x1c]
            call eax
            test eax, eax
            jne L00402e29
    L00403012:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0xc
            nop
            nop
            nop
            nop
    }
}
