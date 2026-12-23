/* Original assembly of ResendGuaranteedMessages. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004a6080
void C2_NAKED C2_HOOK_FASTCALL ResendGuaranteedMessages(void) {
    __asm {
            sub esp, 0x44
            mov dword ptr [esp + 0xc], 0
            call PDGetTotalTime
            mov ecx, dword ptr [gNext_guarantee]
            mov dword ptr [esp + 0x2c], eax
            xor eax, eax
            test ecx, ecx
            mov dword ptr [esp + 0x30], eax
            jle L004a6497
            push edi
            push esi
            push ebp
            mov ebp, offset gGuarantee_list+0x10
            push ebx
            mov ebx, offset gGuarantee_list
            mov dword ptr [esp + 0x38], 0x68d9c4
            mov dword ptr [esp + 0x14], 0x68d998
            mov dword ptr [esp + 0x34], 0x68d99c
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x2c], 0x68d9b4
            mov dword ptr [esp + 0x28], 0x68d9c0
            mov dword ptr [esp + 0x24], 0x68d9a4
            mov dword ptr [esp + 0x20], 0x68d9bc
            mov dword ptr [esp + 0x10], 0x68d994
            mov dword ptr [esp + 0x18], 0x68d9b8
    L004a6102:
            cmp eax, dword ptr [esp + 0x1c]
            je L004a6118
            mov eax, dword ptr [esp + 0x38]
            mov ecx, 0xd
            mov edi, ebx
            lea esi, [eax - 0x34]
            rep movsd
    L004a6118:
            cmp dword ptr [ebp], 0
            jne L004a642c
            mov ecx, dword ptr [ebx]
            cmp word ptr [ecx + 0x14], 0xff
            je L004a6136
            mov ecx, offset gMatchFloat_0065a378
            call PDFatalError
    L004a6136:
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [edx]
            test eax, eax
            je L004a6153
            mov esi, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x3c]
            mov edx, dword ptr [ebx]
            sub ecx, dword ptr [esi]
            call eax
            or dword ptr [ebp], eax
            jmp L004a616b
    L004a6153:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x3c]
            sub eax, dword ptr [ecx]
            cmp eax, 0x2710
            jbe L004a616b
            mov dword ptr [ebp], 1
    L004a616b:
            cmp dword ptr [ebp], 0
            jne L004a642c
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x3c]
            cmp edx, dword ptr [eax]
            jbe L004a63c4
            mov eax, dword ptr [ebx]
            mov edx, dword ptr [esp + 0x20]
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x18]
            mov dx, word ptr [edx]
            mov word ptr [ecx + eax + 0x1a], dx
            mov eax, dword ptr [esp + 0x28]
            mov eax, dword ptr [eax]
            cmp eax, 1
            jne L004a61ba
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [ebx]
            push ecx
            mov ecx, dword ptr [gCurrent_net_game]
            call PDNetSendMessageToAddress
            jmp L004a639b
    L004a61ba:
            test eax, eax
            jne L004a6391
            mov ecx, dword ptr [gNumber_of_net_players]
            mov ebp, offset gNet_players
            test ecx, ecx
            jle L004a61e7
            mov edx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [edx]
    L004a61d7:
            cmp dword ptr [ebp + 0x24], edx
            je L004a61e7
            inc eax
            add ebp, 0xd4
            cmp eax, ecx
            jl L004a61d7
    L004a61e7:
            cmp eax, ecx
            jne L004a6262
            mov esi, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x30]
            mov ecx, 0x34
            inc esi
            add edx, ecx
            mov edi, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x1c], esi
            mov esi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [esp + 0x28]
            add ebp, ecx
            add esi, ecx
            add edx, ecx
            mov dword ptr [esp + 0x10], ebp
            mov ebp, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x24], esi
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x28], edx
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [eax], 1
            add ebp, ecx
            add edi, ecx
            add eax, ecx
            add esi, ecx
            add edx, ecx
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x34], esi
            mov dword ptr [esp + 0x14], edx
            add ebx, ecx
            mov ebp, eax
            jmp L004a6472
    L004a6262:
            mov eax, dword ptr [ebx]
            xor edi, edi
            add eax, 0x18
            mov esi, 2
    L004a626e:
            xor ecx, ecx
            mov cl, byte ptr [eax]
            add edi, ecx
            add eax, ecx
            dec esi
            jne L004a626e
            mov eax, dword ptr [gThis_net_player_index]
            mov dword ptr [esp + 0x48], edi
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            cmp ebp, edx
            jne L004a62a1
            mov ecx, 0x65a148
            call PDFatalError
    L004a62a1:
            mov esi, dword ptr [ebp + 0xcc]
            test esi, esi
            je L004a6334
            xor eax, eax
            mov ax, word ptr [esi + 0x16]
            add eax, edi
            cmp eax, 0x200
            jle L004a6330
            mov eax, dword ptr [gNet_mode]
            mov ecx, dword ptr [gCurrent_net_game]
            mov edi, dword ptr [ebp + 0x24]
            mov dword ptr [esp + 0x44], ecx
            test eax, eax
            je L004a6324
            mov edx, dword ptr [gLocal_net_ID]
            mov dword ptr [esi + 8], edx
            call PDGetTotalTime
            mov dword ptr [esi + 0x10], eax
            mov edx, dword ptr [gNumber_of_net_players]
            xor eax, eax
            test edx, edx
            jle L004a6324
            mov ecx, offset gNet_players+0x24
    L004a62f6:
            cmp dword ptr [ecx], edi
            je L004a6307
            inc eax
            add ecx, 0xd4
            cmp eax, edx
            jl L004a62f6
            jmp L004a6324
    L004a6307:
            lea ecx, [eax + eax*2]
            lea ecx, [ecx + ecx*8]
            shl ecx, 1
            sub ecx, eax
            lea edx, [ecx*4 + gNet_players]
            mov ecx, dword ptr [esp + 0x44]
            push edx
            mov edx, esi
            call PDNetSendMessageToAddress
    L004a6324:
            mov dword ptr [ebp + 0xcc], 0
            xor esi, esi
    L004a6330:
            test esi, esi
            jne L004a6352
    L004a6334:
            mov ecx, 0x200
            call NetAllocateMessage
            mov esi, eax
            mov dword ptr [ebp + 0xcc], eax
            mov word ptr [esi + 0x16], 0x18
            mov word ptr [esi + 0x14], 0
    L004a6352:
            mov ax, word ptr [esi + 0x16]
            mov ecx, dword ptr [esp + 0x48]
            mov edi, eax
            add eax, ecx
            and edi, 0xffff
            mov word ptr [esi + 0x16], ax
            add edi, esi
            inc word ptr [esi + 0x14]
            mov eax, dword ptr [ebp + 0xcc]
            mov edx, ecx
            shr ecx, 2
            inc word ptr [eax + 0x14]
            mov esi, dword ptr [ebx]
            add esi, 0x18
            mov ebp, dword ptr [esp + 0x30]
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            jmp L004a639b
    L004a6391:
            mov ecx, offset gMatchData_0065a35c
            call PDFatalError
    L004a639b:
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x50], 0
            mov eax, dword ptr [esi]
            mov dword ptr [esp + 0x4c], eax
            fild qword ptr [esp + 0x4c]
            fmul qword ptr [gMatchDouble_0058a428]
            call _ftol
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esi], eax
            add dword ptr [ecx], eax
    L004a63c4:
            mov esi, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            mov eax, 0x34
            inc esi
            add edx, eax
            mov edi, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x1c], esi
            mov esi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], edx
            mov edx, dword ptr [esp + 0x28]
            add ecx, eax
            add esi, eax
            add edx, eax
            mov dword ptr [esp + 0x10], ecx
            mov ecx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x24], esi
            mov esi, dword ptr [esp + 0x34]
            mov dword ptr [esp + 0x28], edx
            mov edx, dword ptr [esp + 0x14]
            add edi, eax
            add ecx, eax
            add ebp, eax
            add esi, eax
            add edx, eax
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x2c], ecx
            mov dword ptr [esp + 0x30], ebp
            mov dword ptr [esp + 0x34], esi
            mov dword ptr [esp + 0x14], edx
            add ebx, eax
            jmp L004a646d
    L004a642c:
            cmp dword ptr [esp + 0x18], 0x68d9ec
            jl L004a643f
            mov ecx, dword ptr [ebx]
            mov eax, dword ptr [ebx - 0x34]
            cmp ecx, eax
            je L004a646d
    L004a643f:
            mov edx, dword ptr [esp + 0x40]
            mov eax, dword ptr [gNext_guarantee]
            inc edx
            cmp edx, eax
            jge L004a6457
            mov ecx, dword ptr [esp + 0x38]
            mov eax, dword ptr [ebx]
            cmp eax, dword ptr [ecx]
            je L004a646d
    L004a6457:
            mov edx, dword ptr [ebx]
            mov word ptr [edx + 0x14], 0
            mov eax, dword ptr [ebx]
            cmp word ptr [eax + 0x14], 0xff
            je L004a646d
            mov byte ptr [eax + 0x19], 0xff
    L004a646d:
            mov ecx, 0x34
    L004a6472:
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x40]
            add edx, ecx
            mov ecx, dword ptr [gNext_guarantee]
            inc eax
            mov dword ptr [esp + 0x38], edx
            cmp eax, ecx
            mov dword ptr [esp + 0x40], eax
            jl L004a6102
            pop ebx
            pop ebp
            pop esi
            pop edi
    L004a6497:
            mov eax, dword ptr [esp + 0xc]
            mov dword ptr [gNext_guarantee], eax
            add esp, 0x44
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
            nop
    }
}
