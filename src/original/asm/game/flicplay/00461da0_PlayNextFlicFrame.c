/* Original assembly of PlayNextFlicFrame. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00461da0
int C2_NAKED C2_HOOK_FASTCALL PlayNextFlicFrame(tFlic_descriptor* pFlic_info) {
    __asm {
            sub esp, 0x20
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, ecx
            call PossibleService
            mov ecx, ebp
            call MemReadU32
            mov ecx, ebp
            mov ebx, eax
            call MemReadU16
            mov si, ax
            mov ecx, ebp
            and esi, 0xffff
            call MemReadU16
            mov di, ax
            mov edx, 8
            and edi, 0xffff
            mov ecx, ebp
            mov dword ptr [esp + 0x2c], edi
            call MemSkipBytes
            cmp esi, 0xf1fa
            jne L00462296
            test edi, edi
            mov dword ptr [esp + 0x20], 0
            jle L004622ae
    L00461e03:
            mov ecx, ebp
            call MemReadU32
            mov ecx, ebp
            mov esi, eax
            call MemReadU16
            and eax, 0xffff
            add eax, -4
            cmp eax, 0xe
            ja L0046226c
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x46237c]
            jmp dword ptr [ecx*4 + 0x462358]
            mov ecx, ebp
            mov dword ptr [esp + 0x18], 0
            call MemReadU16
            and eax, 0xffff
            jle L00462276
            mov dword ptr [esp + 0x1c], eax
    L00461e51:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov esi, eax
            call MemReadU8
            and eax, 0xff
            mov ecx, eax
            mov dword ptr [esp + 0x14], ecx
            jne L00461e7c
            mov ecx, 0x100
            mov dword ptr [esp + 0x14], ecx
    L00461e7c:
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [gPalette_pixels]
            add eax, esi
            test ecx, ecx
            mov dword ptr [esp + 0x18], eax
            lea esi, [edx + eax*4]
            jle L00461ec6
            mov edi, dword ptr [esp + 0x14]
    L00461e97:
            mov ecx, ebp
            call MemReadU8
            mov ecx, ebp
            mov bl, al
            call MemReadU8
            mov ecx, ebp
            mov byte ptr [esp + 0x13], al
            call MemReadU8
            mov byte ptr [esi], al
            mov al, byte ptr [esp + 0x13]
            inc esi
            mov byte ptr [esi], al
            inc esi
            mov byte ptr [esi], bl
            inc esi
            mov byte ptr [esi], 0
            inc esi
            dec edi
            jne L00461e97
    L00461ec6:
            mov eax, dword ptr [gPalette_fuck_prevention]
            test eax, eax
            jne L00461ee3
            mov ecx, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x18]
            push ecx
            mov ecx, dword ptr [gPalette]
            call DRSetPaletteEntries
    L00461ee3:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L00461e51
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov ecx, ebp
            test eax, eax
            je L00462043
            call MemReadU16
            mov edx, dword ptr [ebp + 0x38]
            mov di, ax
            mov eax, dword ptr [ebp + 0x28]
            and edi, 0xffff
            movsx ebx, word ptr [edx + 0x28]
            mov dword ptr [esp + 0x24], edi
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], 0
            jle L00462276
    L00461f38:
            mov esi, dword ptr [esp + 0x14]
            mov ecx, ebp
            call MemReadS16
            movsx eax, ax
            test eax, eax
            jge L00461f58
            mov ecx, ebx
            imul ecx, eax
            mov eax, esi
            sub eax, ecx
            jmp L0046202e
    L00461f58:
            jle L0046201f
            mov dword ptr [esp + 0x1c], eax
    L00461f62:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov edi, eax
            call MemReadS8
            movsx ecx, al
            mov eax, edi
            cdq
            sub eax, edx
            sar eax, 1
            test ecx, ecx
            lea esi, [esi + eax*2]
            jl L00461fb1
            jle L00462008
            mov edx, ecx
    L00461f8c:
            mov eax, dword ptr [ebp]
            mov cl, byte ptr [eax]
            inc eax
            test cl, cl
            mov dword ptr [ebp], eax
            je L00461f9b
            mov byte ptr [esi], cl
    L00461f9b:
            mov eax, dword ptr [ebp]
            inc esi
            mov cl, byte ptr [eax]
            inc eax
            test cl, cl
            mov dword ptr [ebp], eax
            je L00461fab
            mov byte ptr [esi], cl
    L00461fab:
            inc esi
            dec edx
            jne L00461f8c
            jmp L00462008
    L00461fb1:
            mov eax, dword ptr [ebp]
            mov dl, byte ptr [eax]
            inc eax
            mov dword ptr [ebp], eax
            mov bl, byte ptr [eax]
            inc eax
            test dl, dl
            mov dword ptr [ebp], eax
            je L00461ff1
            test bl, bl
            je L00461ff1
            mov ax, word ptr [eax - 2]
            mov edx, ecx
            neg edx
            test edx, edx
            jle L00462008
            mov bx, ax
            mov ecx, edx
            shl ebx, 0x10
            mov bx, ax
            mov edi, esi
            mov eax, ebx
            lea esi, [esi + edx*2]
            shr ecx, 1
            rep stosd
            adc ecx, ecx
            rep stosw
            jmp L00462008
    L00461ff1:
            neg ecx
            test ecx, ecx
            jle L00462008
    L00461ff7:
            test dl, dl
            je L00461ffd
            mov byte ptr [esi], dl
    L00461ffd:
            inc esi
            test bl, bl
            je L00462004
            mov byte ptr [esi], bl
    L00462004:
            inc esi
            dec ecx
            jne L00461ff7
    L00462008:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L00461f62
            mov edi, dword ptr [esp + 0x24]
            mov ebx, dword ptr [esp + 0x28]
    L0046201f:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            add eax, ebx
            mov dword ptr [esp + 0x18], ecx
    L0046202e:
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x18]
            cmp eax, edi
            jl L00461f38
            jmp L00462276
    L00462043:
            call MemReadU16
            mov edx, dword ptr [ebp + 0x38]
            mov di, ax
            mov eax, dword ptr [ebp + 0x28]
            and edi, 0xffff
            movsx ebx, word ptr [edx + 0x28]
            mov dword ptr [esp + 0x28], edi
            mov dword ptr [esp + 0x24], ebx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], 0
            jle L00462276
    L00462075:
            mov esi, dword ptr [esp + 0x14]
            mov ecx, ebp
            call MemReadS16
            movsx eax, ax
            test eax, eax
            jge L00462095
            mov ecx, ebx
            imul ecx, eax
            mov eax, esi
            sub eax, ecx
            jmp L00462133
    L00462095:
            jle L00462124
            mov dword ptr [esp + 0x1c], eax
    L0046209f:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov edi, eax
            call MemReadS8
            movsx ecx, al
            mov eax, edi
            cdq
            sub eax, edx
            sar eax, 1
            test ecx, ecx
            lea esi, [esi + eax*2]
            jl L004620e2
            jle L00462111
    L004620c7:
            mov edx, dword ptr [ebp]
            add esi, 2
            mov ax, word ptr [edx]
            mov word ptr [esi - 2], ax
            mov edx, dword ptr [ebp]
            add edx, 2
            dec ecx
            mov dword ptr [ebp], edx
            jne L004620c7
            jmp L00462111
    L004620e2:
            mov edx, dword ptr [ebp]
            mov ax, word ptr [edx]
            add edx, 2
            mov dword ptr [ebp], edx
            mov edx, ecx
            neg edx
            test edx, edx
            jle L00462111
            mov bx, ax
            mov ecx, edx
            shl ebx, 0x10
            mov bx, ax
            mov edi, esi
            mov eax, ebx
            lea esi, [esi + edx*2]
            shr ecx, 1
            rep stosd
            adc ecx, ecx
            rep stosw
    L00462111:
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L0046209f
            mov edi, dword ptr [esp + 0x28]
            mov ebx, dword ptr [esp + 0x24]
    L00462124:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x14]
            inc ecx
            add eax, ebx
            mov dword ptr [esp + 0x18], ecx
    L00462133:
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [esp + 0x18]
            cmp eax, edi
            jl L00462075
            jmp L00462276
            mov ecx, ebp
            mov dword ptr [esp + 0x18], 0
            call MemReadU16
            and eax, 0xffff
            jle L00462276
            mov ebx, dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x14], eax
    L0046216a:
            mov ecx, ebp
            call MemReadU8
            and eax, 0xff
            mov ecx, ebp
            mov esi, eax
            call MemReadU8
            and eax, 0xff
            mov edi, eax
            mov dword ptr [esp + 0x1c], edi
            jne L00462195
            mov edi, 0x100
            mov dword ptr [esp + 0x1c], edi
    L00462195:
            mov ecx, dword ptr [gPalette_pixels]
            add ebx, esi
            test edi, edi
            mov dword ptr [esp + 0x18], ebx
            lea esi, [ecx + ebx*4]
            jle L004621e8
    L004621a8:
            mov ecx, ebp
            call MemReadU8
            mov bl, al
            mov ecx, ebp
            shl bl, 2
            call MemReadU8
            shl al, 2
            mov ecx, ebp
            mov byte ptr [esp + 0x13], al
            call MemReadU8
            mov dl, byte ptr [esp + 0x13]
            shl al, 2
            mov byte ptr [esi], al
            inc esi
            mov byte ptr [esi], dl
            inc esi
            mov byte ptr [esi], bl
            inc esi
            mov byte ptr [esi], 0
            inc esi
            dec edi
            jne L004621a8
            mov edi, dword ptr [esp + 0x1c]
            mov ebx, dword ptr [esp + 0x18]
    L004621e8:
            mov eax, dword ptr [gPalette_fuck_prevention]
            test eax, eax
            jne L004621ff
            mov ecx, dword ptr [gPalette]
            push edi
            mov edx, ebx
            call DRSetPaletteEntries
    L004621ff:
            mov eax, dword ptr [esp + 0x14]
            dec eax
            mov dword ptr [esp + 0x14], eax
            jne L0046216a
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov edx, esi
            test eax, eax
            mov ecx, ebp
            je L00462224
            call DoDifferenceTrans
            jmp L00462276
    L00462224:
            call DoDifferenceX
            jmp L00462276
            mov edx, esi
            mov ecx, ebp
            call DoBlack
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov edx, esi
            test eax, eax
            mov ecx, ebp
            je L0046224a
            call DoRunLengthTrans
            jmp L00462276
    L0046224a:
            call DoRunLengthX
            jmp L00462276
            mov eax, dword ptr [gTransparency_on]
            mov edx, esi
            test eax, eax
            mov ecx, ebp
            je L00462265
            call DoUncompressedTrans
            jmp L00462276
    L00462265:
            call DoUncompressed
            jmp L00462276
    L0046226c:
            lea edx, [esi - 6]
            mov ecx, ebp
            call MemSkipBytes
    L00462276:
            mov eax, dword ptr [ebp]
            mov ecx, dword ptr [esp + 0x2c]
            inc eax
            and al, 0xfe
            mov dword ptr [ebp], eax
            mov eax, dword ptr [esp + 0x20]
            inc eax
            cmp eax, ecx
            mov dword ptr [esp + 0x20], eax
            jl L00461e03
            jmp L004622ae
    L00462296:
            lea edx, [ebx - 0x10]
            mov ecx, ebp
            call MemSkipBytes
            mov ecx, dword ptr [ebp + 0x4c]
            mov eax, dword ptr [ebp + 0x50]
            inc ecx
            dec eax
            mov dword ptr [ebp + 0x4c], ecx
            mov dword ptr [ebp + 0x50], eax
    L004622ae:
            mov edx, dword ptr [ebp + 0x50]
            mov ecx, dword ptr [ebp + 0x4c]
            inc edx
            dec ecx
            mov dword ptr [ebp + 0x4c], ecx
            mov ecx, 0
            sete cl
            mov esi, ecx
            mov dword ptr [ebp + 0x50], edx
            test esi, esi
            mov dword ptr [esp + 0x2c], esi
            je L004622de
            mov eax, dword ptr [gTranslation_count]
            test eax, eax
            je L004622de
            mov ecx, ebp
            call DrawTranslations
    L004622de:
            mov eax, dword ptr [ebp + 0x68]
            test eax, eax
            je L0046234e
            mov eax, dword ptr [ebp + 0x60]
            test eax, eax
            je L0046234e
            mov esi, dword ptr [ebp]
            mov edi, dword ptr [ebp + 4]
            mov ecx, dword ptr [ebp + 0x64]
            mov eax, esi
            sub eax, edi
            sub ecx, eax
            mov edx, ecx
            shr ecx, 2
            rep movsd
            mov ecx, edx
            and ecx, 3
            rep movsb
            mov edi, dword ptr [ebp + 0x64]
            mov ecx, dword ptr [ebp + 0x60]
            mov esi, dword ptr [ebp + 4]
            sub edi, eax
            mov dword ptr [ebp + 0x64], edi
            mov ebx, edi
            cmp eax, ecx
            mov dword ptr [ebp], esi
            mov edi, ecx
            jge L00462324
            mov edi, eax
    L00462324:
            test edi, edi
            je L0046233a
            mov eax, dword ptr [ebp + 0x68]
            mov edx, 1
            push eax
            push edi
            lea ecx, [ebx + esi]
            call PFfread
    L0046233a:
            mov ecx, dword ptr [ebp + 0x64]
            mov eax, dword ptr [ebp + 0x60]
            mov esi, dword ptr [esp + 0x2c]
            add ecx, edi
            sub eax, edi
            mov dword ptr [ebp + 0x64], ecx
            mov dword ptr [ebp + 0x60], eax
    L0046234e:
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret
            _emit 0x33
            _emit 0x1e
            _emit 0x46
            _emit 0x00
            _emit 0xf7
            _emit 0x1e
            _emit 0x46
            _emit 0x00
            _emit 0x48
            _emit 0x21
            _emit 0x46
            _emit 0x00
            _emit 0x10
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x2b
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x36
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x51
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x6c
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x6c
            _emit 0x22
            _emit 0x46
            _emit 0x00
            _emit 0x00
            _emit 0x08
            _emit 0x08
            _emit 0x01
            _emit 0x08
            _emit 0x08
            _emit 0x08
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x08
            _emit 0x05
            _emit 0x06
            _emit 0x08
            _emit 0x07
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
