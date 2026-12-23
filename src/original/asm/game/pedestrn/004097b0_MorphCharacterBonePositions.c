/* Original assembly of MorphCharacterBonePositions. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004097b0
int C2_NAKED C2_HOOK_FASTCALL MorphCharacterBonePositions(tPed_character_instance* pPed, tU32 pArg2) {
    __asm {
            sub esp, 0xbc
            mov dword ptr [esp], edx
            xor edx, edx
            mov dword ptr [esp + 4], edx
            push ebp
            fild qword ptr [esp + 4]
            mov ebp, ecx
            push esi
            mov eax, dword ptr [ebp + 0xbc]
            fstp dword ptr [esp + 0x14]
            fld dword ptr [eax + 4]
            fmul dword ptr [esp + 0x14]
            _emit 0xd8
        _emit 0x00
            _emit 0xd9
        _emit 0x18
            mov ecx, dword ptr [ebp + 0xbc]
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [gFloat_0058935c]
            fnstsw ax
            test ah, 1
            jne L004098ab
            cmp ecx, edx
            je L004098a0
            mov dword ptr [ecx + 4], edx
            mov eax, dword ptr [ebp + 0xbc]
            mov cl, byte ptr [eax + 0x2c]
            test cl, cl
            je L0040988b
            mov ecx, dword ptr [ebp]
            mov al, byte ptr [ebp + 4]
            test al, al
            mov ecx, dword ptr [ecx + 0x28]
            jge L00409820
            lea esi, [ebp + 0x2c]
            jmp L00409839
    L00409820:
            mov esi, dword ptr [ebp + 0xe8]
            cmp esi, edx
            jne L00409839
            movsx edx, al
            mov eax, dword ptr [ecx + 0x30]
            mov edx, dword ptr [eax + edx*8 + 4]
            mov esi, dword ptr [edx]
            add esi, 0x2c
    L00409839:
            movsx eax, byte ptr [ebp + 7]
            mov ecx, dword ptr [ecx + 0x40]
            mov edx, dword ptr [ecx + eax*8 + 4]
            movsx eax, word ptr [ebp + 0x1c]
            lea ecx, [eax + eax*2]
            lea eax, [eax + ecx*4]
            mov ecx, dword ptr [edx + 0x4c]
            lea edx, [ecx + eax*4]
            lea eax, [esp + 0x64]
            push edx
            push eax
            call BrMatrix34LPInverse
            add esp, 8
            lea ecx, [esp + 0x64]
            lea edx, [ebp + 0x8c]
            push esi
            push ecx
            push edx
            call BrMatrix34Mul
            add esp, 0xc
            xor eax, eax
            mov dword ptr [ebp + 0xb0], eax
            mov dword ptr [ebp + 0xb4], eax
            mov dword ptr [ebp + 0xb8], eax
    L0040988b:
            push 0
            xor edx, edx
            mov ecx, ebp
            mov dword ptr [ebp + 0xbc], 0
            call SetCharacterBonePositions
    L004098a0:
            xor eax, eax
            pop esi
            pop ebp
            add esp, 0xbc
            ret
    L004098ab:
            mov eax, dword ptr [ebp]
            push edi
            push ebx
            mov dword ptr [esp + 0x38], eax
            mov ebx, dword ptr [eax + 0x28]
            mov al, byte ptr [ebp + 4]
            test al, al
            mov dword ptr [esp + 0x34], ebx
            jl L004098d1
            mov ecx, dword ptr [ebx + 0x30]
            movsx eax, al
            lea eax, [ecx + eax*8]
            mov dword ptr [esp + 0x20], eax
            jmp L004098d5
    L004098d1:
            mov dword ptr [esp + 0x20], edx
    L004098d5:
            mov cl, byte ptr [ebx + 0x29]
            xor eax, eax
            test cl, cl
            mov dword ptr [esp + 0x30], eax
            jbe L00409c02
            xor edi, edi
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x28], edx
            jmp L004098f8
    L004098f6:
            xor edx, edx
    L004098f8:
            mov ecx, dword ptr [ebx + 0x3c]
            mov esi, dword ptr [esp + 0x28]
            movsx ecx, byte ptr [ecx + esi + 0x28]
            cmp ecx, edx
            jl L00409a1d
            lea esi, [eax*4]
            mov eax, dword ptr [ebp + 0xc]
            test dword ptr [esi + gPow2_array], eax
            jne L00409bc8
            lea edx, [ecx*4]
            test dword ptr [edx + gPow2_array], eax
            jne L00409bc8
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            je L00409bc8
            mov ecx, dword ptr [ebp + 0xe8]
            test ecx, ecx
            je L00409957
            mov edx, dword ptr [esp + 0x24]
            add edx, ecx
            mov dword ptr [esp + 0x18], edx
            jmp L00409968
    L00409957:
            mov eax, dword ptr [esp + 0x20]
            mov eax, dword ptr [eax + 4]
            mov eax, dword ptr [eax + edx]
            add eax, 0x2c
            mov dword ptr [esp + 0x18], eax
    L00409968:
            test ecx, ecx
            je L00409975
            mov edx, dword ptr [esp + 0x24]
            lea ebx, [edx + ecx]
            jmp L00409982
    L00409975:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [eax + 4]
            mov ebx, dword ptr [ecx + esi]
            add ebx, 0x2c
    L00409982:
            mov edx, dword ptr [esp + 0x38]
            mov ecx, dword ptr [esp + 0x2c]
            mov esi, dword ptr [ebp + 0xbc]
            mov eax, dword ptr [edx + 0x2c]
            add eax, ecx
            movsx ecx, byte ptr [edi + esi + 0x2f]
            lea edx, [eax + 0x2c]
            add eax, 0x20
            push edx
            push eax
            movsx eax, byte ptr [edi + esi + 0x32]
            mov dword ptr [esp + 0x18], eax
            fild dword ptr [esp + 0x18]
            mov dword ptr [esp + 0x18], ecx
            _emit 0xd8
        _emit 0x0e
            fiadd dword ptr [esp + 0x18]
            call _ftol
            movsx edx, byte ptr [edi + esi + 0x31]
            mov dword ptr [esp + 0x18], edx
            push eax
            fild dword ptr [esp + 0x1c]
            movsx eax, byte ptr [edi + esi + 0x2e]
            _emit 0xd8
        _emit 0x0e
            mov dword ptr [esp + 0x1c], eax
            fiadd dword ptr [esp + 0x1c]
            call _ftol
            movsx ecx, byte ptr [edi + esi + 0x30]
            movsx edx, byte ptr [edi + esi + 0x2d]
            mov dword ptr [esp + 0x1c], ecx
            push eax
            fild dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x20], edx
            _emit 0xd8
        _emit 0x0e
            fiadd dword ptr [esp + 0x20]
            call _ftol
            mov ecx, dword ptr [esp + 0x28]
            push eax
            lea eax, [ebp + 0x8c]
            mov edx, ebx
            push eax
            push ecx
            mov ecx, ebp
            call SetBoner
            jmp L00409bc4
    L00409a1d:
            test byte ptr [ebp + 0x14], 4
            jne L00409bc8
            mov esi, dword ptr [ebp + 0xbc]
            mov al, byte ptr [esi + 0x2c]
            test al, al
            jne L00409bc8
            mov al, byte ptr [ebp + 4]
            test al, al
            jge L00409a44
            lea ebx, [ebp + 0x2c]
            jmp L00409a63
    L00409a44:
            mov ebx, dword ptr [ebp + 0xe8]
            test ebx, ebx
            jne L00409a63
            mov edx, dword ptr [ebp]
            mov ecx, dword ptr [edx + 0x28]
            movsx edx, al
            mov eax, dword ptr [ecx + 0x30]
            mov ecx, dword ptr [eax + edx*8 + 4]
            mov ebx, dword ptr [ecx]
            add ebx, 0x2c
    L00409a63:
            movsx edx, byte ptr [edi + esi + 0x32]
            movsx ecx, byte ptr [edi + esi + 0x2f]
            mov dword ptr [esp + 0x10], edx
            lea eax, [ebx + 0x24]
            fild dword ptr [esp + 0x10]
            mov edx, dword ptr [eax]
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax + 4]
            mov dword ptr [esp + 0x3c], edx
            fxch st(1)
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            mov edx, dword ptr [eax + 8]
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x44], edx
            faddp st(1), st(0)
            call _ftol
            movsx edx, byte ptr [edi + esi + 0x2e]
            movsx ecx, byte ptr [edi + esi + 0x31]
            mov dword ptr [esp + 0x18], edx
            mov dword ptr [esp + 0x10], ecx
            fild dword ptr [esp + 0x18]
            fild dword ptr [esp + 0x10]
            push eax
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(1), st(0)
            call _ftol
            movsx edx, byte ptr [edi + esi + 0x2d]
            movsx ecx, byte ptr [edi + esi + 0x30]
            mov dword ptr [esp + 0x1c], edx
            mov dword ptr [esp + 0x14], ecx
            fild dword ptr [esp + 0x1c]
            fild dword ptr [esp + 0x14]
            push eax
            _emit 0xd8
        _emit 0x0e
            fxch st(1)
            faddp st(1), st(0)
            call _ftol
            mov dl, al
            lea ecx, [esp + 0xa4]
            call MakeRotationMatrix
            lea eax, [ebp + 0x8c]
            lea ecx, [esp + 0x9c]
            push eax
            push ecx
            push ebx
            call BrMatrix34Mul
            mov eax, dword ptr [ebp + 0xbc]
            add esp, 0xc
            fld dword ptr [gFloat_0058935c]
            _emit 0xd8
        _emit 0x20
            fld dword ptr [eax + 0xc]
            fld dword ptr [eax + 0x18]
            fld dword ptr [eax + 0x10]
            fld dword ptr [eax + 0x1c]
            fxch st(2)
            _emit 0xd8
        _emit 0x08
            fld dword ptr [eax + 8]
            fxch st(5)
            fstp dword ptr [esp + 0x18]
            fxch st(3)
            fmul dword ptr [esp + 0x18]
            fld dword ptr [eax + 0x14]
            fxch st(4)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x18]
            fld st(1)
            fmul dword ptr [esp + 0x1c]
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fxch st(5)
            faddp st(1), st(0)
            fxch st(3)
            _emit 0xd8
        _emit 0x08
            fxch st(2)
            fstp dword ptr [esp + 0x4c]
            fxch st(2)
            fst dword ptr [esp + 0x68]
            fxch st(1)
            faddp st(3), st(0)
            lea edx, [ebp + 0x5c]
            lea eax, [esp + 0x48]
            push edx
            lea ecx, [esp + 0x58]
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fxch st(2)
            fstp dword ptr [esp + 0x54]
            fxch st(1)
            fstp dword ptr [esp + 0x4c]
            push eax
            push ecx
            fstp st(0)
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x60]
            fadd dword ptr [esp + 0x48]
            add esp, 0xc
            fstp dword ptr [ebx + 0x24]
            fld dword ptr [esp + 0x58]
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [ebx + 0x28]
            fld dword ptr [esp + 0x5c]
            fadd dword ptr [esp + 0x44]
            fstp dword ptr [ebx + 0x2c]
    L00409bc4:
            mov ebx, dword ptr [esp + 0x34]
    L00409bc8:
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x30]
            mov ecx, dword ptr [esp + 0x24]
            mov esi, dword ptr [esp + 0x2c]
            add edx, 0x34
            inc eax
            mov dword ptr [esp + 0x28], edx
            xor edx, edx
            mov dl, byte ptr [ebx + 0x29]
            add ecx, 0x30
            add esi, 0x3c
            add edi, 6
            cmp eax, edx
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x24], ecx
            mov dword ptr [esp + 0x2c], esi
            jl L004098f6
    L00409c02:
            pop ebx
            pop edi
            pop esi
            mov eax, 1
            pop ebp
            add esp, 0xbc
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
    }
}
