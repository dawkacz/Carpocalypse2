/* Original assembly of MungeAIWorld. mainloop.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00401170
void C2_NAKED C2_HOOK_FASTCALL MungeAIWorld(tU32 pFrame_period) {
    __asm {
            sub esp, 8
            push ebx
            push esi
            push edi
            mov ebx, ecx
            call GetTotalTime
            test eax, eax
            mov dword ptr [gTime_stamp_for_this_munging], eax
            jne L00401190
            call PDGetTotalTime
            mov dword ptr [gTime_stamp_for_this_munging], eax
    L00401190:
            mov dword ptr [esp + 0xc], ebx
            mov dword ptr [esp + 0x10], 0
            fild qword ptr [esp + 0xc]
            mov eax, dword ptr [gTimers_stack_size]
            mov dword ptr [gFrame_period_for_this_munging], ebx
            test eax, eax
            fmul dword ptr [gMatchFloat_0058930c]
            mov dword ptr [eax*4 + gTimers_stack], 6
            fstp dword ptr [gDrone_delta_time]
            je L004011ea
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor ecx, ecx
            mov cl, byte ptr [esi + gTimers+0x8]
            jmp L00401206
    L004011ea:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
    L00401206:
            sub edx, eax
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov dword ptr [gTimers+0xb4], eax
            inc edi
            mov dword ptr [gTimers_stack_size], edi
            call DoDronePerGameFrameStuff
            mov eax, dword ptr [gTimers+0xb0]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0xac]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0xb4]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L00401296
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [edx*4 + gMatchData_006b75dc]
            mov esi, ecx
            shl esi, 3
            sub esi, ecx
            mov ecx, dword ptr [gTimers_max_index]
            mov dword ptr [esi*4 + gTimers+0xc], eax
            jmp L004012b5
    L00401296:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov edx, dword ptr [gTimers_stack_size]
    L004012b5:
            dec edx
            mov dword ptr [gTimers_stack_size], edx
            mov dword ptr [edx*4 + gTimers_stack], 7
            je L004012f8
            mov eax, dword ptr [edx*4 + gMatchData_006b75dc]
            xor ecx, ecx
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            sub edx, eax
            shl esi, 2
            mov cl, byte ptr [esi + gTimers+0x8]
            add ecx, edx
            lea edi, [ecx*4 + gTimers+0x4]
            jmp L0040131a
    L004012f8:
            mov esi, ecx
            mov edx, ecx
            shl esi, 3
            sub esi, ecx
            xor eax, eax
            shl esi, 2
            shl edx, 3
            mov al, byte ptr [esi + gTimers+0x8]
            sub edx, ecx
            add eax, edx
            lea edi, [eax*4 + gTimers+0x4]
    L0040131a:
            call PDGetMicroseconds
            mov edx, dword ptr [esi + gTimers+0xc]
            mov ecx, dword ptr [edi]
            sub eax, edx
            add ecx, eax
            mov dword ptr [edi], ecx
            call PDGetMicroseconds
            mov edi, dword ptr [gTimers_stack_size]
            mov ecx, ebx
            inc edi
            mov dword ptr [gTimers+0xd0], eax
            mov dword ptr [gTimers_stack_size], edi
            call MungeOpponents
            mov eax, dword ptr [gTimers+0xcc]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0xc8]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0xd0]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L0040138d
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            jmp L00401398
    L0040138d:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
    L00401398:
            mov edx, ecx
            mov dword ptr [gFirst_drone_processing], 0
            shl edx, 3
            sub edx, ecx
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov eax, dword ptr [gTimers_stack_size]
            dec eax
            mov dword ptr [gTimers_stack_size], eax
            call ProcessShitMines
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
            nop
            nop
            nop
    }
}
