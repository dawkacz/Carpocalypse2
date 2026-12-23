/* Original assembly of ScalePedPersonality. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040bb20
void C2_NAKED C2_HOOK_FASTCALL ScalePedPersonality(tPed_personality* pPersonality, int pIndex, br_scalar* pScale, int pMode) {
    __asm {
            sub esp, 0x30
            push ebx
            push ebp
            mov ebx, ecx
            push esi
            cmp edx, -1
            push edi
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x10], ebx
            jne L0040bb40
            mov eax, dword ptr [ebx + 0x28]
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x29]
            jmp L0040bb43
    L0040bb40:
            lea ecx, [edx + 1]
    L0040bb43:
            mov eax, edx
            inc eax
            neg eax
            sbb eax, eax
            and eax, edx
            cmp eax, ecx
            jge L0040be3d
            lea edx, [eax + eax*2]
            lea esi, [eax + edx*4]
            lea edx, [eax + eax*2]
            shl esi, 2
            lea edx, [edx + edx*4]
            mov dword ptr [esp + 0x18], esi
            shl edx, 2
            sub ecx, eax
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x30], ecx
    L0040bb74:
            mov ecx, dword ptr [ebx + 0x2c]
            mov eax, edx
            add eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ebx + 0x28]
            mov ecx, dword ptr [eax + 0x3c]
            mov edi, dword ptr [ecx + esi + 0x2c]
            test edi, edi
            je L0040bbd8
            mov ebx, dword ptr [esp + 0x44]
            lea edx, [esp + 0x34]
            add edi, 0x34
            lea esi, [esp + 0x34]
            sub ebx, edx
            mov dword ptr [esp + 0x1c], 3
    L0040bba6:
            mov ecx, dword ptr [edi]
            mov ebp, 3
            mov eax, ecx
            cdq
            idiv ebp
            mov eax, dword ptr [ebx + esi]
            cmp ecx, ebp
            mov dword ptr [esp + edx*4 + 0x34], eax
            jl L0040bbc3
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
    L0040bbc3:
            mov eax, dword ptr [esp + 0x1c]
            add edi, 4
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L0040bba6
            mov ebx, dword ptr [esp + 0x10]
    L0040bbd8:
            mov ebp, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x20], 2
            mov dword ptr [esp + 0x1c], ebp
    L0040bbe8:
            xor edi, edi
    L0040bbea:
            mov edx, dword ptr [ebp]
            test edx, edx
            je L0040bc4a
            mov eax, dword ptr [edx + 8]
            xor esi, esi
            cmp word ptr [edx + 0x10], si
            jbe L0040bc36
    L0040bbfc:
            _emit 0xd9
        _emit 0x00
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x34]
            fxch st(1)
            fmul dword ptr [eax + 4]
            fxch st(2)
            fmul dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            lea ecx, [eax + 8]
            xor ebx, ebx
            fxch st(1)
            fstp dword ptr [eax + 4]
            inc esi
            add eax, 0x28
            _emit 0xd9
        _emit 0x19
            mov bx, word ptr [edx + 0x10]
            cmp esi, ebx
            jl L0040bbfc
            mov ebx, dword ptr [esp + 0x10]
    L0040bc36:
            push 1
            push edx
            call BrModelUpdate
            add esp, 8
            inc edi
            add ebp, 8
            cmp edi, 4
            jl L0040bbea
    L0040bc4a:
            mov ebp, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x20]
            add ebp, 4
            dec eax
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x20], eax
            jne L0040bbe8
            mov ecx, dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [ecx + 0x20]
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [ecx + 0x24]
            fxch st(1)
            fmul dword ptr [ecx + 0x28]
            fxch st(2)
            fstp dword ptr [ecx + 0x20]
            lea eax, [ecx + 0x20]
            mov ecx, dword ptr [esp + 0x24]
            cmp ecx, -1
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            jne L0040bd3a
            mov edx, dword ptr [ebx + 0x28]
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [edx + 0x3c]
            mov al, byte ptr [eax + ecx + 0x28]
            test al, al
            jl L0040be18
            movsx eax, al
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            mov edi, dword ptr [ecx + eax*4 + 0x2c]
            test edi, edi
            je L0040bd0a
            mov ebp, dword ptr [esp + 0x44]
            lea ecx, [esp + 0x34]
            add edi, 0x34
            lea esi, [esp + 0x34]
            sub ebp, ecx
            mov dword ptr [esp + 0x20], 3
    L0040bcd8:
            mov ecx, dword ptr [edi]
            mov ebx, 3
            mov eax, ecx
            cdq
            idiv ebx
            mov eax, dword ptr [esi + ebp]
            cmp ecx, ebx
            mov dword ptr [esp + edx*4 + 0x34], eax
            jl L0040bcf5
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
    L0040bcf5:
            mov eax, dword ptr [esp + 0x20]
            add edi, 4
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x20], eax
            jne L0040bcd8
            mov ebx, dword ptr [esp + 0x10]
    L0040bd0a:
            mov ecx, dword ptr [esp + 0x14]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            fld dword ptr [ecx + 0x2c]
            fmul dword ptr [esp + 0x34]
            fxch st(2)
            fmul dword ptr [ecx + 0x30]
            fxch st(1)
            fmul dword ptr [ecx + 0x34]
            fxch st(2)
            fstp dword ptr [ecx + 0x2c]
            lea eax, [ecx + 0x2c]
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            jmp L0040be18
    L0040bd3a:
            mov eax, dword ptr [ebx + 0x28]
            mov edx, dword ptr [ebx + 0x2c]
            xor ecx, ecx
            cmp byte ptr [eax + 0x29], cl
            mov dword ptr [esp + 0x1c], ecx
            jbe L0040be18
            add edx, 0x34
            mov dword ptr [esp + 0x14], ecx
            mov dword ptr [esp + 0x28], edx
    L0040bd5a:
            mov eax, dword ptr [eax + 0x3c]
            mov ecx, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x24]
            movsx ecx, byte ptr [ecx + eax + 0x28]
            cmp ecx, esi
            jne L0040bded
            lea esi, [ecx + ecx*2]
            lea ecx, [ecx + esi*4]
            mov edi, dword ptr [eax + ecx*4 + 0x2c]
            test edi, edi
            je L0040bdcb
            mov ebx, dword ptr [esp + 0x44]
            lea edx, [esp + 0x34]
            add edi, 0x34
            lea esi, [esp + 0x34]
            sub ebx, edx
            mov dword ptr [esp + 0x20], 3
    L0040bd95:
            mov ecx, dword ptr [edi]
            mov ebp, 3
            mov eax, ecx
            cdq
            idiv ebp
            mov eax, dword ptr [esi + ebx]
            cmp ecx, ebp
            mov dword ptr [esp + edx*4 + 0x34], eax
            jl L0040bdb2
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
    L0040bdb2:
            mov eax, dword ptr [esp + 0x20]
            add edi, 4
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x20], eax
            jne L0040bd95
            mov ebx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x28]
    L0040bdcb:
            fld dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x3c]
            _emit 0xd8
        _emit 0x0a
            fxch st(2)
            fmul dword ptr [edx - 8]
            fxch st(1)
            fmul dword ptr [edx - 4]
            fxch st(1)
            fstp dword ptr [edx - 8]
            fstp dword ptr [edx - 4]
            _emit 0xd9
        _emit 0x1a
    L0040bded:
            mov eax, dword ptr [esp + 0x14]
            mov esi, dword ptr [esp + 0x1c]
            add eax, 0x34
            xor ecx, ecx
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ebx + 0x28]
            inc esi
            add edx, 0x3c
            mov cl, byte ptr [eax + 0x29]
            mov dword ptr [esp + 0x1c], esi
            cmp esi, ecx
            mov dword ptr [esp + 0x28], edx
            jl L0040bd5a
    L0040be18:
            mov edx, dword ptr [esp + 0x2c]
            mov esi, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x30]
            add edx, 0x3c
            add esi, 0x34
            dec eax
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x18], esi
            mov dword ptr [esp + 0x30], eax
            jne L0040bb74
    L0040be3d:
            mov eax, dword ptr [esp + 0x48]
            test eax, eax
            je L0040bed6
            mov edx, dword ptr [ebx + 0x28]
            xor ecx, ecx
            mov al, byte ptr [edx + 0x28]
            test al, al
            jbe L0040be7a
            xor edx, edx
    L0040be57:
            mov eax, dword ptr [ebx + 0x30]
            mov esi, dword ptr [esp + 0x44]
            inc ecx
            _emit 0xd9
        _emit 0x06
            fmul dword ptr [edx + eax + 4]
            lea eax, [edx + eax + 4]
            add edx, 0xc
            _emit 0xd9
        _emit 0x18
            mov esi, dword ptr [ebx + 0x28]
            xor eax, eax
            mov al, byte ptr [esi + 0x28]
            cmp ecx, eax
            jl L0040be57
    L0040be7a:
            mov eax, dword ptr [esp + 0x44]
            fld dword ptr [ebx + 0x34]
            _emit 0xd8
        _emit 0x08
            fstp dword ptr [ebx + 0x34]
            fld dword ptr [eax + 4]
            fmul dword ptr [ebx + 0x38]
            fstp dword ptr [ebx + 0x38]
            fld dword ptr [eax + 8]
            fmul dword ptr [ebx + 0x3c]
            fstp dword ptr [ebx + 0x3c]
            fld dword ptr [ebx + 0x40]
            _emit 0xd8
        _emit 0x08
            fld dword ptr [ebx + 0x44]
            fld dword ptr [ebx + 0x48]
            fxch st(2)
            fstp dword ptr [ebx + 0x40]
            fmul dword ptr [eax + 4]
            fstp dword ptr [ebx + 0x44]
            fmul dword ptr [eax + 8]
            fstp dword ptr [ebx + 0x48]
            _emit 0xd9
        _emit 0x00
            fmul dword ptr [ebx + 0x4c]
            fmul dword ptr [eax + 8]
            fmul dword ptr [eax + 4]
            fstp dword ptr [ebx + 0x4c]
            _emit 0xd9
        _emit 0x00
            fadd dword ptr [eax + 8]
            fadd dword ptr [eax + 4]
            fmul dword ptr [ebx + 0x60]
            fmul dword ptr [gMatchFloat_005893b0]
            fstp dword ptr [ebx + 0x60]
    L0040bed6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x30
            ret 8
    }
}
