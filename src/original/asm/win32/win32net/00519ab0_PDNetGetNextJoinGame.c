/* Original assembly of PDNetGetNextJoinGame. win32net.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00519ab0
int C2_NAKED C2_HOOK_FASTCALL PDNetGetNextJoinGame(tNet_game_details* pGame, int pIndex) {
    __asm {
            sub esp, 0x12c
            push ebx
            push ebp
            push esi
            mov esi, edx
            push edi
            push esi
            mov dword ptr [esp + 0x18], ecx
            push offset gMatchFloat_00661e50
            mov dword ptr [esp + 0x20], esi
            call dr_dprintf
            add esp, 8
            test esi, esi
            jne L00519ca6
            mov esi, dword ptr [gNumber_of_hosts]
    L00519ae0:
            xor eax, eax
            xor ebx, ebx
            test esi, esi
            mov dword ptr [esp + 0x10], eax
            jle L00519b5b
            xor ebp, ebp
    L00519aee:
            call PDGetTotalTime
            mov ecx, dword ptr [gJoinable_games]
            mov edx, dword ptr [ecx + ebp + 0x10]
            add edx, 0x2710
            cmp eax, edx
            jbe L00519b49
            mov esi, dword ptr [gNumber_of_hosts]
            mov dword ptr [esp + 0x10], 1
            mov edx, ebx
            lea eax, [esi - 1]
            cmp ebx, eax
            jge L00519b4f
            mov eax, ebp
            jmp L00519b28
    L00519b22:
            mov ecx, dword ptr [gJoinable_games]
    L00519b28:
            lea esi, [ecx + eax + 0x14]
            lea edi, [ecx + eax]
            mov ecx, 5
            inc edx
            rep movsd
            mov esi, dword ptr [gNumber_of_hosts]
            add eax, 0x14
            lea ecx, [esi - 1]
            cmp edx, ecx
            jl L00519b22
            jmp L00519b4f
    L00519b49:
            mov esi, dword ptr [gNumber_of_hosts]
    L00519b4f:
            inc ebx
            add ebp, 0x14
            cmp ebx, esi
            jl L00519aee
            mov eax, dword ptr [esp + 0x10]
    L00519b5b:
            test eax, eax
            je L00519b6e
            dec esi
            test eax, eax
            mov dword ptr [gNumber_of_hosts], esi
            jne L00519ae0
    L00519b6e:
            call PDGetTotalTime
            cmp eax, dword ptr [gMatchData_006ac580]
            jbe L00519ca6
            call PDGetTotalTime
            add eax, 0xbb8
            push 1
            push offset gMatchString_00661e48
            push offset gMatchString_00661e3c
            push offset gSend_buffer
            mov dword ptr [gMatchData_006ac580], eax
            call sprintf
            mov eax, dword ptr [gNumber_of_networks]
            add esp, 0x10
            xor ebp, ebp
            xor ebx, ebx
            test eax, eax
            jle L00519c95
            mov esi, offset gIpx_network_numbers
    L00519bbd:
            mov eax, dword ptr [gPtr_broadcast_address]
            mov edx, dword ptr [esi]
            xor ecx, ecx
            mov dword ptr [eax + 2], edx
            mov eax, dword ptr [gPtr_broadcast_address]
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
            add esp, 0x38
            lea ecx, [esp + 0x1c]
            push ecx
            push offset gMatchFloat_00661e1c
            call dr_dprintf
            mov edi, offset gSend_buffer
            or ecx, 0xffffffff
            xor eax, eax
            add esp, 8
            repne scasb
            mov edx, dword ptr [gSocket]
            push 0xe
            push offset gBroadcast_address
            push 0
            not ecx
            push ecx
            push offset gSend_buffer
            push edx
            call sendto
            cmp eax, -1
            jne L00519c84
            call WSAGetLastError
            push eax
            push offset gMatchFloat_00661de0
            call dr_dprintf
            add esp, 8
            mov ebp, 1
    L00519c84:
            mov eax, dword ptr [gNumber_of_networks]
            inc ebx
            add esi, 4
            cmp ebx, eax
            jl L00519bbd
    L00519c95:
            test ebp, ebp
            je L00519ca6
            push offset gMatchFloat_00661dac
            call dr_dprintf
            add esp, 4
    L00519ca6:
            mov ecx, dword ptr [gSocket]
            lea eax, [esp + 0x10]
            push eax
            push offset gListen_address
            push 0
            push 0x200
            push offset gReceive_buffer
            push ecx
            mov dword ptr [esp + 0x28], 0xe
            _emit 0xe8
        _emit 0xf4
        _emit 0x41
        _emit 0x00
        _emit 0x00
            xor edx, edx
            cmp eax, -1
            setne dl
            mov eax, edx
            test eax, eax
            je L00519f83
    L00519ce2:
            jle L00519f50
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
            add esp, 0x38
            lea ecx, [esp + 0x1c]
            push ecx
            push offset gReceive_buffer
            push offset gMatchFloat_00661d74
            call dr_dprintf
            mov eax, dword ptr [gPtr_local_address]
            mov ecx, dword ptr [gPtr_listen_address]
            add esp, 0xc
            mov edx, dword ptr [eax + 6]
            mov esi, dword ptr [ecx + 6]
            cmp edx, esi
            jne L00519d8d
            mov ax, word ptr [eax + 0xa]
            cmp ax, word ptr [ecx + 0xa]
            jne L00519d8d
            push offset gMatchFloat_00661d44
            jmp L00519f48
    L00519d8d:
            mov ecx, dword ptr [gMsg_header_strlen]
            xor esi, esi
            push ecx
            push offset gMatchString_00661e48
            push offset gReceive_buffer+0x4
            call strncmp
            add esp, 0xc
            test eax, eax
            jne L00519e04
            _emit 0x83
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
        _emit 0x01
            jle L00519dcf
            mov edx, dword ptr [gMsg_header_strlen]
            push 4
            movsx eax, byte ptr [edx + gReceive_buffer+0x4]
            push eax
            call _isctype
            add esp, 8
            jmp L00519de7
    L00519dcf:
            mov ecx, dword ptr [gMsg_header_strlen]
            _emit 0xa1
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            movsx edx, byte ptr [ecx + gReceive_buffer+0x4]
            mov al, byte ptr [eax + edx*2]
            and eax, 4
    L00519de7:
            test eax, eax
            je L00519dfb
            mov ecx, dword ptr [gMsg_header_strlen]
            movsx esi, byte ptr [ecx + gReceive_buffer+0x4]
            sub esi, 0x30
    L00519dfb:
            test esi, esi
            je L00519e04
            cmp esi, 3
            jl L00519e09
    L00519e04:
            mov esi, 0x3e7
    L00519e09:
            cmp esi, 2
            jne L00519f43
            push offset gMatchFloat_00661d28
            call dr_dprintf
            mov ecx, dword ptr [gNumber_of_hosts]
            add esp, 4
            xor ebx, ebx
            xor esi, esi
            test ecx, ecx
            jle L00519e5b
            mov edx, dword ptr [gPtr_listen_address]
            mov eax, dword ptr [gJoinable_games]
            add eax, 0xa
            mov edi, dword ptr [edx + 6]
    L00519e3e:
            cmp dword ptr [eax - 4], edi
            jne L00519e4c
            mov bp, word ptr [eax]
            cmp bp, word ptr [edx + 0xa]
            je L00519e56
    L00519e4c:
            inc esi
            add eax, 0x14
            cmp esi, ecx
            jge L00519e5b
            jmp L00519e3e
    L00519e56:
            mov ebx, 1
    L00519e5b:
            test ebx, ebx
            je L00519e80
            push offset gMatchData_00661d08
            call dr_dprintf
            add esp, 4
            call PDGetTotalTime
            mov edx, dword ptr [gJoinable_games]
            lea ecx, [esi + esi*4]
            mov dword ptr [edx + ecx*4 + 0x10], eax
            jmp L00519eed
    L00519e80:
            push ecx
            push offset gMatchFloat_00661ce4
            call dr_dprintf
            mov eax, dword ptr [gNumber_of_hosts]
            mov ecx, dword ptr [gJoinable_games]
            add esp, 8
            lea eax, [eax + eax*4]
            lea edx, [ecx + eax*4]
            mov eax, dword ptr [gPtr_listen_address]
            mov ecx, dword ptr [eax]
            mov dword ptr [edx], ecx
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [edx + 4], ecx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [edx + 8], ecx
            mov ax, word ptr [eax + 0xc]
            mov word ptr [edx + 0xc], ax
            call PDGetTotalTime
            mov ecx, dword ptr [gNumber_of_hosts]
            mov edx, dword ptr [gJoinable_games]
            lea ecx, [ecx + ecx*4]
            mov dword ptr [edx + ecx*4 + 0x10], eax
            mov eax, dword ptr [gNumber_of_hosts]
            inc eax
            push eax
            push offset gMatchFloat_00661cc0
            mov dword ptr [gNumber_of_hosts], eax
            call dr_dprintf
            add esp, 8
    L00519eed:
            mov eax, dword ptr [gNumber_of_hosts]
            test eax, eax
            je L00519f50
            push offset gMatchData_00661ca0
            call dr_dprintf
            mov eax, dword ptr [gNumber_of_hosts]
            add esp, 4
            xor esi, esi
            test eax, eax
            jle L00519f50
            xor edi, edi
    L00519f10:
            mov eax, dword ptr [gJoinable_games]
            lea ecx, [esp + 0x3c]
            lea edx, [eax + edi]
            call NetNowIPXLocalTarget2String
            lea ecx, [esp + 0x3c]
            push ecx
            push esi
            push offset gMatchFloat_00661c8c
            call dr_dprintf
            mov eax, dword ptr [gNumber_of_hosts]
            add esp, 0xc
            inc esi
            add edi, 0x14
            cmp esi, eax
            jl L00519f10
            jmp L00519f50
    L00519f43:
            push offset gMatchFloat_00661c50
    L00519f48:
            call dr_dprintf
            add esp, 4
    L00519f50:
            mov eax, dword ptr [gSocket]
            lea edx, [esp + 0x10]
            push edx
            push offset gListen_address
            push 0
            push 0x200
            push offset gReceive_buffer
            push eax
            _emit 0xe8
        _emit 0x53
        _emit 0x3f
        _emit 0x00
        _emit 0x00
            xor ecx, ecx
            cmp eax, -1
            setne cl
            mov eax, ecx
            test eax, eax
            jne L00519ce2
    L00519f83:
            call WSAGetLastError
            xor edx, edx
            cmp eax, 0x2733
            setne dl
            mov eax, edx
            test eax, eax
            je L00519fa6
            push eax
            push offset gMatchFloat_00661c0c
            call dr_dprintf
            add esp, 8
    L00519fa6:
            mov esi, dword ptr [esp + 0x18]
            mov eax, dword ptr [gNumber_of_hosts]
            cmp esi, eax
            jge L00519ff8
            push offset gMatchFloat_00661be4
            call dr_dprintf
            mov ecx, dword ptr [gJoinable_games]
            lea eax, [esi + esi*4]
            add esp, 4
            lea edx, [ecx + eax*4]
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [edx]
            mov dword ptr [eax], ecx
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [eax + 4], ecx
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [eax + 8], ecx
            mov dx, word ptr [edx + 0xc]
            mov word ptr [eax + 0xc], dx
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x12c
            ret
    L00519ff8:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x12c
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
            nop
            nop
    }
}
