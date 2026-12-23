/* Original assembly of FUN_0047bc80. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047bc80
void C2_NAKED C2_HOOK_FASTCALL FUN_0047bc80(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, const br_pixelmap* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_int_16 pWidth, br_int_16 pHeight) {
    __asm {
            movsx eax, word ptr [esp + 0x10]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x18]
            mov si, dx
            movsx ebp, word ptr [ecx + 0x28]
            movsx ebx, word ptr [edi + 0x28]
            imul eax, ebx
            cdq
            sub eax, edx
            mov ecx, dword ptr [ecx + 8]
            movsx edx, word ptr [esp + 0x1c]
            sar eax, 1
            add eax, edx
            mov edx, dword ptr [edi + 8]
            lea edi, [edx + eax*2]
            movsx eax, word ptr [esp + 0x14]
            imul eax, ebp
            cdq
            sub eax, edx
            movsx edx, si
            sar eax, 1
            add eax, edx
            lea esi, [ecx + eax*2]
            mov eax, ebx
            cdq
            movsx ecx, word ptr [esp + 0x24]
            sub eax, edx
            mov ebx, eax
            mov eax, ebp
            cdq
            sub eax, edx
            sar ebx, 1
            sar eax, 1
            sub ebx, ecx
            sub eax, ecx
            movsx ecx, word ptr [esp + 0x28]
            test ecx, ecx
            jle L0047bd11
            mov ebp, ecx
    L0047bce9:
            movsx ecx, word ptr [esp + 0x24]
            test ecx, ecx
            jle L0047bd08
            mov edx, ecx
    L0047bcf4:
            mov cx, word ptr [edi]
            add edi, 2
            test cx, cx
            je L0047bd02
            mov word ptr [esi], cx
    L0047bd02:
            add esi, 2
            dec edx
            jne L0047bcf4
    L0047bd08:
            dec ebp
            lea esi, [esi + eax*2]
            lea edi, [edi + ebx*2]
            jne L0047bce9
    L0047bd11:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            sub esp, 0x14
            push ebx
            push ebp
            push esi
            mov esi, ecx
            mov ecx, dword ptr [esp + 0x28]
            xor eax, eax
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x18], eax
            movsx ebx, word ptr [ecx + 0x28]
            movsx eax, word ptr [esp + 0x30]
            imul eax, ebx
            mov word ptr [esp + 0xc], dx
            mov ecx, dword ptr [ecx + 8]
            cdq
            sub eax, edx
            push edi
            movsx edx, word ptr [esp + 0x30]
            sar eax, 1
            add eax, edx
            mov dword ptr [esp + 0x18], esi
            mov dword ptr [esp + 0x2c], ebx
            lea edi, [ecx + eax*2]
            movsx eax, word ptr [esp + 0x28]
            movsx ecx, word ptr [esi + 0x28]
            mov dword ptr [esp + 0x30], eax
            imul eax, ecx
            cdq
            sub eax, edx
            mov edx, dword ptr [esi + 8]
            mov ebp, eax
            movsx eax, word ptr [esp + 0x10]
            sar ebp, 1
            mov dword ptr [esp + 0x20], eax
            add eax, ebp
            lea esi, [edx + eax*2]
            movsx eax, word ptr [esp + 0x38]
            mov dword ptr [esp + 0x34], eax
            mov eax, ebx
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x34]
            mov ebx, eax
            mov eax, ecx
            sar ebx, 1
            sub ebx, edx
            cdq
            sub eax, edx
            mov ecx, eax
            mov eax, dword ptr [esp + 0x34]
            sar ecx, 1
            sub ecx, eax
            mov eax, dword ptr [esp + 0x28]
            test ax, ax
            jge L0047bdf1
            mov edx, dword ptr [esp + 0x3c]
            add edx, eax
            test dx, dx
            mov dword ptr [esp + 0x3c], edx
            jle L0047bf7b
            mov eax, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x28], 0
            imul eax, dword ptr [esp + 0x2c]
            cdq
            sub eax, edx
            sar eax, 1
            neg eax
            neg ebp
            lea edi, [edi + eax*2]
            mov eax, dword ptr [esp + 0x28]
            lea esi, [esi + ebp*2]
    L0047bdf1:
            mov edx, dword ptr [esp + 0x18]
            movsx ebp, ax
            mov dx, word ptr [edx + 0x36]
            mov dword ptr [esp + 0x30], edx
            and edx, 0xffff
            cmp ebp, edx
            mov dword ptr [esp + 0x34], edx
            jge L0047bf7b
            movsx edx, word ptr [esp + 0x3c]
            add edx, ebp
            mov ebp, dword ptr [esp + 0x34]
            cmp edx, ebp
            jle L0047be2b
            mov edx, dword ptr [esp + 0x30]
            sub edx, eax
            mov dword ptr [esp + 0x3c], edx
    L0047be2b:
            cmp word ptr [esp + 0x10], 0
            mov ebp, dword ptr [esp + 0x38]
            jge L0047be5f
            add ebp, dword ptr [esp + 0x10]
            test bp, bp
            mov dword ptr [esp + 0x38], ebp
            jle L0047bf7b
            mov edx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x10], 0
            sub ebx, edx
            lea eax, [edx + edx]
            sub edi, eax
            sub esi, eax
            sub ecx, edx
    L0047be5f:
            mov eax, dword ptr [esp + 0x18]
            xor edx, edx
            mov dx, word ptr [eax + 0x34]
            movsx eax, word ptr [esp + 0x10]
            cmp eax, edx
            jge L0047bf7b
            movsx ebp, bp
            add ebp, eax
            cmp ebp, edx
            jle L0047be96
            movsx ebp, word ptr [esp + 0x38]
            add eax, ebp
            sub eax, edx
            mov edx, dword ptr [esp + 0x38]
            sub edx, eax
            add ebx, eax
            mov dword ptr [esp + 0x38], edx
            add ecx, eax
    L0047be96:
            movsx eax, word ptr [esp + 0x3c]
            test eax, eax
            mov dword ptr [esp + 0x34], 0
            mov dword ptr [esp + 0x30], eax
            jle L0047bf7b
    L0047beaf:
            movsx eax, word ptr [esp + 0x38]
            test eax, eax
            jle L0047bece
            mov edx, eax
    L0047beba:
            mov ax, word ptr [edi]
            add edi, 2
            test ax, ax
            je L0047bec8
            mov word ptr [esi], ax
    L0047bec8:
            add esi, 2
            dec edx
            jne L0047beba
    L0047bece:
            mov eax, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x1c]
            sar eax, 0x10
            mov edx, eax
            mov dword ptr [esp + 0x1c], eax
            mov eax, dword ptr [esp + 0x40]
            sub edx, ebp
            lea edi, [edi + ebx*2]
            lea ebp, [edx + ecx]
            lea esi, [esi + ebp*2]
            mov ebp, dword ptr [esp + 0x14]
            add ebp, eax
            mov dword ptr [esp + 0x14], ebp
            mov ebp, dword ptr [esp + 0x10]
            add ebp, edx
            mov dword ptr [esp + 0x10], ebp
            mov ax, word ptr [esp + 0x10]
            test ax, ax
            jge L0047bf33
            movsx eax, ax
            mov edx, ebp
            mov ebp, dword ptr [esp + 0x38]
            add ebp, edx
            lea edx, [eax + eax]
            sub edi, edx
            sub esi, edx
            sub ebx, eax
            mov dword ptr [esp + 0x10], 0
            sub ecx, eax
            mov ax, word ptr [esp + 0x10]
            mov dword ptr [esp + 0x38], ebp
    L0047bf33:
            mov ebp, dword ptr [esp + 0x18]
            xor edx, edx
            mov dx, word ptr [ebp + 0x34]
            movsx ebp, ax
            cmp ebp, edx
            jge L0047bf7b
            movsx eax, word ptr [esp + 0x38]
            add eax, ebp
            cmp eax, edx
            jle L0047bf66
            movsx eax, word ptr [esp + 0x38]
            add eax, ebp
            sub eax, edx
            mov edx, dword ptr [esp + 0x38]
            sub edx, eax
            add ebx, eax
            mov dword ptr [esp + 0x38], edx
            add ecx, eax
    L0047bf66:
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x30]
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x34], eax
            jl L0047beaf
    L0047bf7b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 0x1c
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
            cmp word ptr [esp + 0x18], 0
            push ebx
            push ebp
            push esi
            push edi
            mov di, dx
            je L0047c083
            mov esi, dword ptr [esp + 0x18]
            movsx eax, word ptr [esp + 0x20]
            movsx ebp, word ptr [esi + 0x28]
            imul eax, ebp
            cdq
            sub eax, edx
            movsx edx, word ptr [esp + 0x1c]
            movsx ebx, word ptr [ecx + 0x28]
            sar eax, 1
            add eax, edx
            mov edx, dword ptr [esi + 8]
            mov ecx, dword ptr [ecx + 8]
            lea esi, [edx + eax*2]
            movsx eax, word ptr [esp + 0x14]
            imul eax, ebx
            cdq
            sub eax, edx
            movsx edx, di
            sar eax, 1
            add eax, edx
            movsx edi, word ptr [esp + 0x24]
            lea ecx, [ecx + eax*2]
            mov eax, ebp
            cdq
            sub eax, edx
            mov ebp, eax
            mov eax, ebx
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x18]
            sar eax, 1
            sub eax, edi
            movsx ebx, word ptr [esp + 0x28]
            mov dword ptr [esp + 0x1c], eax
            xor eax, eax
            mov ax, word ptr [edx + 0x36]
            shl eax, 0x10
            cdq
            idiv ebx
            sar ebp, 1
            sub ebp, edi
            xor edi, edi
            mov edx, eax
            sub edx, 0x10000
            test ebx, ebx
            mov dword ptr [esp + 0x20], edx
            jle L0047c083
            mov dword ptr [esp + 0x28], ebx
            jmp L0047c02f
    L0047c02b:
            mov edx, dword ptr [esp + 0x20]
    L0047c02f:
            movsx eax, word ptr [esp + 0x24]
            test eax, eax
            jle L0047c04e
            mov ebx, eax
    L0047c03a:
            mov ax, word ptr [esi]
            add esi, 2
            test ax, ax
            je L0047c048
            mov word ptr [ecx], ax
    L0047c048:
            add ecx, 2
            dec ebx
            jne L0047c03a
    L0047c04e:
            mov eax, dword ptr [esp + 0x1c]
            lea ecx, [ecx + eax*2]
            mov eax, edi
            add edi, edx
            mov edx, dword ptr [esp + 0x18]
            mov ebx, edi
            shr ebx, 0x10
            shr eax, 0x10
            sub ebx, eax
            movsx eax, word ptr [edx + 0x28]
            cdq
            sub eax, edx
            sar eax, 1
            imul ebx, eax
            mov eax, dword ptr [esp + 0x28]
            add ebx, ebp
            dec eax
            lea esi, [esi + ebx*2]
            mov dword ptr [esp + 0x28], eax
            jne L0047c02b
    L0047c083:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
            sub esp, 0x14
            push ebx
            mov ebx, dword ptr [esp + 0x20]
            push ebp
            mov ebp, dword ptr [esp + 0x20]
            push esi
            mov esi, ecx
            xor eax, eax
            sub ebp, ebx
            mov ax, word ptr [esi + 0x36]
            push edi
            add ebp, eax
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x1c], ebp
            call PDGetTotalTime
            mov edi, eax
            mov dword ptr [esp + 0x2c], edi
            call PDGetTotalTime
            lea ecx, [edi + 0x64]
            cmp eax, ecx
            mov dword ptr [esp + 0x20], ecx
            jge L0047c19b
            mov ecx, dword ptr [esp + 0x30]
            sub ecx, ebx
            mov dword ptr [esp + 0x14], ecx
            jmp L0047c0e2
    L0047c0de:
            mov edi, dword ptr [esp + 0x2c]
    L0047c0e2:
            sub eax, edi
            push 0
            sub eax, 0x64
            imul eax, ebp
            mov ecx, eax
            mov eax, 0x51eb851f
            imul ecx
            sar edx, 5
            mov ecx, edx
            xor eax, eax
            mov ax, word ptr [esi + 0x34]
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, dword ptr [esp + 0x14]
            mov edi, edx
            mov edx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [gBack_screen]
            push eax
            push ebx
            push ecx
            push edx
            call BrPixelmapRectangleFill
            add esp, 0x18
            cmp edi, 0x3e8
            je L0047c18c
            mov eax, dword ptr [esp + 0x28]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x36]
            mov dword ptr [esp + 0x18], 0
            lea edx, [edi + eax]
            mov eax, ebx
            sub eax, edx
            mov ebp, ecx
            test eax, eax
            jle L0047c151
            sub ebp, eax
            mov edi, eax
            add edx, eax
            jmp L0047c155
    L0047c151:
            mov edi, dword ptr [esp + 0x18]
    L0047c155:
            mov eax, dword ptr [esp + 0x30]
            sub eax, edx
            sub eax, ecx
            jns L0047c161
            add ebp, eax
    L0047c161:
            xor ecx, ecx
            mov eax, dword ptr [gBack_screen]
            mov cx, word ptr [esi + 0x34]
            push ebp
            push ecx
            push edi
            push 0
            push esi
            push edx
            mov edx, dword ptr [esp + 0x28]
            push edx
            push eax
            call BrPixelmapRectangleCopy
            add esp, 0x20
            xor ecx, ecx
            call PDScreenBufferSwap
            mov ebp, dword ptr [esp + 0x1c]
    L0047c18c:
            call PDGetTotalTime
            cmp eax, dword ptr [esp + 0x20]
            jl L0047c0de
    L0047c19b:
            mov edi, dword ptr [esp + 0x30]
            mov eax, dword ptr [esp + 0x10]
            mov ecx, edi
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            sub ecx, ebx
            push 0
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            push ebx
            push eax
            push ecx
            call BrPixelmapRectangleFill
            mov ecx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            sub ebx, ecx
            add esp, 0x18
            xor ebp, ebp
            test ebx, ebx
            mov edx, eax
            jle L0047c1dc
            sub edx, ebx
            mov ebp, ebx
            add ecx, ebx
    L0047c1dc:
            sub edi, ecx
            sub edi, eax
            jns L0047c1e4
            add edx, edi
    L0047c1e4:
            push edx
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            mov eax, dword ptr [esp + 0x14]
            push edx
            push ebp
            push 0
            push esi
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push eax
            push ecx
            call BrPixelmapRectangleCopy
            add esp, 0x20
            xor ecx, ecx
            call PDScreenBufferSwap
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 0xc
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
            sub esp, 0x14
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x28]
            push esi
            mov esi, dword ptr [esp + 0x24]
            mov ebx, ebp
            push edi
            sub ebx, esi
            mov dword ptr [esp + 0x10], edx
            mov edi, ecx
            mov dword ptr [esp + 0x1c], ebx
            call PDGetTotalTime
            mov esi, eax
            mov dword ptr [esp + 0x14], esi
            call PDGetTotalTime
            lea ecx, [esi + 0x64]
            cmp eax, ecx
            mov dword ptr [esp + 0x20], ecx
            jge L0047c320
            mov ecx, ebp
            mov ebp, dword ptr [esp + 0x2c]
            sub ecx, ebp
            mov dword ptr [esp + 0x18], ecx
            jmp L0047c26e
    L0047c26a:
            mov esi, dword ptr [esp + 0x14]
    L0047c26e:
            sub eax, esi
            push 0
            imul eax, ebx
            mov ecx, eax
            mov eax, 0x51eb851f
            imul ecx
            sar edx, 5
            mov eax, edx
            mov ecx, dword ptr [esp + 0x1c]
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x14]
            mov esi, edx
            xor edx, edx
            mov dx, word ptr [edi + 0x34]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            push ebp
            push eax
            push ecx
            call BrPixelmapRectangleFill
            add esp, 0x18
            cmp esi, 0x3e8
            je L0047c30f
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x2c]
            add edx, esi
            xor ecx, ecx
            mov cx, word ptr [edi + 0x36]
            sub eax, edx
            xor ebp, ebp
            mov ebx, ecx
            test eax, eax
            jle L0047c2d3
            sub ebx, eax
            mov ebp, eax
            add edx, eax
    L0047c2d3:
            mov eax, dword ptr [esp + 0x30]
            sub eax, edx
            sub eax, ecx
            jns L0047c2df
            add ebx, eax
    L0047c2df:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x10]
            mov ax, word ptr [edi + 0x34]
            push ebx
            push eax
            push ebp
            push 0
            push edi
            push edx
            mov edx, dword ptr [gBack_screen]
            push ecx
            push edx
            call BrPixelmapRectangleCopy
            add esp, 0x20
            xor ecx, ecx
            call PDScreenBufferSwap
            mov ebp, dword ptr [esp + 0x2c]
            mov ebx, dword ptr [esp + 0x1c]
    L0047c30f:
            call PDGetTotalTime
            cmp eax, dword ptr [esp + 0x20]
            jl L0047c26a
            jmp L0047c324
    L0047c320:
            mov ebp, dword ptr [esp + 0x2c]
    L0047c324:
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x10]
            sub eax, ebp
            mov edx, dword ptr [gBack_screen]
            push 0
            push eax
            xor eax, eax
            mov ax, word ptr [edi + 0x34]
            push eax
            push ebp
            push ecx
            push edx
            call BrPixelmapRectangleFill
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 0xc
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
            sub esp, 0x14
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x28]
            push esi
            push edi
            mov edi, dword ptr [esp + 0x28]
            sub ebp, edi
            mov dword ptr [esp + 0x10], edx
            mov esi, ecx
            mov dword ptr [esp + 0x1c], ebp
            call PDGetTotalTime
            mov edi, eax
            mov dword ptr [esp + 0x14], edi
            call PDGetTotalTime
            mov ebx, dword ptr [esp + 0x2c]
            lea ecx, [edi + 0x64]
            cmp eax, ecx
            mov dword ptr [esp + 0x20], ecx
            jge L0047c467
            mov ecx, dword ptr [esp + 0x30]
            sub ecx, ebx
            mov dword ptr [esp + 0x2c], ecx
            jmp L0047c3ae
    L0047c3aa:
            mov edi, dword ptr [esp + 0x14]
    L0047c3ae:
            mov ecx, edi
            push 0
            sub ecx, eax
            mov eax, 0x51eb851f
            add ecx, 0x64
            imul ecx, ebp
            imul ecx
            sar edx, 5
            mov eax, edx
            mov ecx, dword ptr [esp + 0x30]
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [esp + 0x14]
            mov edi, edx
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push edx
            push ebx
            push eax
            push ecx
            call BrPixelmapRectangleFill
            add esp, 0x18
            cmp edi, 0x3e8
            je L0047c458
            mov edx, dword ptr [esp + 0x28]
            mov eax, ebx
            add edx, edi
            xor ecx, ecx
            mov cx, word ptr [esi + 0x36]
            sub eax, edx
            test eax, eax
            mov dword ptr [esp + 0x18], 0
            mov ebp, ecx
            jle L0047c41c
            sub ebp, eax
            mov edi, eax
            add edx, eax
            jmp L0047c420
    L0047c41c:
            mov edi, dword ptr [esp + 0x18]
    L0047c420:
            mov eax, dword ptr [esp + 0x30]
            sub eax, edx
            sub eax, ecx
            jns L0047c42c
            add ebp, eax
    L0047c42c:
            xor eax, eax
            mov ecx, dword ptr [esp + 0x10]
            mov ax, word ptr [esi + 0x34]
            push ebp
            push eax
            push edi
            push 0
            push esi
            push edx
            mov edx, dword ptr [gBack_screen]
            push ecx
            push edx
            call BrPixelmapRectangleCopy
            add esp, 0x20
            xor ecx, ecx
            call PDScreenBufferSwap
            mov ebp, dword ptr [esp + 0x1c]
    L0047c458:
            call PDGetTotalTime
            cmp eax, dword ptr [esp + 0x20]
            jl L0047c3aa
    L0047c467:
            mov edi, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x10]
            mov eax, edi
            xor ecx, ecx
            mov cx, word ptr [esi + 0x34]
            sub eax, ebx
            push 0
            push eax
            mov eax, dword ptr [gBack_screen]
            push ecx
            push ebx
            push edx
            push eax
            call BrPixelmapRectangleFill
            mov ecx, dword ptr [esp + 0x40]
            xor eax, eax
            mov ax, word ptr [esi + 0x36]
            sub ebx, ecx
            add esp, 0x18
            xor ebp, ebp
            test ebx, ebx
            mov edx, eax
            jle L0047c4a7
            sub edx, ebx
            mov ebp, ebx
            add ecx, ebx
    L0047c4a7:
            sub edi, ecx
            sub edi, eax
            jns L0047c4af
            add edx, edi
    L0047c4af:
            push edx
            xor edx, edx
            mov dx, word ptr [esi + 0x34]
            mov eax, dword ptr [esp + 0x14]
            push edx
            push ebp
            push 0
            push esi
            push ecx
            mov ecx, dword ptr [gBack_screen]
            push eax
            push ecx
            call BrPixelmapRectangleCopy
            add esp, 0x20
            xor ecx, ecx
            call PDScreenBufferSwap
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 0xc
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
            sub esp, 0x14
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
            push ebp
            mov ebp, dword ptr [esp + 0x24]
            push esi
            push edi
            mov edi, ecx
            xor eax, eax
            sub ebx, ebp
            mov dword ptr [esp + 0x10], edx
            mov ax, word ptr [edi + 0x36]
            add ebx, eax
            mov dword ptr [esp + 0x1c], ebx
            call PDGetTotalTime
            mov esi, eax
            mov dword ptr [esp + 0x2c], esi
            call PDGetTotalTime
            lea ecx, [esi + 0x64]
            cmp eax, ecx
            mov dword ptr [esp + 0x20], ecx
            jge L0047c5f8
            mov ecx, dword ptr [esp + 0x30]
            sub ecx, ebp
            mov dword ptr [esp + 0x14], ecx
            jmp L0047c542
    L0047c53e:
            mov esi, dword ptr [esp + 0x2c]
    L0047c542:
            mov ecx, esi
            push 0
            sub ecx, eax
            mov eax, 0x51eb851f
            imul ecx, ebx
            imul ecx
            sar edx, 5
            mov ecx, edx
            xor eax, eax
            mov ax, word ptr [edi + 0x34]
            shr ecx, 0x1f
            add edx, ecx
            mov ecx, dword ptr [esp + 0x14]
            mov esi, edx
            mov edx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [gBack_screen]
            push eax
            push ebp
            push ecx
            push edx
            call BrPixelmapRectangleFill
            add esp, 0x18
            cmp esi, 0x3e8
            je L0047c5e9
            mov eax, dword ptr [esp + 0x28]
            xor ecx, ecx
            mov cx, word ptr [edi + 0x36]
            mov dword ptr [esp + 0x18], 0
            lea edx, [esi + eax]
            mov eax, ebp
            sub eax, edx
            mov ebx, ecx
            test eax, eax
            jle L0047c5ae
            sub ebx, eax
            mov esi, eax
            add edx, eax
            jmp L0047c5b2
    L0047c5ae:
            mov esi, dword ptr [esp + 0x18]
    L0047c5b2:
            mov eax, dword ptr [esp + 0x30]
            sub eax, edx
            sub eax, ecx
            jns L0047c5be
            add ebx, eax
    L0047c5be:
            xor ecx, ecx
            mov eax, dword ptr [gBack_screen]
            mov cx, word ptr [edi + 0x34]
            push ebx
            push ecx
            push esi
            push 0
            push edi
            push edx
            mov edx, dword ptr [esp + 0x28]
            push edx
            push eax
            call BrPixelmapRectangleCopy
            add esp, 0x20
            xor ecx, ecx
            call PDScreenBufferSwap
            mov ebx, dword ptr [esp + 0x1c]
    L0047c5e9:
            call PDGetTotalTime
            cmp eax, dword ptr [esp + 0x20]
            jl L0047c53e
    L0047c5f8:
            mov eax, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x10]
            xor ecx, ecx
            sub eax, ebp
            mov cx, word ptr [edi + 0x34]
            push 0
            push eax
            mov eax, dword ptr [gBack_screen]
            push ecx
            push ebp
            push edx
            push eax
            call BrPixelmapRectangleFill
            add esp, 0x18
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret 0xc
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
            ret 4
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
            ret 4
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
