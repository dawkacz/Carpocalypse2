/* Original assembly of ScalePedForm. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040bee0
void C2_NAKED C2_HOOK_FASTCALL ScalePedForm(tPed_form* pForm, int pIndex, br_scalar* pScale, int pMode) {
    __asm {
            sub esp, 0x34
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            cmp edx, -1
            push edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x28], ebp
            jne L0040bf01
            xor eax, eax
            mov al, byte ptr [ebp + 0x29]
            mov dword ptr [esp + 0x24], eax
            jmp L0040bf08
    L0040bf01:
            lea ecx, [edx + 1]
            mov dword ptr [esp + 0x24], ecx
    L0040bf08:
            mov ecx, edx
            mov eax, dword ptr [esp + 0x24]
            inc ecx
            neg ecx
            sbb ecx, ecx
            and ecx, edx
            cmp ecx, eax
            mov dword ptr [esp + 0x1c], ecx
            jge L0040c296
            lea eax, [ecx + ecx*2]
            lea edx, [ecx + ecx*2]
            lea eax, [eax + eax*4]
            lea ecx, [ecx + edx*4]
            shl eax, 2
            shl ecx, 2
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x18], ecx
    L0040bf3b:
            mov eax, dword ptr [ebp + 0x3c]
            add ecx, eax
            mov eax, dword ptr [ecx + 0x30]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            je L0040bfd0
            mov edi, dword ptr [ecx + 0x2c]
            test edi, edi
            je L0040bfa9
            mov eax, dword ptr [esp + 0x48]
            lea ecx, [esp + 0x38]
            add edi, 0x34
            sub eax, ecx
            lea esi, [esp + 0x38]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x2c], 3
    L0040bf73:
            mov ecx, dword ptr [edi]
            mov ebx, 3
            mov eax, ecx
            cdq
            idiv ebx
            mov eax, dword ptr [esp + 0x14]
            cmp ecx, ebx
            mov eax, dword ptr [eax + esi]
            mov dword ptr [esp + edx*4 + 0x38], eax
            jl L0040bf94
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
    L0040bf94:
            mov eax, dword ptr [esp + 0x2c]
            add edi, 4
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x2c], eax
            jne L0040bf73
            mov eax, dword ptr [esp + 0x10]
    L0040bfa9:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [eax + 8]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [eax + 0xc]
            fxch st(1)
            fmul dword ptr [eax + 0x10]
            fxch st(2)
            fstp dword ptr [eax + 8]
            add eax, 8
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
    L0040bfd0:
            cmp dword ptr [esp + 0x30], -1
            jne L0040c084
            mov ecx, dword ptr [ebp + 0x3c]
            mov eax, dword ptr [esp + 0x18]
            mov edx, dword ptr [eax + ecx + 0x30]
            test edx, edx
            mov dword ptr [esp + 0x10], edx
            je L0040c162
            movsx eax, byte ptr [eax + ecx + 0x28]
            lea esi, [eax + eax*2]
            lea eax, [eax + esi*4]
            mov edi, dword ptr [ecx + eax*4 + 0x2c]
            test edi, edi
            je L0040c058
            mov eax, dword ptr [esp + 0x48]
            lea ecx, [esp + 0x38]
            add edi, 0x34
            sub eax, ecx
            lea esi, [esp + 0x38]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x2c], 3
    L0040c022:
            mov ecx, dword ptr [edi]
            mov ebx, 3
            mov eax, ecx
            cdq
            idiv ebx
            mov eax, dword ptr [esp + 0x14]
            cmp ecx, ebx
            mov eax, dword ptr [esi + eax]
            mov dword ptr [esp + edx*4 + 0x38], eax
            jl L0040c043
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
    L0040c043:
            mov eax, dword ptr [esp + 0x2c]
            add edi, 4
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x2c], eax
            jne L0040c022
            mov edx, dword ptr [esp + 0x10]
    L0040c058:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [edx + 0x14]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [edx + 0x18]
            fxch st(1)
            fmul dword ptr [edx + 0x1c]
            fxch st(2)
            fstp dword ptr [edx + 0x14]
            lea eax, [edx + 0x14]
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            jmp L0040c162
    L0040c084:
            mov al, byte ptr [ebp + 0x29]
            xor edx, edx
            test al, al
            mov dword ptr [esp + 0x10], edx
            jbe L0040c162
            mov dword ptr [esp + 0x14], edx
    L0040c099:
            mov ecx, dword ptr [ebp + 0x3c]
            mov esi, dword ptr [esp + 0x30]
            movsx eax, byte ptr [edx + ecx + 0x28]
            cmp eax, esi
            jne L0040c145
            mov esi, dword ptr [edx + ecx + 0x30]
            test esi, esi
            mov dword ptr [esp + 0x34], esi
            je L0040c145
            lea edi, [eax + eax*2]
            lea eax, [eax + edi*4]
            mov ecx, dword ptr [ecx + eax*4 + 0x2c]
            test ecx, ecx
            je L0040c11e
            mov ebx, dword ptr [esp + 0x48]
            lea edi, [ecx + 0x34]
            lea ecx, [esp + 0x38]
            lea esi, [esp + 0x38]
            sub ebx, ecx
            mov dword ptr [esp + 0x2c], 3
    L0040c0e4:
            mov ecx, dword ptr [edi]
            mov ebp, 3
            mov eax, ecx
            cdq
            idiv ebp
            mov eax, dword ptr [esi + ebx]
            cmp ecx, ebp
            mov dword ptr [esp + edx*4 + 0x38], eax
            jl L0040c101
            _emit 0xd9
        _emit 0x06
            fchs
            _emit 0xd9
        _emit 0x1e
    L0040c101:
            mov eax, dword ptr [esp + 0x2c]
            add edi, 4
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x2c], eax
            jne L0040c0e4
            mov esi, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x28]
    L0040c11e:
            fld dword ptr [esp + 0x3c]
            fld dword ptr [esp + 0x40]
            fld dword ptr [esi + 0x14]
            fmul dword ptr [esp + 0x38]
            fxch st(2)
            fmul dword ptr [esi + 0x18]
            fxch st(1)
            fmul dword ptr [esi + 0x1c]
            fxch st(2)
            fstp dword ptr [esi + 0x14]
            lea eax, [esi + 0x14]
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
    L0040c145:
            mov eax, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cl, byte ptr [ebp + 0x29]
            inc eax
            add edx, 0x34
            cmp eax, ecx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x14], edx
            jl L0040c099
    L0040c162:
            mov al, byte ptr [ebp + 0x2c]
            xor esi, esi
            test al, al
            mov dword ptr [esp + 0x10], esi
            jbe L0040c26b
    L0040c173:
            mov edx, dword ptr [ebp + 0x34]
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [edx + esi*8 + 4]
            mov ecx, dword ptr [eax + ecx*4]
            mov eax, dword ptr [ecx + 0x23c]
            test eax, eax
            je L0040c247
            mov edx, dword ptr [ebp + 0x3c]
            mov eax, dword ptr [esp + 0x18]
            mov ebx, dword ptr [eax + edx + 0x2c]
            test ebx, ebx
            je L0040c1f5
            mov eax, dword ptr [esp + 0x48]
            lea edx, [esp + 0x38]
            add ebx, 0x34
            sub eax, edx
            lea edi, [esp + 0x38]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x2c], 3
    L0040c1bb:
            mov esi, dword ptr [ebx]
            mov ebp, 3
            mov eax, esi
            cdq
            idiv ebp
            mov eax, dword ptr [esp + 0x14]
            cmp esi, ebp
            mov eax, dword ptr [edi + eax]
            mov dword ptr [esp + edx*4 + 0x38], eax
            jl L0040c1dc
            _emit 0xd9
        _emit 0x07
            fchs
            _emit 0xd9
        _emit 0x1f
    L0040c1dc:
            mov eax, dword ptr [esp + 0x2c]
            add ebx, 4
            add edi, 4
            dec eax
            mov dword ptr [esp + 0x2c], eax
            jne L0040c1bb
            mov esi, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x28]
    L0040c1f5:
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x3c]
            mov eax, dword ptr [ecx + 0x23c]
            push 0
            push 0
            push 0
            fmul dword ptr [esp + 0x4c]
            mov edx, dword ptr [eax]
            mov eax, dword ptr [edx + 0x2c]
            mov edx, dword ptr [esp + 0x2c]
            fmul dword ptr [ecx + 4]
            mov edx, dword ptr [eax + edx]
            add edx, 0x34
            fstp dword ptr [ecx + 4]
            fld dword ptr [ecx + 0x14]
            fmul dword ptr [esp + 0x44]
            fstp dword ptr [ecx + 0x14]
            fld dword ptr [esp + 0x48]
            fmul dword ptr [ecx + 0x18]
            fstp dword ptr [ecx + 0x18]
            fld dword ptr [esp + 0x4c]
            fmul dword ptr [ecx + 0x1c]
            fstp dword ptr [ecx + 0x1c]
            call MakeCharacterPhysicsSetup
            jmp L0040c259
    L0040c247:
            mov eax, dword ptr [esp + 0x48]
            fld dword ptr [eax + 4]
            fmul dword ptr [eax + 8]
            _emit 0xd8
        _emit 0x08
            fmul dword ptr [ecx + 4]
            fstp dword ptr [ecx + 4]
    L0040c259:
            xor eax, eax
            inc esi
            mov al, byte ptr [ebp + 0x2c]
            mov dword ptr [esp + 0x10], esi
            cmp esi, eax
            jl L0040c173
    L0040c26b:
            mov eax, dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x18]
            mov esi, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x24]
            inc eax
            add ecx, 0x34
            add esi, 0x3c
            cmp eax, edx
            mov dword ptr [esp + 0x1c], eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x20], esi
            jl L0040bf3b
    L0040c296:
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            je L0040c40a
            mov al, byte ptr [ebp + 0x2b]
            xor esi, esi
            test al, al
            mov dword ptr [esp + 0x10], esi
            jbe L0040c3a0
    L0040c2b3:
            mov ecx, dword ptr [ebp + 0x38]
            mov ecx, dword ptr [ecx + esi*8 + 4]
            mov eax, dword ptr [ecx + 0x23c]
            test eax, eax
            je L0040c37c
            mov edx, dword ptr [ebp + 0x3c]
            mov ebx, dword ptr [edx + 0x2c]
            test ebx, ebx
            je L0040c329
            mov eax, dword ptr [esp + 0x48]
            lea edx, [esp + 0x38]
            add ebx, 0x34
            sub eax, edx
            lea edi, [esp + 0x38]
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x30], 3
    L0040c2ef:
            mov esi, dword ptr [ebx]
            mov ebp, 3
            mov eax, esi
            cdq
            idiv ebp
            mov eax, dword ptr [esp + 0x14]
            cmp esi, ebp
            mov eax, dword ptr [edi + eax]
            mov dword ptr [esp + edx*4 + 0x38], eax
            jl L0040c310
            _emit 0xd9
        _emit 0x07
            fchs
            _emit 0xd9
        _emit 0x1f
    L0040c310:
            mov eax, dword ptr [esp + 0x30]
            add ebx, 4
            add edi, 4
            dec eax
            mov dword ptr [esp + 0x30], eax
            jne L0040c2ef
            mov esi, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x28]
    L0040c329:
            fld dword ptr [esp + 0x38]
            fmul dword ptr [esp + 0x3c]
            mov eax, dword ptr [ecx + 0x23c]
            push 0
            push 0
            push 0
            fmul dword ptr [esp + 0x4c]
            fld dword ptr [esp + 0x48]
            fld dword ptr [esp + 0x4c]
            fxch st(2)
            fmul dword ptr [ecx + 4]
            mov edx, dword ptr [eax]
            lea eax, [ecx + 0x14]
            add edx, 0x34
            fstp dword ptr [ecx + 4]
            _emit 0xd9
        _emit 0x00
            fmul dword ptr [esp + 0x44]
            fxch st(1)
            fmul dword ptr [eax + 4]
            fxch st(2)
            fmul dword ptr [eax + 8]
            fxch st(1)
            _emit 0xd9
        _emit 0x18
            fxch st(1)
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            call MakeCharacterPhysicsSetup
            jmp L0040c38e
    L0040c37c:
            mov eax, dword ptr [esp + 0x48]
            fld dword ptr [eax + 4]
            fmul dword ptr [eax + 8]
            _emit 0xd8
        _emit 0x08
            fmul dword ptr [ecx + 4]
            fstp dword ptr [ecx + 4]
    L0040c38e:
            xor ecx, ecx
            inc esi
            mov cl, byte ptr [ebp + 0x2b]
            mov dword ptr [esp + 0x10], esi
            cmp esi, ecx
            jl L0040c2b3
    L0040c3a0:
            mov eax, dword ptr [esp + 0x4c]
            test eax, eax
            je L0040c40a
            mov al, byte ptr [ebp + 0x2a]
            xor ebx, ebx
            test al, al
            jbe L0040c40a
    L0040c3b1:
            mov edx, dword ptr [ebp + 0x30]
            cmp byte ptr [edx + ebx*8], 0
            je L0040c400
            mov al, byte ptr [ebp + 0x29]
            xor edi, edi
            test al, al
            jbe L0040c400
    L0040c3c3:
            mov eax, dword ptr [ebp + 0x30]
            mov ecx, dword ptr [eax + ebx*8 + 4]
            mov esi, dword ptr [ecx + edi*4]
            add esi, 0x50
            mov ecx, esi
            call FindYVerticallyBelow2
            fcom dword ptr [gMatchFloat_005893b4]
            fnstsw ax
            test ah, 0x41
            jne L0040c3f4
            fld dword ptr [esi + 4]
            mov edx, dword ptr [esp + 0x48]
            fsub st(0), st(1)
            _emit 0xd8
        _emit 0x0a
            fadd st(0), st(1)
            fstp dword ptr [esi + 4]
    L0040c3f4:
            xor eax, eax
            inc edi
            mov al, byte ptr [ebp + 0x29]
            cmp edi, eax
            fstp st(0)
            jl L0040c3c3
    L0040c400:
            xor ecx, ecx
            inc ebx
            mov cl, byte ptr [ebp + 0x2a]
            cmp ebx, ecx
            jl L0040c3b1
    L0040c40a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x34
            ret 8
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
