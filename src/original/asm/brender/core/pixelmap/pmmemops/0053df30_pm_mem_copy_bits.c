/* Original assembly of pm_mem_copy_bits. pmmemops.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0053df30
void C2_NAKED C2_HOOK_CDECL pm_mem_copy_bits(void* dest, br_uint_32 qual, br_uint_32 dest_stride, void* src, br_uint_32 s_stride, br_uint_32 start_bit, br_uint_32 end_bit, br_uint_32 height, br_uint_32 bpp, br_uint_32 colour) {
    __asm {
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push es
            mov edi, dword ptr [ebp + 8]
            mov esi, dword ptr [ebp + 0x14]
            mov edx, dword ptr [ebp + 0x1c]
            mov ecx, dword ptr [ebp + 0x20]
            mov eax, ecx
            shr ecx, 3
            and eax, 7
            mov dl, byte ptr [edx + g_startMasks]
            mov dh, byte ptr [eax + g_endMasks]
            mov ebx, dword ptr [ebp + 0x2c]
            mov eax, dword ptr [ebp + 0x28]
            push ds
            mov ds, word ptr [ebp + 0xc]
            test ecx, ecx
            jne L0053df85
            dec eax
            je L0053dfa8
            dec eax
            je L0053dff9
            dec eax
            je L0053e062
            dec eax
            je L0053e0e8
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053df85:
            dec eax
            je L0053e139
            dec eax
            je L0053e19d
            dec eax
            je L0053e219
            dec eax
            je L0053e2b6
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053dfa8:
            and dl, dh
            mov ecx, dword ptr [ebp + 0x24]
    L0053dfad:
            mov al, byte ptr ss:[esi]
            and al, dl
            add al, al
            jae L0053dfb8
            mov byte ptr [edi], bl
    L0053dfb8:
            add al, al
            jae L0053dfbf
            mov byte ptr [edi + 1], bl
    L0053dfbf:
            add al, al
            jae L0053dfc6
            mov byte ptr [edi + 2], bl
    L0053dfc6:
            add al, al
            jae L0053dfcd
            mov byte ptr [edi + 3], bl
    L0053dfcd:
            add al, al
            jae L0053dfd4
            mov byte ptr [edi + 4], bl
    L0053dfd4:
            add al, al
            jae L0053dfdb
            mov byte ptr [edi + 5], bl
    L0053dfdb:
            add al, al
            jae L0053dfe2
            mov byte ptr [edi + 6], bl
    L0053dfe2:
            add al, al
            jae L0053dfe9
            mov byte ptr [edi + 7], bl
    L0053dfe9:
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec ecx
            jne L0053dfad
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053dff9:
            and dl, dh
            mov ecx, dword ptr [ebp + 0x24]
    L0053dffe:
            mov al, byte ptr ss:[esi]
            and al, dl
            add al, al
            jae L0053e00c
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], bh
    L0053e00c:
            add al, al
            jae L0053e016
            mov byte ptr [edi + 2], bl
            mov byte ptr [edi + 3], bh
    L0053e016:
            add al, al
            jae L0053e020
            mov byte ptr [edi + 4], bl
            mov byte ptr [edi + 5], bh
    L0053e020:
            add al, al
            jae L0053e02a
            mov byte ptr [edi + 6], bl
            mov byte ptr [edi + 7], bh
    L0053e02a:
            add al, al
            jae L0053e034
            mov byte ptr [edi + 8], bl
            mov byte ptr [edi + 9], bh
    L0053e034:
            add al, al
            jae L0053e03e
            mov byte ptr [edi + 0xa], bl
            mov byte ptr [edi + 0xb], bh
    L0053e03e:
            add al, al
            jae L0053e048
            mov byte ptr [edi + 0xc], bl
            mov byte ptr [edi + 0xd], bh
    L0053e048:
            add al, al
            jae L0053e052
            mov byte ptr [edi + 0xe], bl
            mov byte ptr [edi + 0xf], bh
    L0053e052:
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec ecx
            jne L0053dffe
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e062:
            mov eax, ebx
            shr eax, 8
            and dl, dh
            mov ecx, dword ptr [ebp + 0x24]
    L0053e06c:
            mov al, byte ptr ss:[esi]
            and al, dl
            add al, al
            jae L0053e07d
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], bh
            mov byte ptr [edi + 2], ah
    L0053e07d:
            add al, al
            jae L0053e08a
            mov byte ptr [edi + 3], bl
            mov byte ptr [edi + 4], bh
            mov byte ptr [edi + 5], ah
    L0053e08a:
            add al, al
            jae L0053e097
            mov byte ptr [edi + 6], bl
            mov byte ptr [edi + 7], bh
            mov byte ptr [edi + 8], ah
    L0053e097:
            add al, al
            jae L0053e0a4
            mov byte ptr [edi + 9], bl
            mov byte ptr [edi + 0xa], bh
            mov byte ptr [edi + 0xb], ah
    L0053e0a4:
            add al, al
            jae L0053e0b1
            mov byte ptr [edi + 0xc], bl
            mov byte ptr [edi + 0xd], bh
            mov byte ptr [edi + 0xe], ah
    L0053e0b1:
            add al, al
            jae L0053e0be
            mov byte ptr [edi + 0xf], bl
            mov byte ptr [edi + 0x10], bh
            mov byte ptr [edi + 0x11], ah
    L0053e0be:
            add al, al
            jae L0053e0cb
            mov byte ptr [edi + 0x12], bl
            mov byte ptr [edi + 0x13], bh
            mov byte ptr [edi + 0x14], ah
    L0053e0cb:
            add al, al
            jae L0053e0d8
            mov byte ptr [edi + 0x15], bl
            mov byte ptr [edi + 0x16], bh
            mov byte ptr [edi + 0x17], ah
    L0053e0d8:
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec ecx
            jne L0053e06c
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e0e8:
            and dl, dh
            mov ecx, dword ptr [ebp + 0x24]
    L0053e0ed:
            mov al, byte ptr ss:[esi]
            and al, dl
            add al, al
            jae L0053e0f8
            mov dword ptr [edi], ebx
    L0053e0f8:
            add al, al
            jae L0053e0ff
            mov dword ptr [edi + 4], ebx
    L0053e0ff:
            add al, al
            jae L0053e106
            mov dword ptr [edi + 8], ebx
    L0053e106:
            add al, al
            jae L0053e10d
            mov dword ptr [edi + 0xc], ebx
    L0053e10d:
            add al, al
            jae L0053e114
            mov dword ptr [edi + 0x10], ebx
    L0053e114:
            add al, al
            jae L0053e11b
            mov dword ptr [edi + 0x14], ebx
    L0053e11b:
            add al, al
            jae L0053e122
            mov dword ptr [edi + 0x18], ebx
    L0053e122:
            add al, al
            jae L0053e129
            mov dword ptr [edi + 0x1c], ebx
    L0053e129:
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec ecx
            jne L0053e0ed
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e139:
            push ecx
            push esi
            push edi
            mov al, byte ptr ss:[esi]
            and al, dl
    L0053e141:
            inc esi
    L0053e142:
            add al, al
            jae L0053e148
            mov byte ptr [edi], bl
    L0053e148:
            add al, al
            jae L0053e14f
            mov byte ptr [edi + 1], bl
    L0053e14f:
            add al, al
            jae L0053e156
            mov byte ptr [edi + 2], bl
    L0053e156:
            add al, al
            jae L0053e15d
            mov byte ptr [edi + 3], bl
    L0053e15d:
            add al, al
            jae L0053e164
            mov byte ptr [edi + 4], bl
    L0053e164:
            add al, al
            jae L0053e16b
            mov byte ptr [edi + 5], bl
    L0053e16b:
            add al, al
            jae L0053e172
            mov byte ptr [edi + 6], bl
    L0053e172:
            add al, al
            jae L0053e179
            mov byte ptr [edi + 7], bl
    L0053e179:
            mov al, byte ptr ss:[esi]
            add edi, 8
            dec ecx
            jg L0053e141
            js L0053e188
            and al, dh
            jmp L0053e142
    L0053e188:
            pop edi
            pop esi
            pop ecx
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec dword ptr [ebp + 0x24]
            jne L0053e139
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e19d:
            push ecx
            push esi
            push edi
            mov al, byte ptr ss:[esi]
            and al, dl
    L0053e1a5:
            inc esi
    L0053e1a6:
            add al, al
            jae L0053e1af
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], bh
    L0053e1af:
            add al, al
            jae L0053e1b9
            mov byte ptr [edi + 2], bl
            mov byte ptr [edi + 3], bh
    L0053e1b9:
            add al, al
            jae L0053e1c3
            mov byte ptr [edi + 4], bl
            mov byte ptr [edi + 5], bh
    L0053e1c3:
            add al, al
            jae L0053e1cd
            mov byte ptr [edi + 6], bl
            mov byte ptr [edi + 7], bh
    L0053e1cd:
            add al, al
            jae L0053e1d7
            mov byte ptr [edi + 8], bl
            mov byte ptr [edi + 9], bh
    L0053e1d7:
            add al, al
            jae L0053e1e1
            mov byte ptr [edi + 0xa], bl
            mov byte ptr [edi + 0xb], bh
    L0053e1e1:
            add al, al
            jae L0053e1eb
            mov byte ptr [edi + 0xc], bl
            mov byte ptr [edi + 0xd], bh
    L0053e1eb:
            add al, al
            jae L0053e1f5
            mov byte ptr [edi + 0xe], bl
            mov byte ptr [edi + 0xf], bh
    L0053e1f5:
            mov al, byte ptr ss:[esi]
            add edi, 0x10
            dec ecx
            jg L0053e1a5
            js L0053e204
            and al, dh
            jmp L0053e1a6
    L0053e204:
            pop edi
            pop esi
            pop ecx
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec dword ptr [ebp + 0x24]
            jne L0053e19d
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e219:
            mov eax, ebx
            shr eax, 8
    L0053e21e:
            push ecx
            push esi
            push edi
            mov al, byte ptr ss:[esi]
            and al, dl
    L0053e226:
            inc esi
    L0053e227:
            add al, al
            jae L0053e233
            mov byte ptr [edi], bl
            mov byte ptr [edi + 1], bh
            mov byte ptr [edi + 2], ah
    L0053e233:
            add al, al
            jae L0053e240
            mov byte ptr [edi + 3], bl
            mov byte ptr [edi + 4], bh
            mov byte ptr [edi + 5], ah
    L0053e240:
            add al, al
            jae L0053e24d
            mov byte ptr [edi + 6], bl
            mov byte ptr [edi + 7], bh
            mov byte ptr [edi + 8], ah
    L0053e24d:
            add al, al
            jae L0053e25a
            mov byte ptr [edi + 9], bl
            mov byte ptr [edi + 0xa], bh
            mov byte ptr [edi + 0xb], ah
    L0053e25a:
            add al, al
            jae L0053e267
            mov byte ptr [edi + 0xc], bl
            mov byte ptr [edi + 0xd], bh
            mov byte ptr [edi + 0xe], ah
    L0053e267:
            add al, al
            jae L0053e274
            mov byte ptr [edi + 0xf], bl
            mov byte ptr [edi + 0x10], bh
            mov byte ptr [edi + 0x11], ah
    L0053e274:
            add al, al
            jae L0053e281
            mov byte ptr [edi + 0x12], bl
            mov byte ptr [edi + 0x13], bh
            mov byte ptr [edi + 0x14], ah
    L0053e281:
            add al, al
            jae L0053e28e
            mov byte ptr [edi + 0x15], bl
            mov byte ptr [edi + 0x16], bh
            mov byte ptr [edi + 0x17], ah
    L0053e28e:
            mov al, byte ptr ss:[esi]
            add edi, 0x18
            dec ecx
            jg L0053e226
            js L0053e29d
            and al, dh
            jmp L0053e227
    L0053e29d:
            pop edi
            pop esi
            pop ecx
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec dword ptr [ebp + 0x24]
            jne L0053e21e
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e2b6:
            push ecx
            push esi
            push edi
            mov al, byte ptr ss:[esi]
            and al, dl
    L0053e2be:
            inc esi
    L0053e2bf:
            add al, al
            jae L0053e2c5
            mov dword ptr [edi], ebx
    L0053e2c5:
            add al, al
            jae L0053e2cc
            mov dword ptr [edi + 4], ebx
    L0053e2cc:
            add al, al
            jae L0053e2d3
            mov dword ptr [edi + 8], ebx
    L0053e2d3:
            add al, al
            jae L0053e2da
            mov dword ptr [edi + 0xc], ebx
    L0053e2da:
            add al, al
            jae L0053e2e1
            mov dword ptr [edi + 0x10], ebx
    L0053e2e1:
            add al, al
            jae L0053e2e8
            mov dword ptr [edi + 0x14], ebx
    L0053e2e8:
            add al, al
            jae L0053e2ef
            mov dword ptr [edi + 0x18], ebx
    L0053e2ef:
            add al, al
            jae L0053e2f6
            mov dword ptr [edi + 0x1c], ebx
    L0053e2f6:
            mov al, byte ptr ss:[esi]
            add edi, 0x20
            dec ecx
            jg L0053e2be
            js L0053e305
            and al, dh
            jmp L0053e2bf
    L0053e305:
            pop edi
            pop esi
            pop ecx
            add edi, dword ptr [ebp + 0x10]
            add esi, dword ptr [ebp + 0x18]
            dec dword ptr [ebp + 0x24]
            jne L0053e2b6
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push es
            mov es, word ptr [ebp + 0xc]
            mov edi, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x18]
            mov ecx, dword ptr [ebp + 0x10]
            mov ebx, dword ptr [ebp + 0x14]
            cmp ebx, 4
            je L0053e393
            cmp ebx, 3
            je L0053e39b
            cmp ebx, 2
            je L0053e37b
            cmp ebx, 1
            je L0053e34b
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e34b:
            mov ah, al
            mov ebx, eax
            shl eax, 0x10
            mov al, bl
            mov ah, bl
    L0053e356:
            mov ebx, edi
            and ebx, 3
            je L0053e367
    L0053e35d:
            mov byte ptr es:[edi], al
            inc edi
            dec ecx
            je L0053e375
            dec ebx
            jne L0053e35d
    L0053e367:
            mov ebx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, ebx
            and ecx, 3
            rep stosb
    L0053e375:
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e37b:
            mov ebx, eax
            shl eax, 0x10
            mov al, bl
            mov ah, bh
            shr ecx, 1
            rep stosd
            adc ecx, ecx
            rep stosw
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e393:
            rep stosd
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e39b:
            cmp al, ah
            jne L0053e3b2
            mov ebx, eax
            shr ebx, 8
            cmp bh, al
            jne L0053e3b2
            lea ecx, [ecx + ecx*2]
            rol eax, 8
            mov al, ah
            jmp L0053e356
    L0053e3b2:
            rol eax, 8
            mov edx, eax
            mov al, dh
            ror eax, 0x10
            mov ebx, edx
            rol ebx, 8
            mov bl, al
            mov dl, ah
            mov bh, ah
            rol eax, 8
            push ds
            mov ds, word ptr [ebp + 0xc]
            mov esi, ecx
            shr esi, 2
            je L0053e3e4
    L0053e3d6:
            mov dword ptr [edi], eax
            mov dword ptr [edi + 4], ebx
            mov dword ptr [edi + 8], edx
            add edi, 0xc
            dec esi
            jne L0053e3d6
    L0053e3e4:
            and ecx, 3
            je L0053e3f7
    L0053e3e9:
            mov byte ptr [edi], al
            mov byte ptr [edi + 1], ah
            mov byte ptr [edi + 2], bh
            add edi, 3
            dec ecx
            jne L0053e3e9
    L0053e3f7:
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push es
            mov es, word ptr [ebp + 0xc]
            mov esi, dword ptr [ebp + 0x18]
            mov edi, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x20]
            mov ecx, dword ptr [ebp + 0x10]
            mov ebx, dword ptr [ebp + 0x1c]
            cmp ebx, 4
            je L0053e49a
            cmp ebx, 3
            je L0053e4b5
            cmp ebx, 2
            je L0053e473
            cmp ebx, 1
            je L0053e436
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e436:
            mov ah, al
            mov ebx, eax
            shl eax, 0x10
            mov al, bl
            mov ah, bl
    L0053e441:
            sub esi, ecx
            mov ebx, ecx
    L0053e445:
            mov ecx, ebx
            mov edx, edi
            and edx, 3
            je L0053e458
    L0053e44e:
            mov byte ptr es:[edi], al
            inc edi
            dec ecx
            je L0053e466
            dec edx
            jne L0053e44e
    L0053e458:
            mov edx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, edx
            and ecx, 3
            rep stosb
    L0053e466:
            add edi, esi
            dec dword ptr [ebp + 0x14]
            jne L0053e445
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e473:
            mov ebx, eax
            shl eax, 0x10
            mov al, bl
            mov ah, bh
            sub esi, ecx
            sub esi, ecx
            mov ebx, ecx
    L0053e482:
            mov ecx, ebx
            shr ecx, 1
            rep stosd
            adc ecx, ecx
            rep stosw
            add edi, esi
            dec dword ptr [ebp + 0x14]
            jne L0053e482
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e49a:
            sub esi, ecx
            sub esi, ecx
            sub esi, ecx
            sub esi, ecx
            mov ebx, ecx
    L0053e4a4:
            mov ecx, ebx
            rep stosd
            add edi, esi
            dec dword ptr [ebp + 0x14]
            jne L0053e4a4
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
    L0053e4b5:
            cmp al, ah
            jne L0053e4cf
            mov ebx, eax
            shr ebx, 8
            cmp bh, al
            jne L0053e4cf
            lea ecx, [ecx + ecx*2]
            rol eax, 8
            mov al, ah
            jmp L0053e441
    L0053e4cf:
            rol eax, 8
            mov edx, eax
            mov al, dh
            ror eax, 0x10
            mov ebx, edx
            rol ebx, 8
            mov bl, al
            mov dl, ah
            mov bh, ah
            rol eax, 8
            push ds
            mov ds, word ptr [ebp + 0xc]
    L0053e4ec:
            push ecx
            push edi
            mov esi, ecx
            shr esi, 2
            je L0053e503
    L0053e4f5:
            mov dword ptr [edi], eax
            mov dword ptr [edi + 4], ebx
            mov dword ptr [edi + 8], edx
            add edi, 0xc
            dec esi
            jne L0053e4f5
    L0053e503:
            and ecx, 3
            je L0053e516
    L0053e508:
            mov byte ptr [edi], al
            mov byte ptr [edi + 1], ah
            mov byte ptr [edi + 2], bh
            add edi, 3
            dec ecx
            jne L0053e508
    L0053e516:
            pop edi
            pop ecx
            add edi, dword ptr [ebp + 0x18]
            dec dword ptr [ebp + 0x14]
            jne L0053e4ec
            pop ds
            pop es
            pop edi
            pop esi
            pop ebx
            leave
            ret
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push ds
            push es
            mov ds, word ptr [ebp + 0x14]
            mov es, word ptr [ebp + 0xc]
            mov esi, dword ptr [ebp + 0x10]
            mov edi, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x28]
            mul dword ptr [ebp + 0x18]
            mov ecx, eax
    L0053e545:
            push ecx
            push esi
            push edi
            mov edx, edi
            and edx, 3
            je L0053e561
            neg edx
            add edx, 4
    L0053e554:
            mov al, byte ptr [esi]
            mov byte ptr es:[edi], al
            inc esi
            inc edi
            dec ecx
            je L0053e56f
            dec edx
            jne L0053e554
    L0053e561:
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
    L0053e56f:
            pop edi
            pop esi
            pop ecx
            add edi, dword ptr [ebp + 0x20]
            add esi, dword ptr [ebp + 0x24]
            dec dword ptr [ebp + 0x1c]
            jne L0053e545
            pop es
            pop ds
            pop edi
            pop esi
            pop ebx
            leave
            ret
            push ebp
            mov ebp, esp
            push ebx
            push esi
            push edi
            push ds
            push es
            mov ds, word ptr [ebp + 0x14]
            mov es, word ptr [ebp + 0xc]
            mov esi, dword ptr [ebp + 0x10]
            mov edi, dword ptr [ebp + 8]
            mov eax, dword ptr [ebp + 0x1c]
            mul dword ptr [ebp + 0x18]
            mov ecx, eax
            mov edx, edi
            and edx, 3
            je L0053e5b4
    L0053e5a9:
            mov al, byte ptr [esi]
            mov byte ptr es:[edi], al
            inc esi
            inc edi
            dec ecx
            dec edx
            jne L0053e5a9
    L0053e5b4:
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep stosb
            pop es
            pop ds
            pop edi
            pop esi
            pop ebx
            leave
            ret
    }
}
