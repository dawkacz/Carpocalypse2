/* Original assembly of GetALineWithNoPossibleService. loading1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00490f30
C2_NAKED char * C2_HOOK_FASTCALL GetALineWithNoPossibleService(FILE* pF, char* pS) {
    __asm {
            sub esp, 0x104
            push ebp
            push esi
            mov dword ptr [esp + 8], edx
            mov esi, ecx
            push edi
            push esi
            mov edx, 0x100
            lea ecx, [esp + 0x14]
            call PFfgets
            mov ebp, eax
            test ebp, ebp
            je L0049106e
            mov edi, 1
    L00490f5d:
            mov al, byte ptr [ebp]
            cmp al, 0x20
            je L00490f68
            cmp al, 9
            jne L00490f6b
    L00490f68:
            inc ebp
            jmp L00490f5d
    L00490f6b:
            mov ecx, esi
            call PFfgetc
            cmp eax, 0xd
            je L00490f6b
            cmp eax, 0xa
            je L00490f6b
            cmp eax, -1
            je L00490f8a
            mov edx, esi
            mov ecx, eax
            call PFungetc
    L00490f8a:
            _emit 0x39
        _emit 0x3d
        _emit 0x5c
        _emit 0x3c
        _emit 0x67
        _emit 0x00
            jle L00490fa7
            xor eax, eax
            push 0x107
            mov al, byte ptr [ebp]
            push eax
            call _isctype
            add esp, 8
            jmp L00490fbb
    L00490fa7:
            _emit 0x8b
        _emit 0x15
        _emit 0x50
        _emit 0x3a
        _emit 0x67
        _emit 0x00
            xor ecx, ecx
            mov cl, byte ptr [ebp]
            mov ax, word ptr [edx + ecx*2]
            and eax, 0x107
    L00490fbb:
            test eax, eax
            jne L0049100f
            mov al, byte ptr [ebp]
            cmp al, 0x2a
            je L0049100f
            cmp al, 0x2d
            je L0049100f
            cmp al, 0x2b
            je L0049100f
            cmp al, 0x2e
            je L0049100f
            cmp al, 0x21
            je L0049100f
            cmp al, 0x26
            je L0049100f
            cmp al, 0x7d
            je L0049100f
            cmp al, 0x7b
            je L0049100f
            cmp al, 0x7e
            je L0049100f
            cmp al, 0x28
            je L0049100f
            cmp al, 0x27
            je L0049100f
            cmp al, 0x22
            je L0049100f
            cmp al, 0x80
            jae L0049100f
            push esi
            mov edx, 0x100
            lea ecx, [esp + 0x14]
            call PFfgets
            mov ebp, eax
            test ebp, ebp
            jne L00490f5d
    L0049100f:
            test ebp, ebp
            je L0049106e
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            je L00491028
            cmp byte ptr [ecx + ebp - 1], 0xa
            je L0049102f
    L00491028:
            cmp byte ptr [ecx + ebp - 1], 0xd
            jne L00491035
    L0049102f:
            mov byte ptr [ecx + ebp - 1], 0
            dec ecx
    L00491035:
            test ecx, ecx
            je L00491040
            cmp byte ptr [ecx + ebp - 1], 0xa
            je L00491047
    L00491040:
            cmp byte ptr [ecx + ebp - 1], 0xd
            jne L0049104d
    L00491047:
            mov byte ptr [ecx + ebp - 1], 0
            dec ecx
    L0049104d:
            mov edi, dword ptr [esp + 0xc]
            inc ecx
            mov eax, ecx
            mov esi, ebp
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, ebp
            and ecx, 3
            rep movsb
            pop edi
            pop esi
            pop ebp
            add esp, 0x104
            ret
    L0049106e:
            mov ecx, dword ptr [esp + 0xc]
            pop edi
            mov eax, ebp
            pop esi
            mov byte ptr [ecx], 0
            pop ebp
            add esp, 0x104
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
