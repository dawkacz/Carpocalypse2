/* Original assembly of SetCharacterPosition. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0040b0a0
void C2_NAKED C2_HOOK_FASTCALL SetCharacterPosition(tPed_character_instance* pCharacter, br_vector3* pPos, int pArg3) {
    __asm {
            sub esp, 0x18
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov edi, edx
            test byte ptr [esi + 0x14], 4
            je L0040b0be
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            je L0040b2c7
    L0040b0be:
            mov dl, byte ptr [esi + 7]
            mov eax, dword ptr [esi]
            test dl, dl
            mov ebp, eax
            jl L0040b0d8
            mov ebx, dword ptr [eax + 0x28]
            movsx ecx, dl
            mov ebx, dword ptr [ebx + 0x40]
            mov ebx, dword ptr [ebx + ecx*8 + 4]
            jmp L0040b0da
    L0040b0d8:
            xor ebx, ebx
    L0040b0da:
            cmp word ptr [esi + 0x1c], 0
            jl L0040b0e7
            mov ecx, dword ptr [esp + 0x2c]
            jmp L0040b0ea
    L0040b0e7:
            or ecx, 0xffffffff
    L0040b0ea:
            cmp ecx, -1
            je L0040b14f
            test ecx, ecx
            je L0040b11d
            cmp ecx, 1
            jne L0040b163
            fld dword ptr [edi + 8]
            _emit 0xd9
        _emit 0x07
            movsx ecx, dl
            fstp dword ptr [esp + 0x1c]
            mov edx, dword ptr [eax + 0x30]
            lea ecx, [ecx + ecx*2]
            fld dword ptr [edx + ecx*4 + 4]
            fadd dword ptr [edi + 4]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fstp dword ptr [esp + 0x20]
            jmp L0040b163
    L0040b11d:
            mov ecx, edi
            call FindYVerticallyBelow2
            movsx ecx, byte ptr [esi + 7]
            _emit 0xd9
        _emit 0x07
            fld dword ptr [edi + 8]
            mov eax, dword ptr [esi]
            lea ecx, [ecx + ecx*2]
            mov edx, dword ptr [eax + 0x30]
            fld dword ptr [edx + ecx*4 + 4]
            fadd st(0), st(3)
            fxch st(2)
            fstp dword ptr [esp + 0x1c]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0x24]
            fstp st(0)
            jmp L0040b163
    L0040b14f:
            mov edx, dword ptr [edi]
            mov ecx, dword ptr [edi + 4]
            mov dword ptr [esp + 0x1c], edx
            mov edx, dword ptr [edi + 8]
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x24], edx
    L0040b163:
            mov dl, byte ptr [esi + 4]
            test dl, dl
            jge L0040b16f
            lea ecx, [esi + 0x2c]
            jmp L0040b18b
    L0040b16f:
            mov ecx, dword ptr [esi + 0xe8]
            test ecx, ecx
            jne L0040b18b
            movsx ecx, dl
            mov edx, dword ptr [eax + 0x28]
            mov eax, dword ptr [edx + 0x30]
            mov ecx, dword ptr [eax + ecx*8 + 4]
            mov ecx, dword ptr [ecx]
            add ecx, 0x2c
    L0040b18b:
            fld dword ptr [gFloat_00589358]
            test ebx, ebx
            mov dword ptr [esp + 0x10], 0
            mov dword ptr [esp + 0x14], 0
            je L0040b218
            mov al, byte ptr [ebx + 0x2a]
            test al, al
            jne L0040b218
            movsx edx, word ptr [esi + 0x1c]
            test edx, edx
            jle L0040b2d1
            mov edi, dword ptr [ebx + 0x4c]
            lea eax, [edx + edx*2]
            fld dword ptr [esp + 0x14]
            lea eax, [edx + eax*4]
            lea eax, [edi + eax*4 + 0x28]
    L0040b1c9:
            fld dword ptr [eax + 4]
            fld dword ptr [eax - 4]
            fadd dword ptr [esp + 0x10]
            fxch st(2)
            _emit 0xd8
        _emit 0x00
            fxch st(1)
            faddp st(3), st(0)
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            sub eax, 0x34
            dec edx
            jne L0040b1c9
            fst dword ptr [esp + 0x14]
    L0040b1eb:
            mov al, byte ptr [ebx + 0x2b]
            test al, 1
            jne L0040b1fa
            mov dword ptr [esp + 0x10], 0
    L0040b1fa:
            test al, 2
            jne L0040b20a
            fstp st(0)
            fld dword ptr [gFloat_00589358]
            fst dword ptr [esp + 0x14]
    L0040b20a:
            test al, 4
            jne L0040b21c
            fstp st(0)
            fstp st(0)
            fld dword ptr [gFloat_00589358]
    L0040b218:
            fld dword ptr [esp + 0x14]
    L0040b21c:
            mov edx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [ecx + 0x24], edx
            mov edx, dword ptr [esp + 0x24]
            mov dword ptr [ecx + 0x28], eax
            mov dword ptr [ecx + 0x2c], edx
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L0040b28a
            movsx eax, byte ptr [esi + 7]
            mov edx, dword ptr [ebp + 0x30]
            lea eax, [eax + eax*2]
            fld dword ptr [edx + eax*4 + 8]
            fld dword ptr [edx + eax*4 + 8]
            fld dword ptr [edx + eax*4 + 8]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(4)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp st(4)
            lea eax, [edx + eax*4 + 8]
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fxch st(3)
            fadd dword ptr [ecx + 0x28]
            fxch st(3)
            fadd dword ptr [ecx + 0x2c]
            fxch st(1)
            fadd dword ptr [ecx + 0x24]
            fxch st(3)
            fstp dword ptr [ecx + 0x28]
            fstp dword ptr [ecx + 0x2c]
            fxch st(1)
            fstp dword ptr [ecx + 0x24]
            jmp L0040b28c
    L0040b28a:
            fstp st(0)
    L0040b28c:
            test byte ptr [esi + 0x14], 1
            fstp st(0)
            je L0040b2bc
            mov eax, dword ptr [gPed_676914]
            test eax, eax
            jne L0040b2bc
            mov edx, dword ptr [esi]
            push ecx
            movsx ecx, byte ptr [esi + 5]
            mov eax, dword ptr [edx + 0x28]
            mov edx, dword ptr [eax + 0x38]
            mov eax, dword ptr [edx + ecx*8 + 4]
            add eax, 0x8c
            push eax
            call BrMatrix34Copy
            add esp, 8
    L0040b2bc:
            push 0
            xor edx, edx
            mov ecx, esi
            call SetCharacterBonePositions
    L0040b2c7:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x18
            ret 4
    L0040b2d1:
            fld dword ptr [esp + 0x14]
            jmp L0040b1eb
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
