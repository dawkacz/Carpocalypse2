/* Original assembly of PDNetInitialise. win32net.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00519560
int C2_NAKED C2_HOOK_FASTCALL PDNetInitialise(void) {
    __asm {
            sub esp, 0x58
            push ebx
            push ebp
            push esi
            push edi
            push offset gMatchFloat_00661b60
            mov dword ptr [esp + 0x20], 0xe
            mov byte ptr [esp + 0x17], 0
            call dr_dprintf
            mov ecx, dword ptr [gPathNetworkIniValid]
            _emit 0x8b
        _emit 0x2d
        _emit 0x54
        _emit 0x90
        _emit 0x58
        _emit 0x00
            add esp, 4
            mov ax, 0xfe2f
            or ebx, 0xffffffff
            mov word ptr [gIpx_sock_addr], ax
            test ecx, ecx
            je L00519616
            push offset gPathNetworkIni
            lea eax, [esp + 0x2c]
            push 0x20
            lea ecx, [esp + 0x1b]
            push eax
            push ecx
            push offset gMatchString_00661b54
            push offset gMatchString_00661b4c
            call ebp
            test eax, eax
            je L00519610
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x28]
            push edx
            push offset gMatchData_00661b48
            push eax
            call sscanf
            add esp, 0xc
            test eax, eax
            je L00519610
            cmp eax, ebx
            je L00519610
            mov ecx, dword ptr [esp + 0x14]
            push ecx
            push offset gMatchFloat_00661b30
            call dr_dprintf
            mov eax, dword ptr [esp + 0x1c]
            xor ecx, ecx
            mov dl, al
            mov cl, ah
            and edx, 0xff
            add esp, 8
            shl edx, 8
            add edx, ecx
            mov ax, dx
            mov word ptr [gIpx_sock_addr], ax
            jmp L00519616
    L00519610:
            mov ax, word ptr [gIpx_sock_addr]
    L00519616:
            xor edx, edx
            xor ecx, ecx
            mov dword ptr [gLocal_address], edx
            mov dword ptr [gListen_address], ecx
            mov dword ptr [gLocal_address+0x4], edx
            mov dword ptr [gListen_address+0x4], ecx
            mov dword ptr [gLocal_address+0x8], edx
            mov dword ptr [gListen_address+0x8], ecx
            mov dword ptr [gLocal_address+0xc], edx
            mov dword ptr [gBroadcast_address], edx
            mov dword ptr [gBroadcast_address+0x4], edx
            mov esi, 6
            mov dword ptr [gBroadcast_address+0x8], edx
            push offset gWSA_data
            mov dword ptr [gListen_address+0xc], ecx
            mov dword ptr [gBroadcast_address+0xc], edx
            push 0x101
            mov dword ptr [gPtr_local_address], 0x6ac310
            mov dword ptr [gPtr_listen_address], 0x6ac118
            mov dword ptr [gPtr_broadcast_address], 0x6ac300
            mov word ptr [gLocal_address], si
            mov word ptr [gListen_address], si
            mov word ptr [gBroadcast_address], si
            mov word ptr [gLocal_address+0xc], ax
            mov word ptr [gListen_address+0xc], ax
            mov word ptr [gBroadcast_address+0xc], ax
            mov byte ptr [gBroadcast_address+0x6], bl
            mov byte ptr [gBroadcast_address+0x7], bl
            mov byte ptr [gBroadcast_address+0x8], bl
            mov byte ptr [gBroadcast_address+0x9], bl
            mov byte ptr [gBroadcast_address+0xa], bl
            mov byte ptr [gBroadcast_address+0xb], bl
            _emit 0xe8
        _emit 0xdf
        _emit 0x47
        _emit 0x00
        _emit 0x00
            cmp eax, ebx
            jne L005196fa
            push offset gMatchFloat_00661b08
            call dr_dprintf
            add esp, 4
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret
    L005196fa:
            push 0x3e8
            push 2
            push esi
            call socket
            cmp eax, ebx
            mov dword ptr [gSocket], eax
            jne L00519732
            call WSAGetLastError
            push eax
            push offset gMatchFloat_00661ac8
            call dr_dprintf
            add esp, 8
            call WSACleanup
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret
    L00519732:
            push 4
            push offset gMatchData_006619b4
            push 0x20
            push 0xffff
            push eax
            call setsockopt
            mov ecx, dword ptr [gSocket]
            lea eax, [esp + 0x20]
            push 8
            push eax
            push 0x80
            mov edi, 1
            push 0xffff
            push ecx
            mov dword ptr [esp + 0x34], edi
            mov dword ptr [esp + 0x38], 0
            call setsockopt
            mov edx, dword ptr [gSocket]
            push offset gMatchData_006619b4
            push 0x8004667e
            push edx
            call ioctlsocket
            cmp eax, ebx
            jne L005197bb
            call WSAGetLastError
            push eax
            push offset gMatchFloat_00661a9c
            call dr_dprintf
            mov eax, dword ptr [gSocket]
            add esp, 8
            push eax
            call closesocket
            call WSACleanup
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret
    L005197bb:
            mov ecx, dword ptr [gSocket]
            push 0xe
            push offset gLocal_address
            push ecx
            call bind
            cmp eax, ebx
            jne L00519800
            call WSAGetLastError
            push eax
            push offset gMatchFloat_00661a74
            call dr_dprintf
            mov edx, dword ptr [gSocket]
            add esp, 8
            push edx
            call closesocket
            call WSACleanup
            mov eax, ebx
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x58
            ret
    L00519800:
            mov ecx, dword ptr [gSocket]
            lea eax, [esp + 0x1c]
            push eax
            push offset gLocal_address
            push ecx
            _emit 0xe8
        _emit 0x78
        _emit 0x46
        _emit 0x00
        _emit 0x00
            mov eax, dword ptr [gPtr_local_address]
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + 0xd]
            mov cl, byte ptr [eax + 0xc]
            and edx, 0xff
            push edx
            push ecx
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + 0xb]
            mov cl, byte ptr [eax + 0xa]
            push edx
            push ecx
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + 9]
            mov cl, byte ptr [eax + 8]
            push edx
            push ecx
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + 7]
            mov cl, byte ptr [eax + 6]
            push edx
            push ecx
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + 5]
            mov cl, byte ptr [eax + 4]
            push edx
            push ecx
            xor edx, edx
            xor ecx, ecx
            mov dl, byte ptr [eax + 3]
            mov cl, byte ptr [eax + 2]
            push edx
            push ecx
            push offset gMatchFloat_00661a34
            push offset gLocal_address_text
            call sprintf
            mov eax, dword ptr [gPtr_local_address]
            mov ecx, dword ptr [gPathNetworkIniValid]
            add esp, 0x38
            mov edx, dword ptr [eax + 2]
            mov dword ptr [gNumber_of_networks], edi
            test ecx, ecx
            mov dword ptr [gIpx_network_numbers], edx
            je L005199a1
    L0051989d:
            push edi
            push offset gMatchString_00661b4c
            lea eax, [esp + 0x50]
            push offset gMatchString_00661a2c
            push eax
            call sprintf
            add esp, 0x10
            lea ecx, [esp + 0x28]
            lea edx, [esp + 0x13]
            lea eax, [esp + 0x48]
            push offset gPathNetworkIni
            push 0x20
            push ecx
            push edx
            push eax
            push offset gMatchString_00661b4c
            call ebp
            test eax, eax
            je L0051997a
            lea ecx, [esp + 0x18]
            lea edx, [esp + 0x28]
            push ecx
            push offset gMatchData_00661b48
            push edx
            call sscanf
            add esp, 0xc
            test eax, eax
            je L0051997a
            cmp eax, ebx
            je L0051997a
            mov eax, dword ptr [esp + 0x18]
            push eax
            push offset gMatchFloat_00661a04
            call dr_dprintf
            mov ecx, dword ptr [esp + 0x20]
            mov eax, dword ptr [gNumber_of_networks]
            mov edx, ecx
            mov esi, dword ptr [gPtr_local_address]
            shr edx, 0x18
            mov byte ptr [eax*4 + gIpx_network_numbers], dl
            mov edx, ecx
            shr edx, 0x10
            mov byte ptr [eax*4 + gIpx_network_numbers+0x1], dl
            mov edx, ecx
            shr edx, 8
            mov byte ptr [eax*4 + gIpx_network_numbers+0x2], dl
            mov byte ptr [eax*4 + gIpx_network_numbers+0x3], cl
            mov dl, byte ptr [eax*4 + gIpx_network_numbers]
            add esp, 8
            cmp dl, byte ptr [esi + 2]
            jne L00519972
            mov dl, byte ptr [eax*4 + gIpx_network_numbers+0x1]
            cmp dl, byte ptr [esi + 3]
            jne L00519972
            mov dl, byte ptr [eax*4 + gIpx_network_numbers+0x2]
            cmp dl, byte ptr [esi + 4]
            jne L00519972
            cmp cl, byte ptr [esi + 5]
            je L0051997f
    L00519972:
            inc eax
            mov dword ptr [gNumber_of_networks], eax
            jmp L0051997f
    L0051997a:
            mov eax, dword ptr [gNumber_of_networks]
    L0051997f:
            inc edi
            cmp edi, 0xf
            jle L0051989d
            push eax
            push offset gMatchFloat_006619f0
            call dr_dprintf
            mov eax, dword ptr [gPtr_local_address]
            add esp, 8
            mov edi, 1
    L005199a1:
            mov ecx, dword ptr [eax]
            push offset gLocal_address_text
            mov dword ptr [gLocal_address_2], ecx
            mov edx, dword ptr [eax + 4]
            mov dword ptr [gLocal_address_2+0x4], edx
            mov ecx, dword ptr [eax + 8]
            mov dword ptr [gLocal_address_2+0x8], ecx
            mov dx, word ptr [eax + 0xc]
            push offset gMatchFloat_006619c8
            mov word ptr [gLocal_address_2+0xc], dx
            call dr_dprintf
            add esp, 8
            mov dword ptr [gMsg_header_strlen], 7
            push offset gMatchString_006619b8
            push offset gLocal_address_text
            call strstr
            add esp, 8
            test eax, eax
            je L005199fe
            mov dword ptr [gSpecial_server], edi
    L005199fe:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x58
            ret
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
