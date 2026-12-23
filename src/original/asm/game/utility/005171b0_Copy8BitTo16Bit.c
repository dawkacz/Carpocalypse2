/* Original assembly of Copy8BitTo16Bit. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005171b0
void C2_NAKED C2_HOOK_FASTCALL Copy8BitTo16Bit(br_pixelmap* pDst, br_pixelmap* pSrc, br_pixelmap* pPalette) {
    __asm {
            push ecx
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push ebp
            push esi
            push edi
            mov dword ptr [esp + 0x10], edx
            test eax, eax
            mov edi, ecx
            jne L005171f4
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L005171f4
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L005171f4:
            mov ecx, dword ptr [gPalette_changed]
            mov ebp, dword ptr [esp + 0x18]
            test ecx, ecx
            je L0051720e
            cmp dword ptr [gPalette_source], ebp
            je L0051729e
    L0051720e:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov ebx, eax
    L00517215:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebp + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L00517256
            dec ecx
            je L0051723c
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L00517278
    L0051723c:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            jmp L0051726e
    L00517256:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 6
            and eax, 0x7c00
            and edx, 0x3e0
    L0051726e:
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            or eax, ecx
    L00517278:
            mov word ptr [ebx], ax
            add esi, 4
            add ebx, 2
            cmp esi, 0x400
            jl L00517215
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebp
    L0051729e:
            mov ebx, dword ptr [eax + 8]
            xor ebp, ebp
            cmp word ptr [edi + 0x36], bp
            jbe L005172f9
    L005172a9:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, ebp
            movsx edx, word ptr [ecx + 0x28]
            imul eax, edx
            mov edx, dword ptr [ecx + 8]
            movsx ecx, word ptr [edi + 0x28]
            add eax, edx
            mov edx, ebp
            imul edx, ecx
            mov ecx, dword ptr [edi + 8]
            add edx, ecx
            xor ecx, ecx
            cmp word ptr [edi + 0x34], cx
            jbe L005172ee
            mov esi, edx
    L005172d3:
            xor edx, edx
            add esi, 2
            mov dl, byte ptr [eax + ecx]
            inc ecx
            mov dx, word ptr [ebx + edx*2]
            mov word ptr [esi - 2], dx
            xor edx, edx
            mov dx, word ptr [edi + 0x34]
            cmp ecx, edx
            jl L005172d3
    L005172ee:
            xor eax, eax
            inc ebp
            mov ax, word ptr [edi + 0x36]
            cmp ebp, eax
            jl L005172a9
    L005172f9:
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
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
            nop
            nop
            sub esp, 0xc
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            test eax, eax
            mov word ptr [esp + 0x10], dx
            mov dword ptr [esp + 0x14], ebp
            jne L0051735b
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L0051735b
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L0051735b:
            mov ecx, dword ptr [gPalette_changed]
            mov ebx, dword ptr [esp + 0x38]
            test ecx, ecx
            je L00517375
            cmp dword ptr [gPalette_source], ebx
            je L0051740d
    L00517375:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov edi, eax
    L0051737c:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L005173c5
            dec ecx
            je L005173a3
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L005173e7
    L005173a3:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            jmp L005173e5
    L005173c5:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 3
            and eax, 0x7c00
            and edx, 0x1f
            shr ecx, 6
            or eax, edx
            and ecx, 0x3e0
    L005173e5:
            or eax, ecx
    L005173e7:
            mov word ptr [edi], ax
            add esi, 4
            add edi, 2
            cmp esi, 0x400
            jl L0051737c
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebx
    L0051740d:
            mov eax, dword ptr [eax + 8]
            mov ebx, dword ptr [esp + 0x24]
            mov edi, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x18], eax
            mov cx, word ptr [ebx + 0x38]
            mov eax, dword ptr [esp + 0x28]
            mov dx, word ptr [ebx + 0x3a]
            add eax, ecx
            mov ecx, dword ptr [esp + 0x10]
            add edi, edx
            mov dx, word ptr [ebp + 0x38]
            mov esi, dword ptr [esp + 0x30]
            add ecx, edx
            mov dx, word ptr [ebp + 0x3a]
            mov ebp, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x2c], edi
            add ebp, edx
            mov dword ptr [esp + 0x10], ecx
            test ax, ax
            mov dword ptr [esp + 0x20], ebp
            jge L0051745f
            sub ecx, eax
            add esi, eax
            mov dword ptr [esp + 0x10], ecx
            xor eax, eax
    L0051745f:
            cmp word ptr [esp + 0x10], 0
            jge L00517473
            add esi, ecx
            sub eax, ecx
            mov dword ptr [esp + 0x10], 0
    L00517473:
            mov edx, dword ptr [esp + 0x34]
            test di, di
            jge L0051748a
            add edx, edi
            sub ebp, edi
            xor edi, edi
            mov dword ptr [esp + 0x20], ebp
            mov dword ptr [esp + 0x2c], edi
    L0051748a:
            test bp, bp
            jge L0051749f
            add edx, ebp
            sub edi, ebp
            mov dword ptr [esp + 0x2c], edi
            mov dword ptr [esp + 0x20], 0
    L0051749f:
            mov cx, word ptr [ebx + 0x34]
            movsx edi, ax
            movsx ebp, si
            mov dword ptr [esp + 0x34], edi
            add ebp, edi
            mov edi, ecx
            and edi, 0xffff
            cmp ebp, edi
            jle L005174bf
            sub ecx, eax
            mov esi, ecx
    L005174bf:
            movsx ecx, word ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
            movsx edi, si
            mov ax, word ptr [ebp + 0x34]
            add edi, ecx
            mov ecx, eax
            and ecx, 0xffff
            cmp edi, ecx
            jle L005174e3
            sub eax, dword ptr [esp + 0x10]
            mov esi, eax
    L005174e3:
            movsx ecx, word ptr [esp + 0x2c]
            mov ax, word ptr [ebx + 0x36]
            mov dword ptr [esp + 0x30], ecx
            movsx edi, dx
            add edi, ecx
            mov ecx, eax
            and ecx, 0xffff
            cmp edi, ecx
            jle L00517507
            sub eax, dword ptr [esp + 0x2c]
            mov edx, eax
    L00517507:
            movsx ecx, word ptr [esp + 0x20]
            mov ax, word ptr [ebp + 0x36]
            mov dword ptr [esp + 0x2c], ecx
            movsx edi, dx
            add edi, ecx
            mov ecx, eax
            and ecx, 0xffff
            cmp edi, ecx
            jle L0051752b
            sub eax, dword ptr [esp + 0x20]
            mov edx, eax
    L0051752b:
            test si, si
            jle L005175db
            test dx, dx
            jle L005175db
            movsx eax, dx
            test eax, eax
            jle L005175db
            movsx ecx, word ptr [esp + 0x10]
            movsx edi, si
            lea edx, [ecx + ecx]
            mov ecx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x2c], ecx
            mov ecx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x38], edx
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x30], eax
    L0051756b:
            movsx edx, word ptr [ebx + 0x28]
            imul ecx, edx
            mov eax, dword ptr [esp + 0x34]
            mov esi, dword ptr [ebx + 8]
            movsx edx, word ptr [ebp + 0x28]
            add ecx, eax
            mov eax, dword ptr [esp + 0x2c]
            imul eax, edx
            mov edx, dword ptr [esp + 0x38]
            add ecx, esi
            mov esi, dword ptr [ebp + 8]
            add eax, edx
            add eax, esi
            xor esi, esi
            test edi, edi
            jle L005175be
    L00517599:
            mov dl, byte ptr [ecx + esi]
            test dl, dl
            je L005175b6
            mov ebp, dword ptr [esp + 0x18]
            and edx, 0xff
            mov dx, word ptr [ebp + edx*2]
            mov ebp, dword ptr [esp + 0x14]
            mov word ptr [eax], dx
    L005175b6:
            inc esi
            add eax, 2
            cmp esi, edi
            jl L00517599
    L005175be:
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x30]
            inc ecx
            inc edx
            dec eax
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x30], eax
            jne L0051756b
    L005175db:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
            sub esp, 0xc
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push ebp
            xor ebp, ebp
            push esi
            cmp eax, ebp
            push edi
            mov word ptr [esp + 0x10], dx
            mov dword ptr [esp + 0x14], ecx
            jne L0051763b
            push ebp
            push ebp
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            cmp eax, ebp
            mov dword ptr [g16bit_palette], eax
            jne L0051763b
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L0051763b:
            mov ecx, dword ptr [gPalette_changed]
            mov ebx, dword ptr [esp + 0x38]
            cmp ecx, ebp
            je L00517655
            cmp dword ptr [gPalette_source], ebx
            je L005176ed
    L00517655:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov edi, eax
    L0051765c:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L005176a5
            dec ecx
            je L00517683
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L005176c7
    L00517683:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            jmp L005176c5
    L005176a5:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 3
            and eax, 0x7c00
            and edx, 0x1f
            shr ecx, 6
            or eax, edx
            and ecx, 0x3e0
    L005176c5:
            or eax, ecx
    L005176c7:
            mov word ptr [edi], ax
            add esi, 4
            add edi, 2
            cmp esi, 0x400
            jl L0051765c
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebx
    L005176ed:
            mov eax, dword ptr [eax + 8]
            mov edx, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [esp + 0x28]
            cmp ax, bp
            jge L0051770f
            mov ecx, dword ptr [esp + 0x10]
            add edx, eax
            sub ecx, eax
            xor eax, eax
            mov dword ptr [esp + 0x10], ecx
    L0051770f:
            cmp word ptr [esp + 0x10], bp
            jge L00517722
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x10], ebp
            add edx, ecx
            sub eax, ecx
    L00517722:
            mov ecx, dword ptr [esp + 0x2c]
            cmp cx, bp
            jge L00517743
            mov esi, dword ptr [esp + 0x34]
            mov edi, dword ptr [esp + 0x20]
            add esi, ecx
            sub edi, ecx
            xor ecx, ecx
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x2c], ecx
            jmp L0051774b
    L00517743:
            mov edi, dword ptr [esp + 0x20]
            mov esi, dword ptr [esp + 0x34]
    L0051774b:
            cmp di, bp
            jge L0051775c
            add esi, edi
            sub ecx, edi
            mov dword ptr [esp + 0x2c], ecx
            mov dword ptr [esp + 0x20], ebp
    L0051775c:
            mov ebx, dword ptr [esp + 0x24]
            movsx edi, ax
            mov cx, word ptr [ebx + 0x34]
            mov dword ptr [esp + 0x34], edi
            movsx ebp, dx
            add ebp, edi
            mov edi, ecx
            and edi, 0xffff
            cmp ebp, edi
            jle L00517780
            sub ecx, eax
            mov edx, ecx
    L00517780:
            movsx ecx, word ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x14]
            movsx edi, dx
            mov ax, word ptr [ebp + 0x34]
            add edi, ecx
            mov ecx, eax
            and ecx, 0xffff
            cmp edi, ecx
            jle L005177a4
            sub eax, dword ptr [esp + 0x10]
            mov edx, eax
    L005177a4:
            movsx ecx, word ptr [esp + 0x2c]
            mov ax, word ptr [ebx + 0x36]
            mov dword ptr [esp + 0x30], ecx
            movsx edi, si
            add edi, ecx
            mov ecx, eax
            and ecx, 0xffff
            cmp edi, ecx
            jle L005177c8
            sub eax, dword ptr [esp + 0x2c]
            mov esi, eax
    L005177c8:
            movsx ecx, word ptr [esp + 0x20]
            mov ax, word ptr [ebp + 0x36]
            mov dword ptr [esp + 0x2c], ecx
            movsx edi, si
            add edi, ecx
            mov ecx, eax
            and ecx, 0xffff
            cmp edi, ecx
            jle L005177ec
            sub eax, dword ptr [esp + 0x20]
            mov esi, eax
    L005177ec:
            test dx, dx
            jle L0051789b
            test si, si
            jle L0051789b
            movsx eax, si
            test eax, eax
            jle L0051789b
            movsx ecx, word ptr [esp + 0x10]
            add ecx, ecx
            mov dword ptr [esp + 0x38], ecx
            mov ecx, dword ptr [esp + 0x30]
            movsx edi, dx
            mov edx, dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x2c], ecx
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x30], eax
    L0051782b:
            movsx eax, word ptr [ebx + 0x28]
            imul ecx, eax
            mov eax, dword ptr [esp + 0x34]
            mov esi, dword ptr [ebx + 8]
            movsx edx, word ptr [ebp + 0x28]
            add ecx, eax
            mov eax, dword ptr [esp + 0x20]
            imul eax, edx
            mov edx, dword ptr [esp + 0x38]
            add ecx, esi
            mov esi, dword ptr [ebp + 8]
            add eax, edx
            add eax, esi
            xor esi, esi
            test edi, edi
            jle L0051787e
    L00517859:
            mov dl, byte ptr [ecx + esi]
            test dl, dl
            je L00517876
            mov ebp, dword ptr [esp + 0x18]
            and edx, 0xff
            mov dx, word ptr [ebp + edx*2]
            mov ebp, dword ptr [esp + 0x14]
            mov word ptr [eax], dx
    L00517876:
            inc esi
            add eax, 2
            cmp esi, edi
            jl L00517859
    L0051787e:
            mov ecx, dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x30]
            inc ecx
            inc edx
            dec eax
            mov dword ptr [esp + 0x2c], ecx
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x30], eax
            jne L0051782b
    L0051789b:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
            sub esp, 0xc
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            test eax, eax
            mov word ptr [esp + 0x10], dx
            mov dword ptr [esp + 0x18], ebp
            jne L005178fb
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L005178fb
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L005178fb:
            mov ecx, dword ptr [gPalette_changed]
            mov ebx, dword ptr [esp + 0x38]
            test ecx, ecx
            je L00517915
            cmp dword ptr [gPalette_source], ebx
            je L005179a5
    L00517915:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov edi, eax
    L0051791c:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L0051795d
            dec ecx
            je L00517943
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L0051797f
    L00517943:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            jmp L00517975
    L0051795d:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 6
            and eax, 0x7c00
            and edx, 0x3e0
    L00517975:
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            or eax, ecx
    L0051797f:
            mov word ptr [edi], ax
            add esi, 4
            add edi, 2
            cmp esi, 0x400
            jl L0051791c
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebx
    L005179a5:
            mov edi, dword ptr [esp + 0x24]
            mov eax, dword ptr [eax + 8]
            mov ecx, dword ptr [esp + 0x28]
            mov esi, dword ptr [esp + 0x10]
            mov dx, word ptr [edi + 0x38]
            mov dword ptr [esp + 0x14], eax
            mov ax, word ptr [edi + 0x3a]
            add ecx, edx
            mov edx, dword ptr [esp + 0x2c]
            add edx, eax
            mov ax, word ptr [ebp + 0x38]
            add esi, eax
            mov ax, word ptr [ebp + 0x3a]
            mov dword ptr [esp + 0x10], esi
            mov esi, dword ptr [esp + 0x20]
            add esi, eax
            movsx eax, word ptr [esp + 0x34]
            test eax, eax
            jle L00517a82
            movsx ecx, cx
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x38], eax
            movsx ecx, word ptr [esp + 0x10]
            shl ecx, 1
            mov dword ptr [esp + 0x28], ecx
            movsx ebx, word ptr [esp + 0x30]
            movsx ecx, si
            mov dword ptr [esp + 0x34], ecx
            movsx ecx, dx
            mov dword ptr [esp + 0x30], ecx
    L00517a12:
            movsx edx, word ptr [edi + 0x28]
            imul ecx, edx
            mov eax, dword ptr [esp + 0x24]
            mov esi, dword ptr [edi + 8]
            movsx edx, word ptr [ebp + 0x28]
            add ecx, eax
            mov eax, dword ptr [esp + 0x34]
            imul eax, edx
            mov edx, dword ptr [esp + 0x28]
            add ecx, esi
            mov esi, dword ptr [ebp + 8]
            add eax, edx
            add eax, esi
            xor esi, esi
            test ebx, ebx
            jle L00517a65
    L00517a40:
            mov dl, byte ptr [ecx + esi]
            test dl, dl
            je L00517a5d
            mov ebp, dword ptr [esp + 0x14]
            and edx, 0xff
            mov dx, word ptr [ebp + edx*2]
            mov ebp, dword ptr [esp + 0x18]
            mov word ptr [eax], dx
    L00517a5d:
            inc esi
            add eax, 2
            cmp esi, ebx
            jl L00517a40
    L00517a65:
            mov ecx, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x38]
            inc ecx
            inc edx
            dec eax
            mov dword ptr [esp + 0x30], ecx
            mov dword ptr [esp + 0x34], edx
            mov dword ptr [esp + 0x38], eax
            jne L00517a12
    L00517a82:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x1c
            nop
            nop
            nop
            nop
            sub esp, 0x10
            mov eax, dword ptr [g16bit_palette]
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            push edi
            test eax, eax
            mov word ptr [esp + 0x10], dx
            mov dword ptr [esp + 0x14], ebp
            jne L00517adb
            push eax
            push eax
            push 0x100
            push 1
            push 5
            call BrPixelmapAllocate
            add esp, 0x14
            mov dword ptr [g16bit_palette], eax
            test eax, eax
            jne L00517adb
            push offset gFloat_sine_table+0x3a8
            push 0x5e
            call FatalError
            mov eax, dword ptr [g16bit_palette]
            add esp, 8
    L00517adb:
            mov ecx, dword ptr [gPalette_changed]
            mov ebx, dword ptr [esp + 0x40]
            test ecx, ecx
            je L00517af5
            cmp dword ptr [gPalette_source], ebx
            je L00517b8d
    L00517af5:
            mov eax, dword ptr [eax + 8]
            xor esi, esi
            mov edi, eax
    L00517afc:
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x2c]
            sub ecx, 4
            je L00517b45
            dec ecx
            je L00517b23
            push offset gFloat_sine_table+0x388
            call BrFailure
            add esp, 4
            xor eax, eax
            jmp L00517b67
    L00517b23:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 8
            shr edx, 5
            and eax, 0xf800
            and edx, 0x7e0
            shr ecx, 3
            or eax, edx
            and ecx, 0x1f
            jmp L00517b65
    L00517b45:
            mov ecx, dword ptr [eax + esi]
            mov eax, ecx
            mov edx, ecx
            shr eax, 9
            shr edx, 3
            and eax, 0x7c00
            and edx, 0x1f
            shr ecx, 6
            or eax, edx
            and ecx, 0x3e0
    L00517b65:
            or eax, ecx
    L00517b67:
            mov word ptr [edi], ax
            add esi, 4
            add edi, 2
            cmp esi, 0x400
            jl L00517afc
            mov eax, dword ptr [g16bit_palette]
            mov dword ptr [gPalette_changed], 1
            mov dword ptr [gPalette_source], ebx
    L00517b8d:
            mov ebx, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x2c]
            mov edi, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 8]
            mov cx, word ptr [ebx + 0x38]
            mov si, word ptr [ebx + 0x3a]
            add edx, ecx
            mov ecx, dword ptr [esp + 0x30]
            add ecx, esi
            mov si, word ptr [ebp + 0x38]
            add edi, esi
            mov esi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x10], edi
            mov di, word ptr [ebp + 0x3a]
            mov dword ptr [esp + 0x1c], eax
            xor eax, eax
            add esi, edi
            mov edi, dword ptr [esp + 0x38]
            test cx, cx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x2c], edx
            jge L00517bdd
            add edi, ecx
            sub esi, ecx
            xor ecx, ecx
    L00517bdd:
            test si, si
            jge L00517be8
            add edi, esi
            sub ecx, esi
            xor esi, esi
    L00517be8:
            mov bx, word ptr [ebx + 0x36]
            mov word ptr [esp + 0x38], bx
            movsx ebp, cx
            movsx ebx, di
            mov dword ptr [esp + 0x30], ebp
            add ebx, ebp
            mov ebp, dword ptr [esp + 0x38]
            and ebp, 0xffff
            cmp ebx, ebp
            jle L00517c11
            mov edi, dword ptr [esp + 0x38]
            sub edi, ecx
    L00517c11:
            mov ebx, dword ptr [esp + 0x14]
            movsx ecx, si
            mov bp, word ptr [ebx + 0x36]
            mov dword ptr [esp + 0x40], ecx
            mov word ptr [esp + 0x38], bp
            movsx ebp, di
            add ebp, ecx
            mov ecx, dword ptr [esp + 0x38]
            and ecx, 0xffff
            cmp ebp, ecx
            jle L00517c3e
            mov edi, dword ptr [esp + 0x38]
            sub edi, esi
    L00517c3e:
            test di, di
            jle L00517d7c
            mov ecx, dword ptr [esp + 0x34]
            test dx, dx
            jge L00517c66
            mov esi, dword ptr [esp + 0x10]
            add ecx, edx
            sub esi, edx
            xor edx, edx
            mov dword ptr [esp + 0x34], ecx
            mov dword ptr [esp + 0x10], esi
            mov dword ptr [esp + 0x2c], edx
    L00517c66:
            mov esi, dword ptr [esp + 0x28]
            movsx ebp, cx
            mov si, word ptr [esi + 0x34]
            mov word ptr [esp + 0x38], si
            movsx esi, dx
            add esi, ebp
            mov ebp, dword ptr [esp + 0x38]
            and ebp, 0xffff
            cmp esi, ebp
            jle L00517c93
            mov ecx, dword ptr [esp + 0x38]
            sub ecx, edx
            mov dword ptr [esp + 0x34], ecx
    L00517c93:
            movsx esi, di
            test esi, esi
            jle L00517d7c
            mov edi, dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x40], edi
            mov edi, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x38], edi
            mov dword ptr [esp + 0x30], esi
            jmp L00517cbc
    L00517cb4:
            mov edx, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [esp + 0x34]
    L00517cbc:
            mov edi, dword ptr [esp + 0x10]
            sar eax, 0x10
            add eax, edi
            test ax, ax
            jge L00517cd0
            add ecx, eax
            sub edx, eax
            xor eax, eax
    L00517cd0:
            mov di, word ptr [ebx + 0x34]
            movsx esi, ax
            movsx ebx, cx
            mov ebp, edi
            add ebx, esi
            and ebp, 0xffff
            cmp ebx, ebp
            jle L00517cec
            sub edi, eax
            mov ecx, edi
    L00517cec:
            test cx, cx
            jle L00517d49
            mov edi, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x14]
            movsx edx, dx
            movsx eax, word ptr [edi + 0x28]
            imul eax, dword ptr [esp + 0x38]
            mov ebp, dword ptr [edi + 8]
            mov edi, dword ptr [ebx + 8]
            add eax, ebp
            add eax, edx
            movsx edx, word ptr [ebx + 0x28]
            imul edx, dword ptr [esp + 0x40]
            add edx, edi
            lea edi, [edx + esi*2]
            xor edx, edx
            movsx esi, cx
            test esi, esi
            jle L00517d4d
            mov ebp, dword ptr [esp + 0x1c]
    L00517d2a:
            mov cl, byte ptr [eax + edx]
            test cl, cl
            je L00517d3f
            and ecx, 0xff
            mov cx, word ptr [ebp + ecx*2]
            mov word ptr [edi], cx
    L00517d3f:
            inc edx
            add edi, 2
            cmp edx, esi
            jl L00517d2a
            jmp L00517d4d
    L00517d49:
            mov ebx, dword ptr [esp + 0x14]
    L00517d4d:
            mov eax, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x3c]
            mov esi, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x40]
            mov ecx, dword ptr [esp + 0x30]
            add eax, edi
            inc esi
            inc edx
            dec ecx
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x38], esi
            mov dword ptr [esp + 0x40], edx
            mov dword ptr [esp + 0x30], ecx
            jne L00517cb4
    L00517d7c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x20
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
