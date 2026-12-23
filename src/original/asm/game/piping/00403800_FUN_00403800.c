/* Original assembly of FUN_00403800. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00403800
C2_NAKED tPipe_chunk_data* C2_HOOK_FASTCALL FUN_00403800(tPipe_chunk* pSession, tPipe_chunk_type pType, tU32 pOwner) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [esp + 0x14]
            push ebx
            push ebp
            mov ebp, ecx
            xor ecx, ecx
            mov dword ptr [esp + 0xc], edx
            mov edx, dword ptr [gPipe_callbacks]
            and eax, 0xfff
            push esi
            push edi
            mov dword ptr [esp + 0x18], eax
    L00403822:
            cmp ebp, dword ptr [gPipe_buffer_oldest]
            jne L00403836
            cmp ebp, dword ptr [gPipe_record_ptr]
            jne L0040397a
    L00403836:
            cmp ebp, dword ptr [gPipe_buffer_start]
            jne L00403844
            mov ebp, dword ptr [gPipe_buffer_working_end]
    L00403844:
            mov esi, dword ptr [gPipe_session_search_limit]
            sub ebp, 2
            xor eax, eax
            mov ax, word ptr [ebp]
            sub ebp, eax
            mov eax, ecx
            inc ecx
            cmp eax, esi
            mov dword ptr [esp + 0x1c], ecx
            jge L0040397a
            mov eax, dword ptr [ebp + 4]
            xor ebx, ebx
            xor edi, edi
            mov dword ptr [esp + 0x10], 0
            test eax, eax
            jbe L004038af
    L00403877:
            mov eax, dword ptr [ebp]
            lea ecx, [ebx + ebp + 8]
            lea esi, [eax + eax*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L0040389e
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L004038a5
    L0040389e:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L004038a5:
            mov eax, dword ptr [ebp + 4]
            add ebx, esi
            inc edi
            cmp edi, eax
            jb L00403877
    L004038af:
            add ebx, 0xa
            test bl, 1
            je L004038c7
            push 0x62
            call FatalError
            mov edx, dword ptr [gPipe_callbacks]
            add esp, 4
    L004038c7:
            lea ecx, [ebx + ebp - 2]
            lea edi, [ebp + 8]
            mov dword ptr [gPipe_buffer_end_marker], ecx
            mov eax, dword ptr [ebp + 4]
            test eax, eax
            mov dword ptr [esp + 0x24], 0
            jbe L00403951
    L004038e3:
            mov esi, dword ptr [esp + 0x14]
            mov eax, dword ptr [ebp]
            cmp eax, esi
            jne L00403951
            mov eax, dword ptr [edi]
            mov ebx, dword ptr [esp + 0x18]
            and eax, 0xfff
            cmp eax, ebx
            je L00403962
            mov eax, dword ptr [gPipe_undo_enabled]
            mov ebx, edi
            test eax, eax
            jne L00403941
            lea esi, [esi + esi*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L00403930
            mov ecx, edi
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            mov ecx, dword ptr [gPipe_buffer_end_marker]
            jmp L00403937
    L00403930:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L00403937:
            add edi, esi
            cmp edi, ecx
            je L0040393f
            jle L00403941
    L0040393f:
            mov edi, ebx
    L00403941:
            mov eax, dword ptr [esp + 0x24]
            mov esi, dword ptr [ebp + 4]
            inc eax
            cmp eax, esi
            mov dword ptr [esp + 0x24], eax
            jb L004038e3
    L00403951:
            mov ecx, dword ptr [esp + 0x1c]
    L00403955:
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            jne L0040396e
            jmp L00403822
    L00403962:
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 4
    L0040396e:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x10
            ret 4
    L0040397a:
            mov dword ptr [esp + 0x10], 1
            jmp L00403955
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
