/* Original assembly of ReceiveMineUpdate. powerups.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004dd210
void C2_NAKED C2_HOOK_FASTCALL ReceiveMineUpdate(tNet_message_chunk_mine_explode* pChunk) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor eax, eax
            push edi
            mov al, byte ptr [esi + 2]
            xor ebx, ebx
            mov ecx, eax
            mov bl, byte ptr [esi + 5]
            shl ecx, 3
            sub ecx, eax
            lea edi, [ecx*8 + gShit_mines]
            xor ecx, ecx
            mov cl, byte ptr [esi + 4]
            mov eax, ecx
            shl eax, 3
            sub eax, ecx
            test ebx, ebx
            lea edx, [eax + eax*2]
            lea eax, [ecx + edx*2]
            mov ecx, dword ptr [gPowerup_array]
            lea ebp, [ecx + eax*4]
            jl L004dd268
            cmp ebx, dword ptr [gNumber_of_net_players]
            jge L004dd268
            lea eax, [ebx + ebx*2]
            lea edx, [eax + eax*8]
            shl edx, 1
            sub edx, ebx
            mov ecx, dword ptr [edx*4 + gNet_players+0xc8]
            jmp L004dd26e
    L004dd268:
            mov ecx, dword ptr [gNet_players+0xc8]
    L004dd26e:
            cmp dword ptr [esi + 8], -1
            jne L004dd2b8
            mov al, byte ptr [edi + 0x35]
            mov dl, byte ptr [esi + 3]
            cmp al, dl
            je L004dd290
            mov eax, dword ptr [edi]
            test al, 2
            jne L004dd3dc
            test al, 1
            je L004dd3dc
    L004dd290:
            test byte ptr [edi], 1
            jne L004dd29f
            push ecx
            mov edx, ebp
            mov ecx, edi
            call ConfigureShitMine
    L004dd29f:
            mov edx, dword ptr [edi + 8]
            push 2
            lea ecx, [esi + 0xc]
            call SelectCrushNetwork
            mov ecx, edi
            call MineExplode
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L004dd2b8:
            mov eax, dword ptr [edi]
            and eax, 1
            je L004dd2cb
            mov dl, byte ptr [edi + 0x35]
            cmp dl, byte ptr [esi + 3]
            je L004dd38d
    L004dd2cb:
            test eax, eax
            jne L004dd2d9
            push ecx
            mov edx, ebp
            mov ecx, edi
            call ConfigureShitMine
    L004dd2d9:
            test ebx, ebx
            jl L004dd2f1
            cmp ebx, dword ptr [gNumber_of_net_players]
            jge L004dd2f1
            mov edx, dword ptr [edi + 0x30]
            mov ecx, edi
            call InitializeMineMotion
            jmp L004dd329
    L004dd2f1:
            mov eax, dword ptr [edi + 8]
            push 0x447a0000
            push 0x447a0000
            add eax, 0x8c
            push 0x447a0000
            push eax
            call BrMatrix34Translate
            mov eax, dword ptr [edi + 8]
            add esp, 0x10
            mov edx, dword ptr [eax]
            lea ecx, [eax + 0x8c]
            add edx, 0x2c
            push ecx
            push edx
            call BrMatrix34Copy
            add esp, 8
    L004dd329:
            mov al, byte ptr [edi]
            push 0x10000
            push 0x10000
            push 0xff
            test al, 0x40
            push 1
            push offset gZero_v__car
            je L004dd355
            mov eax, dword ptr [edi + 8]
            mov edx, 0x151d
            mov ecx, dword ptr [eax]
            add ecx, 0x50
            push ecx
            jmp L004dd363
    L004dd355:
            mov edx, dword ptr [edi + 8]
            mov eax, dword ptr [edx]
            mov edx, 0x151c
            add eax, 0x50
            push eax
    L004dd363:
            mov ecx, dword ptr [gXXX_outlet]
            call DRS3StartSound3D
            mov eax, dword ptr [edi + 0x30]
            test eax, eax
            je L004dd387
            cmp dword ptr [eax + 0xc], 8
            jne L004dd387
            xor edx, edx
            mov ecx, offset gMatchString_0065ec6c
            call PlayExclusiveFFBEffect
    L004dd387:
            mov cl, byte ptr [esi + 3]
            mov byte ptr [edi + 0x35], cl
    L004dd38d:
            mov edx, dword ptr [edi + 8]
            mov eax, dword ptr [esi + 8]
            mov dword ptr [edx + 0x268], eax
            mov ecx, dword ptr [edi + 8]
            mov dl, byte ptr [esi + 1]
            mov byte ptr [ecx + 0x261], dl
            mov eax, dword ptr [edi + 8]
            mov byte ptr [eax + 0xec], 0
            xor eax, eax
            mov al, byte ptr [esi]
            add eax, -0xc
            cmp eax, 0x48
            jbe L004dd3c0
            mov eax, 0x48
    L004dd3c0:
            mov edi, dword ptr [edi + 8]
            mov ecx, eax
            mov edx, ecx
            add esi, 0xc
            add edi, 0x294
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L004dd3dc:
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
