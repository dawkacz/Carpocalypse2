/* Original assembly of Timers_EndFrame. timer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00504740
void C2_NAKED C2_HOOK_FASTCALL Timers_EndFrame(void) {
    __asm {
            mov eax, dword ptr [gTimers_stack_size]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            je L00504759
            mov ecx, offset gMatchFloat_00660e4c
            call PDFatalError
    L00504759:
            mov eax, dword ptr [gTimers+0x200]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x1fc]
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers+0x204]
            mov edx, dword ptr [esi]
            sub eax, edi
            add edx, eax
            mov dword ptr [esi], edx
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_frame_count]
            mov edi, dword ptr [gTimers_enough_samples]
            inc ecx
            cmp edi, ebx
            mov dword ptr [gTimers_frame_end_time], eax
            mov dword ptr [gTimers_frame_count], ecx
            jne L005047b0
            mov eax, ecx
            cmp eax, 0x40
            jle L005047b0
            mov edi, 1
            mov dword ptr [gTimers_enough_samples], edi
    L005047b0:
            xor esi, esi
            mov eax, offset gTimers
    L005047b7:
            mov dword ptr [eax], ebx
            lea ecx, [eax + 4]
            mov edx, 1
    L005047c1:
            mov ebp, dword ptr [ecx]
            add ecx, 4
            add dword ptr [eax], ebp
            dec edx
            jne L005047c1
            mov edx, dword ptr [eax]
            mov byte ptr [eax + 8], bl
            add esi, edx
            cmp edi, ebx
            je L005047e2
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [eax + 0x10]
            cmp ecx, edx
            jbe L005047e2
            mov dword ptr [eax + 0x10], ecx
    L005047e2:
            add eax, 0x1c
            cmp eax, offset gTimers_max_index
            jl L005047b7
            mov ecx, dword ptr [gTimers_frame_start_time]
            mov edi, dword ptr [gTimers_frame_end_time]
            lea eax, [esi + ecx]
            sub eax, edi
            pop edi
            cdq
            xor eax, edx
            pop esi
            sub eax, edx
            pop ebp
            mov dword ptr [gTimers_tolerance], eax
            pop ebx
            ret
            nop
            nop
            nop
            nop
    }
}
