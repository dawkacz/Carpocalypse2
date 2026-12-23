/* Original assembly of SetCharacterMove. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040a050
int C2_NAKED C2_HOOK_FASTCALL SetCharacterMove(tPed_character_instance* pPed, int pMove_action, float pSpeed, int pArg4, int pArg5, undefined4 pArg6) {
    __asm {
            sub esp, 0x54
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebx, edx
            mov edi, dword ptr [esi]
            mov dword ptr [esp + 0x20], edi
            mov eax, dword ptr [edi + 0x28]
            mov dword ptr [esp + 0x10], eax
            mov al, byte ptr [esi + 7]
            test al, al
            jl L0040a082
            mov edx, dword ptr [edi + 0x28]
            movsx ecx, al
            mov edx, dword ptr [edx + 0x40]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov dword ptr [esp + 0x18], ecx
            jmp L0040a08a
    L0040a082:
            mov dword ptr [esp + 0x18], 0
    L0040a08a:
            mov cl, byte ptr [esi + 4]
            test cl, cl
            jge L0040a09a
            lea edx, [esi + 0x2c]
            mov dword ptr [esp + 0x14], edx
            jmp L0040a0c0
    L0040a09a:
            mov edx, dword ptr [esi + 0xe8]
            test edx, edx
            je L0040a0aa
            mov dword ptr [esp + 0x14], edx
            jmp L0040a0c0
    L0040a0aa:
            mov edx, dword ptr [edi + 0x28]
            movsx ecx, cl
            mov edx, dword ptr [edx + 0x30]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov ecx, dword ptr [ecx]
            add ecx, 0x2c
            mov dword ptr [esp + 0x14], ecx
    L0040a0c0:
            mov ebp, ebx
            and ebp, 0x40000000
            and ebx, 0xbfffffff
            movsx edi, al
            jl L0040a152
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            xor eax, eax
            mov dl, byte ptr [ecx + 0x28]
            test edx, edx
            jle L0040a136
            mov ecx, dword ptr [ecx + 0x40]
    L0040a0e5:
            cmp dword ptr [ecx], ebx
            je L0040a0f3
            inc eax
            add ecx, 8
            cmp eax, edx
            jl L0040a0e5
            jmp L0040a136
    L0040a0f3:
            mov ecx, dword ptr [esp + 0x6c]
            test ecx, ecx
            jge L0040a119
            mov ecx, dword ptr [esp + 0x70]
            mov byte ptr [esi + 8], al
            test ecx, ecx
            mov cl, byte ptr [esi + 9]
            je L0040a111
            or cl, 4
            mov byte ptr [esi + 9], cl
            jmp L0040a136
    L0040a111:
            and cl, 0xfb
            mov byte ptr [esi + 9], cl
            jmp L0040a136
    L0040a119:
            mov ecx, dword ptr [esp + 0x70]
            mov byte ptr [esi + 7], al
            test ecx, ecx
            mov cl, byte ptr [esi + 9]
            je L0040a12c
            or cl, 2
            jmp L0040a12f
    L0040a12c:
            and cl, 0xfd
    L0040a12f:
            mov byte ptr [esi + 9], cl
            mov byte ptr [esi + 8], 0xff
    L0040a136:
            mov ecx, dword ptr [esp + 0x10]
            xor edx, edx
            mov dl, byte ptr [ecx + 0x28]
            cmp eax, edx
            jne L0040a152
            mov eax, 2
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 0x10
    L0040a152:
            fld dword ptr [esp + 0x68]
            fcomp dword ptr [gFloat_00589358]
            mov dx, word ptr [esi + 0x1e]
            mov word ptr [esp + 0x24], dx
            fnstsw ax
            test ah, 1
            jne L0040a172
            fld dword ptr [esp + 0x68]
            jmp L0040a19a
    L0040a172:
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x30], 0
            movsx eax, byte ptr [esi + 7]
            mov edx, dword ptr [ecx + 0x40]
            mov eax, dword ptr [edx + eax*8 + 4]
            mov ecx, dword ptr [eax + 0x2c]
            mov dword ptr [esp + 0x2c], ecx
            fild qword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x68]
            fchs
    L0040a19a:
            call _ftol
            mov ecx, dword ptr [esp + 0x6c]
            xor edx, edx
            cmp ecx, edx
            mov dword ptr [esp + 0x28], eax
            jge L0040a1b3
            mov word ptr [esi + 0x20], ax
            jmp L0040a1b7
    L0040a1b3:
            mov word ptr [esi + 0x1e], ax
    L0040a1b7:
            cmp edi, edx
            jl L0040a1e2
            mov eax, dword ptr [esp + 0x10]
            mov eax, dword ptr [eax + 0x40]
            cmp dword ptr [eax + edi*8], ebx
            jne L0040a1cb
            cmp ebp, edx
            je L0040a1d3
    L0040a1cb:
            cmp ebx, edx
            jl L0040a1d3
            cmp ecx, edx
            jge L0040a1e2
    L0040a1d3:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 0x10
    L0040a1e2:
            mov ecx, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x18]
            fld dword ptr [gFloat_00589358]
            mov eax, dword ptr [ecx + 0x28]
            cmp edi, edx
            movsx ecx, byte ptr [esi + 7]
            fld dword ptr [gFloat_00589358]
            fld dword ptr [gFloat_00589358]
            mov eax, dword ptr [eax + 0x40]
            mov ebx, dword ptr [eax + ecx*8 + 4]
            mov dword ptr [esp + 0x2c], ebx
            je L0040a24a
            mov al, byte ptr [edi + 0x2a]
            test al, al
            jne L0040a24a
            cmp dword ptr [gPed_overall_movement_disabled], edx
            jne L0040a24a
            movsx ecx, word ptr [esi + 0x1c]
            cmp ecx, edx
            jle L0040a24a
            mov ebp, dword ptr [edi + 0x4c]
            lea eax, [ecx + ecx*2]
            lea eax, [ecx + eax*4]
            lea eax, [ebp + eax*4 + 0x28]
    L0040a236:
            fld dword ptr [eax - 4]
            faddp st(3), st(0)
            fxch st(1)
            _emit 0xd8
        _emit 0x00
            fxch st(1)
            fadd dword ptr [eax + 4]
            sub eax, 0x34
            dec ecx
            jne L0040a236
    L0040a24a:
            fstp st(0)
            fstp st(0)
            cmp edi, edx
            fstp st(0)
            je L0040a266
            movsx eax, word ptr [esi + 0x1c]
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edi + 0x4c]
            lea ebp, [ecx + eax*4]
            jmp L0040a26a
    L0040a266:
            mov ebp, dword ptr [esp + 0x6c]
    L0040a26a:
            mov eax, dword ptr [esi + 0xbc]
            mov word ptr [esi + 0x1c], dx
            cmp eax, edx
            mov dword ptr [esi + 0x24], edx
            mov dword ptr [esi + 0x18], edx
            mov byte ptr [esi + 8], 0xff
            je L0040a28b
            mov dword ptr [eax + 4], edx
            mov dword ptr [esi + 0xbc], edx
    L0040a28b:
            cmp dword ptr [esp + 0x6c], edx
            je L0040a2dc
            cmp edi, edx
            je L0040a2dc
            cmp dword ptr [esp + 0x74], edx
            je L0040a2dc
            mov ecx, offset gPed_morphs+0x4
    L0040a2a0:
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [gFloat_00589358]
            fnstsw ax
            test ah, 0x40
            jne L0040a2c0
            add ecx, 0x15c
            inc edx
            cmp ecx, offset gMr_blendy
            jl L0040a2a0
            jmp L0040a2da
    L0040a2c0:
            mov eax, edx
            shl eax, 3
            sub eax, edx
            lea eax, [edx + eax*4]
            lea ecx, [eax + eax*2]
            lea edx, [ecx*4 + gPed_morphs]
            mov dword ptr [esi + 0xbc], edx
    L0040a2da:
            xor edx, edx
    L0040a2dc:
            mov eax, dword ptr [esi + 0xbc]
            cmp eax, edx
            jne L0040a2ea
            mov dword ptr [esp + 0x6c], edx
    L0040a2ea:
            cmp dword ptr [esp + 0x6c], edx
            je L0040a62c
            lea ecx, [edi + 0x40]
            add eax, 0x20
            mov dword ptr [esp + 0x70], 0
            mov edx, dword ptr [ecx]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [eax + 4], edx
            mov ecx, dword ptr [ecx + 8]
            mov dword ptr [eax + 8], ecx
            mov eax, dword ptr [esp + 0x24]
            xor ecx, ecx
            cmp ax, cx
            je L0040a382
            mov dl, byte ptr [edi + 0x2a]
            test dl, dl
            jne L0040a382
            movsx edx, word ptr [edi + 0x28]
            movsx eax, ax
            mov ecx, dword ptr [esi + 0xbc]
            imul edx, eax
            fld dword ptr [ecx + 0x20]
            mov dword ptr [esp + 0x68], edx
            fild dword ptr [esp + 0x68]
            fdivp st(1), st(0)
            fstp dword ptr [ecx + 8]
            movsx edx, word ptr [edi + 0x28]
            imul edx, eax
            mov ecx, dword ptr [esi + 0xbc]
            mov dword ptr [esp + 0x68], edx
            fld dword ptr [ecx + 0x24]
            fild dword ptr [esp + 0x68]
            fdivp st(1), st(0)
            fstp dword ptr [ecx + 0xc]
            movsx ecx, word ptr [edi + 0x28]
            imul ecx, eax
            mov eax, dword ptr [esi + 0xbc]
            mov dword ptr [esp + 0x68], ecx
            xor ecx, ecx
            fld dword ptr [eax + 0x28]
            fild dword ptr [esp + 0x68]
            fdivp st(1), st(0)
            fstp dword ptr [eax + 0x10]
            jmp L0040a39d
    L0040a382:
            mov edx, dword ptr [esi + 0xbc]
            mov dword ptr [edx + 8], ecx
            mov eax, dword ptr [esi + 0xbc]
            mov dword ptr [eax + 0xc], ecx
            mov edx, dword ptr [esi + 0xbc]
            mov dword ptr [edx + 0x10], ecx
    L0040a39d:
            mov eax, dword ptr [esp + 0x28]
            cmp ax, cx
            je L0040a409
            mov dl, byte ptr [ebx + 0x2a]
            test dl, dl
            jne L0040a409
            movsx edx, word ptr [ebx + 0x28]
            fld dword ptr [ebx + 0x34]
            movsx eax, ax
            imul edx, eax
            mov dword ptr [esp + 0x68], edx
            mov ecx, dword ptr [esi + 0xbc]
            fild dword ptr [esp + 0x68]
            fdivp st(1), st(0)
            fstp dword ptr [ecx + 0x14]
            movsx ecx, word ptr [ebx + 0x28]
            fld dword ptr [ebx + 0x38]
            imul ecx, eax
            mov dword ptr [esp + 0x68], ecx
            mov edx, dword ptr [esi + 0xbc]
            fild dword ptr [esp + 0x68]
            fdivp st(1), st(0)
            fstp dword ptr [edx + 0x18]
            movsx ecx, word ptr [ebx + 0x28]
            fld dword ptr [ebx + 0x3c]
            imul ecx, eax
            mov dword ptr [esp + 0x68], ecx
            mov edx, dword ptr [esi + 0xbc]
            fild dword ptr [esp + 0x68]
            fdivp st(1), st(0)
            fstp dword ptr [edx + 0x1c]
            jmp L0040a424
    L0040a409:
            mov eax, dword ptr [esi + 0xbc]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [esi + 0xbc]
            mov dword ptr [edx + 0x18], ecx
            mov eax, dword ptr [esi + 0xbc]
            mov dword ptr [eax + 0x1c], ecx
    L0040a424:
            lea ecx, [esp + 0x18]
            push ebp
            push ecx
            mov byte ptr [esp + 0x26], 0
            call BrMatrix34ToEuler
            mov eax, dword ptr [esi + 0xbc]
            xor edx, edx
            mov dl, byte ptr [esp + 0x21]
            xor ecx, ecx
            mov byte ptr [eax + 0x2d], dl
            mov edx, dword ptr [esi + 0xbc]
            mov cl, byte ptr [esp + 0x23]
            xor eax, eax
            mov byte ptr [edx + 0x2e], cl
            mov ecx, dword ptr [esi + 0xbc]
            mov al, byte ptr [esp + 0x25]
            add esp, 8
            mov byte ptr [ecx + 0x2f], al
            mov edx, dword ptr [ebx + 0x4c]
            lea eax, [esp + 0x18]
            push edx
            push eax
            call BrMatrix34ToEuler
            mov eax, dword ptr [esi + 0xbc]
            xor ecx, ecx
            mov cl, byte ptr [esp + 0x21]
            add esp, 8
            mov dl, byte ptr [eax + 0x2d]
            sub cl, dl
            xor edx, edx
            mov byte ptr [eax + 0x30], cl
            mov eax, dword ptr [esi + 0xbc]
            mov dl, byte ptr [esp + 0x1b]
            mov cl, byte ptr [eax + 0x2e]
            sub dl, cl
            xor ecx, ecx
            mov byte ptr [eax + 0x31], dl
            mov eax, dword ptr [esi + 0xbc]
            mov cl, byte ptr [esp + 0x1d]
            mov dl, byte ptr [eax + 0x2f]
            sub cl, dl
            mov edx, dword ptr [esp + 0x10]
            mov byte ptr [eax + 0x32], cl
            mov eax, 1
            mov cl, byte ptr [edx + 0x29]
            mov dword ptr [esp + 0x68], eax
            cmp cl, al
            jbe L0040a5c3
            fld dword ptr [esp + 0x70]
            mov edi, 6
            mov ecx, 3
            jmp L0040a4dd
    L0040a4d9:
            mov ebx, dword ptr [esp + 0x2c]
    L0040a4dd:
            mov eax, dword ptr [ebp + 0x30]
            add ecx, 3
            add edi, 6
            mov dl, byte ptr [ecx + eax - 3]
            mov eax, dword ptr [esi + 0xbc]
            mov byte ptr [edi + eax + 0x27], dl
            mov eax, dword ptr [ebp + 0x30]
            mov edx, dword ptr [esi + 0xbc]
            mov al, byte ptr [ecx + eax - 2]
            mov byte ptr [edi + edx + 0x28], al
            mov edx, dword ptr [ebp + 0x30]
            mov eax, dword ptr [esi + 0xbc]
            mov dl, byte ptr [ecx + edx - 1]
            mov byte ptr [edi + eax + 0x29], dl
            mov edx, dword ptr [ebx + 0x4c]
            mov eax, dword ptr [ebp + 0x30]
            mov edx, dword ptr [edx + 0x30]
            mov dl, byte ptr [edx + ecx - 3]
            sub dl, byte ptr [ecx + eax - 3]
            mov eax, dword ptr [esi + 0xbc]
            mov byte ptr [edi + eax + 0x2a], dl
            mov eax, dword ptr [ebx + 0x4c]
            mov edx, dword ptr [ebp + 0x30]
            mov eax, dword ptr [eax + 0x30]
            mov al, byte ptr [eax + ecx - 2]
            sub al, byte ptr [ecx + edx - 2]
            mov edx, dword ptr [esi + 0xbc]
            mov byte ptr [edi + edx + 0x2b], al
            mov edx, dword ptr [ebx + 0x4c]
            mov eax, dword ptr [ebp + 0x30]
            mov edx, dword ptr [edx + 0x30]
            mov bl, byte ptr [ecx + eax - 1]
            mov eax, dword ptr [esi + 0xbc]
            mov dl, byte ptr [edx + ecx - 1]
            sub dl, bl
            mov byte ptr [edi + eax + 0x2c], dl
            mov ebx, dword ptr [esi + 0xbc]
            movsx eax, byte ptr [edi + ebx + 0x2a]
            cdq
            xor eax, edx
            sub eax, edx
            mov dword ptr [esp + 0x70], eax
            movsx eax, byte ptr [edi + ebx + 0x2b]
            mov ebx, dword ptr [esp + 0x70]
            cdq
            xor eax, edx
            sub eax, edx
            add ebx, eax
            mov eax, dword ptr [esi + 0xbc]
            movsx eax, byte ptr [edi + eax + 0x2c]
            cdq
            xor eax, edx
            sub eax, edx
            xor edx, edx
            add ebx, eax
            mov eax, dword ptr [esp + 0x68]
            mov dword ptr [esp + 0x70], ebx
            mov ebx, dword ptr [esp + 0x10]
            fiadd dword ptr [esp + 0x70]
            mov dl, byte ptr [ebx + 0x29]
            inc eax
            cmp eax, edx
            mov dword ptr [esp + 0x68], eax
            jl L0040a4d9
            jmp L0040a5c7
    L0040a5c3:
            fld dword ptr [esp + 0x70]
    L0040a5c7:
            mov eax, dword ptr [esp + 0x6c]
            mov edx, dword ptr [esi + 0xbc]
            mov ecx, eax
            and eax, 0xbfffffff
            shr ecx, 0x1e
            and cl, 1
            mov byte ptr [edx + 0x2c], cl
            mov edx, dword ptr [esp + 0x10]
            xor ecx, ecx
            mov cl, byte ptr [edx + 0x29]
            mov dword ptr [esp + 0x6c], ecx
            mov ecx, dword ptr [esi + 0xbc]
            fild dword ptr [esp + 0x6c]
            mov dword ptr [esp + 0x6c], eax
            mov dword ptr [ecx], 0
            mov edx, dword ptr [esi + 0xbc]
            fmul qword ptr [gMatchDouble_005893a0]
            fdivp st(1), st(0)
            fimul dword ptr [esp + 0x6c]
            fmul qword ptr [gMatchDouble_005893a8]
            fdivr qword ptr [gMatchDouble_00589370]
            fstp dword ptr [edx + 4]
            mov dword ptr [esi + 0x24], 0
            xor edx, edx
    L0040a62c:
            cmp dword ptr [gPed_retain_root_mode], edx
            je L0040a6cd
            mov eax, dword ptr [esi]
            mov cl, byte ptr [esi + 4]
            test cl, cl
            mov eax, dword ptr [eax + 0x28]
            jge L0040a649
            lea ebx, [esi + 0x2c]
            jmp L0040a662
    L0040a649:
            mov ebx, dword ptr [esi + 0xe8]
            cmp ebx, edx
            jne L0040a662
            mov edx, dword ptr [eax + 0x30]
            movsx ecx, cl
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov ebx, dword ptr [ecx]
            add ebx, 0x2c
    L0040a662:
            movsx edx, byte ptr [esi + 7]
            mov eax, dword ptr [eax + 0x40]
            mov ecx, dword ptr [eax + edx*8 + 4]
            movsx eax, word ptr [esi + 0x1c]
            mov ecx, dword ptr [ecx + 0x4c]
            lea edx, [eax + eax*2]
            lea eax, [eax + edx*4]
            lea edx, [ecx + eax*4]
            lea eax, [esp + 0x34]
            push edx
            push eax
            call BrMatrix34LPInverse
            add esp, 8
            lea ecx, [esp + 0x34]
            lea edx, [esi + 0x8c]
            push ebx
            push ecx
            push edx
            call BrMatrix34Mul
            add esp, 0xc
            xor eax, eax
            mov edx, 3
            mov ecx, esi
            push eax
            mov dword ptr [esi + 0xb0], eax
            mov dword ptr [esi + 0xb4], eax
            mov dword ptr [esi + 0xb8], eax
            call SetCharacterBonePositions
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 0x10
    L0040a6cd:
            movsx eax, byte ptr [esi + 7]
            mov ecx, dword ptr [esp + 0x20]
            lea eax, [eax + eax*2]
            mov ecx, dword ptr [ecx + 0x30]
            cmp dword ptr [ecx + eax*4], edx
            jne L0040a711
            mov edx, dword ptr [esp + 0x14]
            lea ebx, [edx + 0x24]
            mov ecx, ebx
            call FindYVerticallyBelow2
            mov eax, dword ptr [ebx]
            mov dword ptr [ebx], eax
            mov ecx, dword ptr [esi]
            movsx eax, byte ptr [esi + 7]
            lea edx, [eax + eax*2]
            mov eax, dword ptr [ecx + 0x30]
            fld dword ptr [eax + edx*4 + 4]
            fadd st(0), st(1)
            xor edx, edx
            fstp dword ptr [ebx + 4]
            fstp st(0)
            fld dword ptr [ebx + 8]
            fstp dword ptr [ebx + 8]
    L0040a711:
            push edx
            xor edx, edx
            mov ecx, esi
            call SetCharacterBonePositions
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x54
            ret 0x10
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
