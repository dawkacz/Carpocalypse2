/* Original assembly of lexerAdvance. lexer.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052f5c0
void C2_NAKED C2_HOOK_STDCALL lexerAdvance(br_lexer* l) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            xor ebp, ebp
            push edi
            mov eax, dword ptr [esi]
            cmp eax, ebp
            je L0052f662
            mov edi, 0x1a
    L0052f5d9:
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, -1
            jne L0052f5f1
            cmp eax, ebp
            je L0052f658
            mov ecx, dword ptr [eax]
            push eax
            mov dword ptr [esi], ecx
            call BrResFree
            jmp L0052f655
    L0052f5f1:
            mov dl, byte ptr [esi + 0x14]
            test dl, dl
            je L0052f628
            movsx edx, dl
            cmp ecx, edx
            jne L0052f628
            push eax
            call dword ptr [eax + 0x10]
            mov eax, dword ptr [esi]
            add esp, 4
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, 0xa
            je L0052f658
    L0052f610:
            cmp ecx, -1
            je L0052f658
            push eax
            call dword ptr [eax + 0x10]
            mov eax, dword ptr [esi]
            add esp, 4
            mov ecx, dword ptr [eax + 0xc]
            cmp ecx, 0xa
            jne L0052f610
            jmp L0052f658
    L0052f628:
            cmp ecx, 0xa
            jne L0052f632
            inc dword ptr [eax + 8]
            jmp L0052f64f
    L0052f632:
            cmp ecx, 0x22
            je L0052f66c
            push ecx
            call BrIsSpace
            add esp, 4
            test eax, eax
            jne L0052f64f
            mov eax, dword ptr [esi]
            cmp dword ptr [eax + 0xc], edi
            jne L0052f6eb
    L0052f64f:
            mov eax, dword ptr [esi]
            push eax
            call dword ptr [eax + 0x10]
    L0052f655:
            add esp, 4
    L0052f658:
            mov eax, dword ptr [esi]
            cmp eax, ebp
            jne L0052f5d9
    L0052f662:
            mov dword ptr [esi + 4], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f66c:
            mov eax, dword ptr [esi + 0x28]
            xor edi, edi
            cmp eax, ebp
            jle L0052f6a3
    L0052f675:
            mov eax, dword ptr [esi]
            push eax
            call dword ptr [eax + 0x10]
            mov ecx, dword ptr [esi]
            add esp, 4
            mov eax, dword ptr [ecx + 0xc]
            cmp eax, 0x22
            je L0052f6a3
            cmp eax, 0xa
            je L0052f6a3
            cmp eax, -1
            je L0052f6a3
            mov edx, dword ptr [esi + 0x24]
            mov al, byte ptr [ecx + 0xc]
            mov byte ptr [edx + edi], al
            mov eax, dword ptr [esi + 0x28]
            inc edi
            cmp edi, eax
            jl L0052f675
    L0052f6a3:
            mov eax, dword ptr [esi]
            cmp dword ptr [eax + 0xc], 0x22
            je L0052f6c7
            push eax
            mov dword ptr [esi + 4], 1
            mov dword ptr [esi + 8], 0x66c6f8
            call dword ptr [eax + 0x10]
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f6c7:
            mov ecx, dword ptr [esi + 0x24]
            mov byte ptr [edi + ecx], 0
            mov edx, dword ptr [esi + 0x24]
            mov dword ptr [esi + 8], edx
            mov dword ptr [esi + 4], 3
            mov esi, dword ptr [esi]
            push esi
            call dword ptr [esi + 0x10]
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f6eb:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0xc]
            push ecx
            call BrIsAlpha
            add esp, 4
            mov ebx, 0x5f
            test eax, eax
            jne L0052f80f
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edx + 0xc]
            cmp eax, ebx
            je L0052f80f
            push eax
            call BrIsDigit
            add esp, 4
            test eax, eax
            je L0052f7c9
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x24]
            mov dl, byte ptr [eax + 0xc]
            mov byte ptr [ecx], dl
            mov eax, dword ptr [esi]
            push eax
            call dword ptr [eax + 0x10]
            mov eax, dword ptr [esi + 0x28]
            add esp, 4
            mov edi, 1
            dec eax
            cmp eax, edi
            jle L0052f780
    L0052f744:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 0xc]
            add ecx, -0x2e
            cmp ecx, 0x4a
            ja L0052f780
            xor edx, edx
            mov dl, byte ptr [ecx + 0x52f904]
            jmp dword ptr [edx*4 + 0x52f8e8]
            mov ebp, 1
            mov ecx, dword ptr [esi + 0x24]
            mov dl, byte ptr [eax + 0xc]
            mov byte ptr [edi + ecx], dl
            mov eax, dword ptr [esi]
            push eax
            call dword ptr [eax + 0x10]
            mov eax, dword ptr [esi + 0x28]
            add esp, 4
            inc edi
            dec eax
            cmp edi, eax
            jl L0052f744
    L0052f780:
            mov ecx, dword ptr [esi + 0x24]
            push 0
            test ebp, ebp
            mov byte ptr [edi + ecx], 0
            je L0052f7aa
            mov edx, dword ptr [esi + 0x24]
            push edx
            call BrStrToF
            fstp dword ptr [esi + 8]
            add esp, 8
            mov dword ptr [esi + 4], 5
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f7aa:
            mov eax, dword ptr [esi + 0x24]
            push 0
            push eax
            call BrStrToL
            add esp, 0xc
            mov dword ptr [esi + 8], eax
            mov dword ptr [esi + 4], 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f7c9:
            mov ecx, dword ptr [esi]
            mov edx, dword ptr [ecx + 0xc]
            push edx
            call BrIsPrint
            add esp, 4
            test eax, eax
            je L0052f7f1
            mov eax, dword ptr [esi]
            push eax
            mov ecx, dword ptr [eax + 0xc]
            mov dword ptr [esi + 4], ecx
            call dword ptr [eax + 0x10]
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f7f1:
            mov dword ptr [esi + 4], 1
            mov dword ptr [esi + 8], 0x66c70c
            mov esi, dword ptr [esi]
            push esi
            call dword ptr [esi + 0x10]
            add esp, 4
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f80f:
            mov edx, dword ptr [esi]
            mov eax, dword ptr [esi + 0x24]
            mov edi, 1
            mov cl, byte ptr [edx + 0xc]
            mov byte ptr [eax], cl
            mov edx, dword ptr [esi + 0x28]
            dec edx
            cmp edx, edi
            jle L0052f86f
    L0052f826:
            mov eax, dword ptr [esi]
            push eax
            call dword ptr [eax + 0x10]
            mov eax, dword ptr [esi]
            add esp, 4
            mov ecx, dword ptr [eax + 0xc]
            push ecx
            call BrIsAlpha
            add esp, 4
            test eax, eax
            jne L0052f85a
            mov edx, dword ptr [esi]
            mov eax, dword ptr [edx + 0xc]
            push eax
            call BrIsDigit
            add esp, 4
            test eax, eax
            jne L0052f85a
            mov ecx, dword ptr [esi]
            cmp dword ptr [ecx + 0xc], ebx
            jne L0052f86f
    L0052f85a:
            mov edx, dword ptr [esi]
            mov eax, dword ptr [esi + 0x24]
            inc edi
            mov cl, byte ptr [edx + 0xc]
            mov byte ptr [edi + eax - 1], cl
            mov edx, dword ptr [esi + 0x28]
            dec edx
            cmp edi, edx
            jl L0052f826
    L0052f86f:
            mov eax, dword ptr [esi + 0x24]
            mov byte ptr [edi + eax], 0
            mov eax, dword ptr [esi + 0x10]
            mov ecx, dword ptr [esi + 0x24]
            xor edi, edi
            cmp eax, ebp
            mov dword ptr [esi + 8], ecx
            jle L0052f8d1
    L0052f885:
            mov edx, dword ptr [esi + 0xc]
            mov ecx, dword ptr [esi + 0x24]
            mov eax, dword ptr [edx + edi*8]
            mov bl, byte ptr [ecx]
            mov dl, byte ptr [eax]
            cmp dl, bl
            jne L0052f8a4
            push ecx
            push eax
            call BrStrICmp
            add esp, 8
            test eax, eax
            je L0052f8c0
    L0052f8a4:
            mov eax, dword ptr [esi + 0x10]
            inc edi
            cmp edi, eax
            jl L0052f885
            mov edx, dword ptr [esi + 0x24]
            mov dword ptr [esi + 4], 2
            mov dword ptr [esi + 8], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f8c0:
            mov eax, dword ptr [esi + 0xc]
            mov ecx, dword ptr [eax + edi*8 + 4]
            mov dword ptr [esi + 4], ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L0052f8d1:
            mov edx, dword ptr [esi + 0x24]
            mov dword ptr [esi + 4], 2
            mov dword ptr [esi + 8], edx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
            lea ecx, [ecx]
            _emit 0x60
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x80
            _emit 0xf7
            _emit 0x52
            _emit 0x00
            _emit 0x00
            _emit 0x06
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x01
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x02
            _emit 0x02
            _emit 0x02
            _emit 0x02
            _emit 0x02
            _emit 0x02
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x03
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x04
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x06
            _emit 0x05
            _emit 0x90
    }
}
