/* Original assembly of NetGetNextMessage. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049ff70
C2_NAKED tNet_message* C2_HOOK_FASTCALL NetGetNextMessage(tNet_game_details* pDetails, void** pSender_address) {
    __asm {
            mov eax, dword ptr [gTimers_stack_size]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            mov ebx, edx
            mov ebp, ecx
            mov dword ptr [eax*4 + gTimers_stack], 9
            je L0049ffb0
            mov eax, dword ptr [eax*4 + gMatchData_006b75dc]
            lea esi, [eax*8]
            lea edx, [eax*8]
            sub esi, eax
            shl esi, 2
            xor ecx, ecx
            mov cl, byte ptr [esi + gTimers+0x8]
            jmp L0049ffcc
    L0049ffb0:
            mov eax, dword ptr [gTimers_max_index]
            xor ecx, ecx
            mov esi, eax
            mov edx, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            shl edx, 3
            mov cl, byte ptr [esi + gTimers+0x8]
    L0049ffcc:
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
            mov edx, ebx
            inc edi
            mov ecx, ebp
            mov dword ptr [gTimers+0x108], eax
            mov dword ptr [gTimers_stack_size], edi
            call PDNetGetNextMessage
            mov edi, eax
            mov eax, dword ptr [gTimers+0x104]
            and eax, 0xff
            lea esi, [eax*4 + gTimers+0x100]
            call PDGetMicroseconds
            mov edx, dword ptr [gTimers+0x108]
            mov ecx, dword ptr [esi]
            sub eax, edx
            add ecx, eax
            mov eax, dword ptr [gTimers_stack_size]
            cmp eax, 1
            mov dword ptr [esi], ecx
            jle L004a004e
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_stack_size]
            mov ecx, dword ptr [ecx*4 + gMatchData_006b75dc]
            jmp L004a0059
    L004a004e:
            call PDGetMicroseconds
            mov ecx, dword ptr [gTimers_max_index]
    L004a0059:
            mov edx, ecx
            shl edx, 3
            sub edx, ecx
            mov dword ptr [edx*4 + gTimers+0xc], eax
            mov eax, dword ptr [gTimers_stack_size]
            dec eax
            mov dword ptr [gTimers_stack_size], eax
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
