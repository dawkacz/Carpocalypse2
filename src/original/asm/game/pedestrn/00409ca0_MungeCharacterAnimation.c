/* Original assembly of MungeCharacterAnimation. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00409ca0
void C2_NAKED C2_HOOK_FASTCALL MungeCharacterAnimation(tPed_character_instance* pCharacter, tU32 pTime, undefined4 pArg3) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            push esi
            mov esi, ecx
            xor ebx, ebx
            mov ebp, edx
            mov al, byte ptr [esi + 7]
            push edi
            cmp al, bl
            mov dword ptr [esp + 0x18], ebp
            mov dword ptr [esp + 0x10], ebx
            jl L0040a044
            mov eax, dword ptr [esi + 0x14]
            test al, 4
            je L00409cd7
            test al, 2
            je L00409cd7
            cmp dword ptr [esi + 0xe8], ebx
            je L0040a044
    L00409cd7:
            cmp dword ptr [esi + 0xbc], ebx
            je L00409d09
            mov edi, dword ptr [esi + 0x24]
            mov edx, ebp
            sub edx, edi
            mov ecx, esi
            call MorphCharacterBonePositions
            test eax, eax
            je L00409cfe
            mov dword ptr [esi + 0x24], ebp
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 4
    L00409cfe:
            movsx eax, word ptr [esi + 0x1e]
            mov ecx, ebp
            sub ecx, eax
            mov dword ptr [esi + 0x24], ecx
    L00409d09:
            mov edx, dword ptr [esi]
            movsx ecx, byte ptr [esi + 7]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x40]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov dword ptr [esp + 0x1c], ecx
            mov cl, byte ptr [esi + 4]
            cmp cl, bl
            jge L00409d2d
            lea edi, [esi + 0x2c]
            mov dword ptr [esp + 0x14], edi
            jmp L00409d54
    L00409d2d:
            mov edx, dword ptr [esi + 0xe8]
            cmp edx, ebx
            je L00409d3d
            mov dword ptr [esp + 0x14], edx
            jmp L00409d50
    L00409d3d:
            mov eax, dword ptr [eax + 0x30]
            movsx edx, cl
            mov ecx, dword ptr [eax + edx*8 + 4]
            mov eax, dword ptr [ecx]
            add eax, 0x2c
            mov dword ptr [esp + 0x14], eax
    L00409d50:
            mov edi, dword ptr [esp + 0x14]
    L00409d54:
            mov eax, dword ptr [edi + 0x28]
            mov edx, dword ptr [edi + 0x24]
            mov ecx, dword ptr [edi + 0x2c]
            mov dword ptr [esp + 0x2c], eax
            mov ax, word ptr [esi + 0x1e]
            mov dword ptr [esp + 0x28], edx
            cmp ax, bx
            mov dword ptr [esp + 0x30], ecx
            je L00409f92
            mov ecx, dword ptr [esi + 0x24]
            cmp ecx, ebx
            jne L00409d8c
            push ebx
            xor edx, edx
            mov ecx, esi
            call SetCharacterBonePositions
            jmp L00409f92
    L00409d8c:
            sub ebp, ecx
            mov dword ptr [esp + 0x10], ebp
            fild dword ptr [esp + 0x10]
            movsx edx, ax
            mov dword ptr [esp + 0x10], edx
            fidiv dword ptr [esp + 0x10]
            fcom dword ptr [gMatchFloat_00589398]
            fnstsw ax
            test ah, 0x41
            jne L00409db8
            fstp st(0)
            fld dword ptr [gMatchFloat_00589398]
            jmp L00409dcd
    L00409db8:
            fcom dword ptr [gMatchFloat_0058939c]
            fnstsw ax
            test ah, 1
            je L00409dcd
            fstp st(0)
            fld dword ptr [gMatchFloat_0058939c]
    L00409dcd:
            movsx eax, word ptr [esi + 0x1c]
            fadd dword ptr [esi + 0x18]
            mov dword ptr [esp + 0x10], eax
            fiadd dword ptr [esp + 0x10]
            fstp qword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x24]
            mov ebp, dword ptr [esp + 0x20]
            push edi
            push ebp
            call floor
            fsubr qword ptr [esp + 0x28]
            add esp, 8
            fstp dword ptr [esi + 0x18]
            push edi
            push ebp
            call floor
            movsx ecx, word ptr [esi + 0x1c]
            mov dword ptr [esp + 0x18], ecx
            add esp, 8
            fild dword ptr [esp + 0x10]
            fsubp st(1), st(0)
            call _ftol
            cmp eax, ebx
            mov dword ptr [esp + 0x10], eax
            jle L00409f08
            xor edi, edi
            cmp eax, ebx
            jle L00409f6c
    L00409e2c:
            mov edx, dword ptr [esi]
            inc word ptr [esi + 0x1c]
            mov ax, word ptr [esi + 0x1c]
            mov ecx, dword ptr [edx + 0x28]
            movsx edx, byte ptr [esi + 7]
            mov ecx, dword ptr [ecx + 0x40]
            mov edx, dword ptr [ecx + edx*8 + 4]
            mov cx, word ptr [edx + 0x28]
            cmp ax, cx
            jl L00409ed6
            cmp dword ptr [gPed_676914], ebx
            je L00409e77
            mov ecx, dword ptr [esp + 0x1c]
            test byte ptr [ecx + 0x30], 1
            je L00409e71
            mov edx, dword ptr [esp + 0x10]
            dec eax
            mov word ptr [esi + 0x1c], ax
            lea edi, [edx - 1]
            jmp L00409ed6
    L00409e71:
            mov word ptr [esi + 0x1c], bx
            jmp L00409ed6
    L00409e77:
            xor eax, eax
            dec ecx
            mov word ptr [esi + 0x1c], cx
            mov cl, byte ptr [esi + 9]
            test cl, 2
            je L00409e96
            and cl, 0xfd
            mov byte ptr [esi + 9], cl
            mov eax, dword ptr [gPed_67697c]
            mov ecx, esi
            call dword ptr [eax + 0xc]
    L00409e96:
            mov cl, byte ptr [esi + 8]
            cmp cl, bl
            jl L00409ece
            mov edx, dword ptr [esp + 0x18]
            mov al, byte ptr [esi + 9]
            push edx
            and eax, 4
            movsx edx, word ptr [esi + 0x20]
            shr eax, 2
            mov dword ptr [esp + 0x24], edx
            push eax
            fild dword ptr [esp + 0x28]
            push ebx
            push ecx
            movsx edx, cl
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            mov ecx, esi
            call SetCharacterMove
            mov eax, 1
            jmp L00409ed2
    L00409ece:
            mov word ptr [esi + 0x1c], bx
    L00409ed2:
            cmp eax, ebx
            jne L00409efc
    L00409ed6:
            mov eax, dword ptr [esp + 0x10]
            mov edx, edi
            dec eax
            push 1
            sub edx, eax
            mov ecx, esi
            neg edx
            sbb edx, edx
            and edx, 2
            call SetCharacterBonePositions
            inc edi
            cmp edi, dword ptr [esp + 0x10]
            jl L00409e2c
            jmp L00409f6c
    L00409efc:
            push ebx
            xor edx, edx
            mov ecx, esi
            call SetCharacterBonePositions
            jmp L00409f6c
    L00409f08:
            jge L00409f6c
            mov edi, eax
    L00409f0c:
            xor edx, edx
            cmp edi, -1
            setge dl
            dec edx
            push 1
            and edx, 2
            mov ecx, esi
            call SetCharacterBonePositions
            dec word ptr [esi + 0x1c]
            mov ax, word ptr [esi + 0x1c]
            cmp ax, bx
            jge L00409f69
            mov ecx, dword ptr [esp + 0x1c]
            test byte ptr [ecx + 0x30], 1
            je L00409f4f
            inc eax
            push 1
            mov edx, 3
            mov ecx, esi
            mov word ptr [esi + 0x1c], ax
            call SetCharacterBonePositions
            xor edi, edi
            jmp L00409f69
    L00409f4f:
            mov edx, dword ptr [esi]
            movsx ecx, byte ptr [esi + 7]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x40]
            mov eax, dword ptr [edx + ecx*8 + 4]
            mov cx, word ptr [eax + 0x28]
            dec cx
            mov word ptr [esi + 0x1c], cx
    L00409f69:
            inc edi
            js L00409f0c
    L00409f6c:
            cmp dword ptr [esp + 0x10], ebx
            jne L00409f8a
            test byte ptr [esi + 0x14], 4
            jne L00409f80
            cmp dword ptr [gPed_676914], ebx
            je L00409f8a
    L00409f80:
            push ebx
            xor edx, edx
            mov ecx, esi
            call SetCharacterBonePositions
    L00409f8a:
            mov ebp, dword ptr [esp + 0x18]
            mov edi, dword ptr [esp + 0x14]
    L00409f92:
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esi + 0x24], ebp
            cmp eax, ebx
            je L0040a02c
            fld dword ptr [edi + 0x24]
            fsub dword ptr [esp + 0x28]
            fild dword ptr [esp + 0x10]
            movsx edx, word ptr [esi + 0x1e]
            fxch st(1)
            fstp dword ptr [esi + 0xd8]
            fld dword ptr [edi + 0x28]
            fsub dword ptr [esp + 0x2c]
            mov dword ptr [esp + 0x20], edx
            fild dword ptr [esp + 0x20]
            fld dword ptr [esi + 0xd8]
            fxch st(2)
            fstp dword ptr [esi + 0xdc]
            fld dword ptr [edi + 0x2c]
            fsub dword ptr [esp + 0x30]
            fxch st(1)
            fmulp st(3), st(0)
            fld dword ptr [esi + 0xdc]
            fxch st(3)
            fmul qword ptr [gMatchDouble_00589378]
            fxch st(1)
            fstp dword ptr [esi + 0xe0]
            fld dword ptr [esi + 0xe0]
            fxch st(2)
            fdiv st(0), st(1)
            fxch st(3)
            fdiv st(0), st(1)
            fxch st(2)
            fdiv st(0), st(1)
            fxch st(3)
            fstp dword ptr [esi + 0xd8]
            fxch st(1)
            fstp dword ptr [esi + 0xdc]
            fxch st(1)
            fstp dword ptr [esi + 0xe0]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 4
    L0040a02c:
            cmp word ptr [esi + 0x1e], bx
            jne L0040a044
            mov dword ptr [esi + 0xd8], ebx
            mov dword ptr [esi + 0xdc], ebx
            mov dword ptr [esi + 0xe0], ebx
    L0040a044:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 4
            nop
            nop
    }
}
