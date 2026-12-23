/* Original assembly of FindNextChunk. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004030f0
C2_NAKED tPipe_chunk_data* C2_HOOK_FASTCALL FindNextChunk(tPipe_chunk_type pType, uintptr_t pOwner) {
    __asm {
            sub esp, 8
            mov eax, dword ptr [gPipe_record_ptr]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [gPipe_play_ptr]
            mov esi, ecx
            cmp edi, eax
            mov dword ptr [esp + 0x14], edx
            mov dword ptr [esp + 0x10], esi
            je L004031fd
            mov edx, dword ptr [gPipe_callbacks]
    L0040311a:
            cmp dword ptr [edi], esi
            jne L0040316f
            mov eax, dword ptr [edi + 4]
            xor ebp, ebp
            test eax, eax
            lea ebx, [edi + 8]
            jbe L0040316f
    L0040312a:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [ebx]
            cmp ecx, eax
            je L004031f3
            lea esi, [esi + esi*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L0040315a
            mov ecx, ebx
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L00403161
    L0040315a:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L00403161:
            mov eax, dword ptr [edi + 4]
            add ebx, esi
            mov esi, dword ptr [esp + 0x10]
            inc ebp
            cmp ebp, eax
            jb L0040312a
    L0040316f:
            mov eax, dword ptr [edi + 4]
            xor ebx, ebx
            xor ebp, ebp
            test eax, eax
            jbe L004031b5
    L0040317a:
            mov eax, dword ptr [edi]
            lea ecx, [ebx + edi + 8]
            lea esi, [eax + eax*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L004031a0
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L004031a7
    L004031a0:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L004031a7:
            mov eax, dword ptr [edi + 4]
            add ebx, esi
            inc ebp
            cmp ebp, eax
            jb L0040317a
            mov esi, dword ptr [esp + 0x10]
    L004031b5:
            add ebx, 0xa
            test bl, 1
            je L004031cd
            push 0x62
            call FatalError
            mov edx, dword ptr [gPipe_callbacks]
            add esp, 4
    L004031cd:
            mov eax, dword ptr [gPipe_buffer_working_end]
            add edi, ebx
            cmp edi, eax
            jb L004031e6
            cmp edi, dword ptr [gPipe_record_ptr]
            je L004031fd
            mov edi, dword ptr [gPipe_buffer_start]
    L004031e6:
            cmp edi, dword ptr [gPipe_record_ptr]
            je L004031fd
            jmp L0040311a
    L004031f3:
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret
    L004031fd:
            pop edi
            pop esi
            pop ebp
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
