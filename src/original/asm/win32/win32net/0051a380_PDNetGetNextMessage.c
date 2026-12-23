/* Original assembly of PDNetGetNextMessage. win32net.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051a380
C2_NAKED tNet_message* C2_HOOK_FASTCALL PDNetGetNextMessage(tNet_game_details* pDetails, void** pSender_address) {
    __asm {
            sub esp, 0x2c
            push ebx
            push ebp
            mov dword ptr [esp + 8], ecx
            push esi
            push edi
            mov dword ptr [esp + 0x18], edx
            mov ecx, 0x200
            mov dword ptr [esp + 0x14], 0xe
            call NetAllocateMessage
            mov ecx, dword ptr [gSocket]
            mov esi, eax
            lea eax, [esp + 0x14]
            push eax
            push offset gListen_address
            push 0
            push 0x200
            push esi
            push ecx
            _emit 0xe8
        _emit 0x03
        _emit 0x3b
        _emit 0x00
        _emit 0x00
            xor edx, edx
            cmp eax, -1
            setne dl
            mov ebp, edx
            test ebp, ebp
            je L0051a5a7
            jle L0051a5ac
            mov eax, dword ptr [gPtr_listen_address]
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 0xd]
            mov dl, byte ptr [eax + 0xc]
            and ecx, 0xff
            push ecx
            push edx
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 0xb]
            mov dl, byte ptr [eax + 0xa]
            push ecx
            push edx
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 9]
            mov dl, byte ptr [eax + 8]
            push ecx
            push edx
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 7]
            mov dl, byte ptr [eax + 6]
            push ecx
            push edx
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 5]
            mov dl, byte ptr [eax + 4]
            push ecx
            push edx
            xor ecx, ecx
            xor edx, edx
            mov cl, byte ptr [eax + 3]
            mov dl, byte ptr [eax + 2]
            push ecx
            push edx
            lea eax, [esp + 0x4c]
            push offset gMatchFloat_00661a34
            push eax
            call sprintf
            mov eax, dword ptr [gPtr_local_address]
            mov ecx, dword ptr [gPtr_listen_address]
            add esp, 0x38
            mov edx, dword ptr [eax + 6]
            mov edi, dword ptr [ecx + 6]
            cmp edx, edi
            jne L0051a461
            mov ax, word ptr [eax + 0xa]
            cmp ax, word ptr [ecx + 0xa]
            je L0051a5ac
    L0051a461:
            mov ecx, dword ptr [gMsg_header_strlen]
            lea edi, [esi + 4]
            push ecx
            push offset gMatchString_00661e48
            push edi
            xor ebx, ebx
            call strncmp
            add esp, 0xc
            test eax, eax
            jne L0051a4d0
            _emit 0x83
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
        _emit 0x01
            jle L0051a49f
            mov edx, dword ptr [gMsg_header_strlen]
            push 4
            movsx eax, byte ptr [edi + edx]
            push eax
            call _isctype
            add esp, 8
            jmp L0051a4b4
    L0051a49f:
            mov ecx, dword ptr [gMsg_header_strlen]
            _emit 0xa1
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            movsx edx, byte ptr [edi + ecx]
            mov al, byte ptr [eax + edx*2]
            and eax, 4
    L0051a4b4:
            test eax, eax
            je L0051a4c5
            mov ecx, dword ptr [gMsg_header_strlen]
            movsx ebx, byte ptr [edi + ecx]
            sub ebx, 0x30
    L0051a4c5:
            test ebx, ebx
            je L0051a4d0
            cmp ebx, 3
            mov eax, ebx
            jl L0051a4d5
    L0051a4d0:
            mov eax, 0x3e7
    L0051a4d5:
            dec eax
            je L0051a535
            dec eax
            je L0051a5ac
            xor eax, eax
            lea edx, [esp + 0x1c]
            mov al, byte ptr [esi + 0x19]
            push edx
            push eax
            push ebp
            push offset gMatchFloat_00662070
            call dr_dprintf
            mov ecx, dword ptr [gPtr_listen_address]
            add esp, 0x10
            mov edx, dword ptr [ecx]
            mov dword ptr [gLast_received_addr], edx
            mov eax, dword ptr [ecx + 4]
            mov dword ptr [gLast_received_addr+0x4], eax
            mov edx, dword ptr [ecx + 8]
            mov dword ptr [gLast_received_addr+0x8], edx
            mov ax, word ptr [ecx + 0xc]
            mov ecx, dword ptr [esp + 0x18]
            mov word ptr [gLast_received_addr+0xc], ax
            mov eax, esi
            mov dword ptr [ecx], 0x6ac348
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
            ret
    L0051a535:
            cmp dword ptr [gNet_mode], 2
            jne L0051a5ac
            lea edx, [esp + 0x1c]
            push edx
            push esi
            push offset gMatchFloat_0066202c
            call dr_dprintf
            add esp, 0xc
            push 2
            push offset gMatchString_00661e48
            push offset gMatchString_00661e3c
            push offset gSend_buffer
            call sprintf
            mov edi, offset gSend_buffer
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 0x10
            repne scasb
            mov eax, dword ptr [gSocket]
            push 0xe
            push offset gListen_address
            push 0
            not ecx
            push ecx
            push offset gSend_buffer
            push eax
            call sendto
            cmp eax, -1
            jne L0051a5ac
            push ebp
            push offset gMatchFloat_00661fec
            call dr_dprintf
            add esp, 8
            jmp L0051a5ac
    L0051a5a7:
            call WSAGetLastError
    L0051a5ac:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, esi
            mov word ptr [esi + 0x14], 0
            call NetDisposeMessage
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2c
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
