/* Original assembly of EndPipingSession2. piping.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00402660
void C2_NAKED C2_HOOK_FASTCALL EndPipingSession2(int pMunge_reentrancy) {
    __asm {
            sub esp, 0x10
            mov eax, dword ptr [gPipe_buffer_start]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov dword ptr [esp + 0x1c], ecx
            je L00402883
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L00402883
            mov eax, dword ptr [gProgram_state+0x28]
            test eax, eax
            je L00402883
            mov eax, dword ptr [gLocal_buffer_size]
            mov ecx, dword ptr [gLocal_buffer]
            mov word ptr [eax + ecx], ax
            mov ecx, dword ptr [gLocal_buffer_size]
            mov edx, dword ptr [gLocal_buffer]
            add ecx, 2
            mov dword ptr [gLocal_buffer_size], ecx
            mov eax, dword ptr [edx + 4]
            test eax, eax
            je L00402819
            cmp ecx, 0x3a98
            ja L00402819
            mov eax, dword ptr [gPipe_record_ptr]
            mov esi, dword ptr [gPipe_buffer_phys_end]
            lea edx, [ecx + eax]
            cmp edx, esi
            jbe L004026fa
            mov edi, dword ptr [gPipe_buffer_start]
            mov dword ptr [gPipe_buffer_working_end], eax
            mov dword ptr [gPipe_buffer_oldest], edi
            mov dword ptr [gPipe_record_ptr], edi
            mov eax, edi
            jmp L00402700
    L004026fa:
            mov edi, dword ptr [gPipe_buffer_oldest]
    L00402700:
            cmp eax, edi
            ja L004027d9
            mov edx, dword ptr [gPipe_callbacks]
    L0040270e:
            lea esi, [ecx + eax]
            cmp esi, edi
            jbe L004027d9
            mov ecx, dword ptr [edi + 4]
            lea eax, [edi + 4]
            xor ebx, ebx
            mov ebp, edi
            test ecx, ecx
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x18], eax
            jbe L00402781
            lea eax, [edi + 8]
            mov dword ptr [esp + 0x14], eax
    L00402736:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [esp + 0x14]
            add ecx, ebx
            lea esi, [eax + eax*2]
            shl esi, 3
            mov eax, dword ptr [edx + esi + 8]
            test eax, eax
            je L00402765
            call eax
            mov edx, dword ptr [gPipe_callbacks]
            mov edi, dword ptr [gPipe_buffer_oldest]
            mov ecx, dword ptr [edx + esi + 4]
            lea esi, [eax + ecx + 4]
            jmp L0040276c
    L00402765:
            mov esi, dword ptr [edx + esi + 4]
            add esi, 4
    L0040276c:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x10]
            add ebx, esi
            inc eax
            mov esi, dword ptr [ecx]
            mov dword ptr [esp + 0x10], eax
            cmp eax, esi
            jb L00402736
    L00402781:
            add ebx, 0xa
            test bl, 1
            je L0040279f
            push 0x62
            call FatalError
            mov edi, dword ptr [gPipe_buffer_oldest]
            mov edx, dword ptr [gPipe_callbacks]
            add esp, 4
    L0040279f:
            mov eax, dword ptr [gPipe_buffer_working_end]
            add edi, ebx
            cmp edi, eax
            mov dword ptr [gPipe_buffer_oldest], edi
            jb L004027c6
            mov eax, dword ptr [gPipe_buffer_phys_end]
            mov edi, dword ptr [gPipe_buffer_start]
            mov dword ptr [gPipe_buffer_working_end], eax
            mov dword ptr [gPipe_buffer_oldest], edi
    L004027c6:
            mov eax, dword ptr [gPipe_record_ptr]
            mov ecx, dword ptr [gLocal_buffer_size]
            cmp eax, edi
            jbe L0040270e
    L004027d9:
            test edi, edi
            jne L004027e2
            mov dword ptr [gPipe_buffer_oldest], eax
    L004027e2:
            mov esi, dword ptr [gLocal_buffer]
            mov edx, ecx
            mov edi, eax
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov eax, dword ptr [gPipe_record_ptr]
            mov edx, dword ptr [gLocal_buffer_size]
            mov ecx, dword ptr [gPipe_buffer_working_end]
            add eax, edx
            cmp eax, ecx
            mov dword ptr [gPipe_record_ptr], eax
            jbe L00402819
            mov dword ptr [gPipe_buffer_working_end], eax
    L00402819:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            je L00402883
            mov eax, dword ptr [gReentrancy_count]
            test eax, eax
            je L00402883
            dec eax
            mov dword ptr [gReentrancy_count], eax
            je L00402883
            mov ecx, dword ptr [gPipe_buffer_start]
            mov eax, dword ptr [eax*4 + gReentrancy_array_base_minus_one]
            test ecx, ecx
            je L00402883
            mov ecx, dword ptr [gPed_676914]
            test ecx, ecx
            jne L00402883
            mov ecx, dword ptr [gProgram_state+0x28]
            test ecx, ecx
            je L00402883
            mov ecx, dword ptr [gLocal_buffer]
            mov dword ptr [ecx], eax
            mov edx, dword ptr [gLocal_buffer]
            mov dword ptr [edx + 4], 0
            mov eax, dword ptr [gLocal_buffer]
            add eax, 8
            mov dword ptr [gLocal_buffer_size], 8
            mov dword ptr [gMr_chunky], eax
    L00402883:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
