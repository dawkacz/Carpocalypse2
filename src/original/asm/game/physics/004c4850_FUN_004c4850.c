/* Original assembly of FUN_004c4850. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c4850
void C2_NAKED C2_HOOK_FASTCALL FUN_004c4850(float* param_1, const float* param_2, int param_3, int param_4, float* param_5, const tU8* param_6) {
    __asm {
            sub esp, 0x1bc
            push ebx
            mov ebx, dword ptr [esp + 0x1c8]
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x1cc]
            push edi
            cmp esi, ebx
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x28], ecx
            mov dword ptr [esp + 0x10], esi
            jge L004c4954
            lea eax, [esi + esi*4]
            lea eax, [eax + eax*4]
            shl eax, 2
            mov dword ptr [esp + 0x14], eax
            lea eax, [ecx + esi*4]
            mov dword ptr [esp + 0x20], eax
    L004c4890:
            mov ecx, dword ptr [esp + 0x1dc]
            mov edx, dword ptr [esp + 0x10]
            xor eax, eax
            mov al, byte ptr [edx + ecx]
            mov edx, dword ptr [esp + 0x30]
            lea edi, [eax + eax*4]
            xor eax, eax
            lea edi, [edi + edi*4]
            shl edi, 4
            add edi, edx
            test esi, esi
            jle L004c48eb
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x1dc]
            mov dword ptr [esp + 0x1c], ecx
            lea ebp, [esp + 0x3c]
    L004c48c8:
            xor ecx, ecx
            add ebp, 4
            mov cl, byte ptr [eax + edx]
            inc eax
            fld dword ptr [edi + ecx*4]
            mov ecx, dword ptr [esp + 0x1c]
            fst dword ptr [ebp - 4]
            fstp dword ptr [ecx]
            add ecx, 0x190
            cmp eax, esi
            mov dword ptr [esp + 0x1c], ecx
            jl L004c48c8
    L004c48eb:
            xor ecx, ecx
            test esi, esi
            jle L004c492d
            mov edx, dword ptr [esp + 0x1d8]
    L004c48f8:
            fld dword ptr [gFLOAT_0058a8b8]
            lea edi, [esp + 0x3c]
            mov eax, edx
            mov ebp, esi
    L004c4906:
            fld dword ptr [edi]
            fmul dword ptr [eax]
            add eax, 4
            add edi, 4
            dec ebp
            faddp st(1), st(0)
            jne L004c4906
            mov eax, dword ptr [esp + 0x14]
            mov edi, dword ptr [esp + 0x28]
            add eax, ecx
            inc ecx
            add edx, 0x190
            cmp ecx, esi
            fstp dword ptr [edi + eax*4]
            jl L004c48f8
    L004c492d:
            mov eax, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x14]
            inc eax
            add edi, 4
            add edx, 0x64
            cmp eax, ebx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x20], edi
            mov dword ptr [esp + 0x14], edx
            jl L004c4890
    L004c4954:
            mov eax, esi
            cmp esi, ebx
            mov dword ptr [esp + 0x10], eax
            jge L004c4a5b
            mov edx, dword ptr [esp + 0x1d8]
            lea ecx, [esi + esi*4]
            lea ecx, [ecx + ecx*4]
            lea ecx, [esi + ecx*4]
            lea ebp, [edx + ecx*4]
            lea ecx, [edx + esi*4]
            mov dword ptr [esp + 0x14], ecx
            lea ecx, [esi + esi*4]
            mov dword ptr [esp + 0x34], ebp
            mov dword ptr [esp + 0x1c], ebp
            lea ecx, [ecx + ecx*4]
            shl ecx, 4
            add ecx, edx
            mov dword ptr [esp + 0x20], ecx
    L004c4993:
            mov ecx, dword ptr [esp + 0x1dc]
            xor edx, edx
            mov edi, dword ptr [esp + 0x30]
            mov dl, byte ptr [eax + ecx]
            mov ecx, dword ptr [esp + 0x28]
            mov eax, edx
            mov edx, dword ptr [esp + 0x1d8]
            lea eax, [eax + eax*4]
            lea eax, [eax + eax*4]
            shl eax, 4
            add eax, edi
            sub ecx, edx
            mov edi, esi
            mov dword ptr [esp + 0x2c], ecx
    L004c49c3:
            mov ecx, dword ptr [esp + 0x1dc]
            xor edx, edx
            add ebp, 4
            mov dl, byte ptr [edi + ecx]
            mov ecx, dword ptr [esp + 0x2c]
            inc edi
            mov edx, dword ptr [eax + edx*4]
            cmp edi, ebx
            mov dword ptr [ecx + ebp - 4], edx
            mov dword ptr [ebp - 4], 0
            jl L004c49c3
            test esi, esi
            jle L004c4a0f
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x14]
            mov edx, esi
    L004c49f7:
            mov dword ptr [eax], 0
            mov dword ptr [ecx], 0
            add eax, 4
            add ecx, 0x190
            dec edx
            jne L004c49f7
    L004c4a0f:
            mov ecx, dword ptr [esp + 0x34]
            mov eax, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x1c]
            mov edx, dword ptr [esp + 0x20]
            mov edi, dword ptr [esp + 0x14]
            mov dword ptr [ecx], 0x3f800000
            inc eax
            add ebp, 0x190
            add edx, 0x190
            add edi, 4
            add ecx, 0x194
            cmp eax, ebx
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x1c], ebp
            mov dword ptr [esp + 0x20], edx
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x34], ecx
            jl L004c4993
    L004c4a5b:
            xor eax, eax
            test esi, esi
            mov dword ptr [esp + 0x20], eax
            jle L004c4d22
            mov ebp, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x1d8]
            sub ecx, ebp
            mov dword ptr [esp + 0x1c], ebp
            lea edx, [ebp + esi*4 + 0x190]
            mov dword ptr [esp + 0x34], 0x64
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x38], ecx
    L004c4a91:
            fld dword ptr [ebp + eax*4]
            cmp esi, ebx
            mov dword ptr [esp + 0x18], 0
            fstp dword ptr [esp + 0x10]
            jge L004c4ad0
            mov ecx, ebx
            lea edx, [ebp + esi*4]
            sub ecx, esi
    L004c4aad:
            fld dword ptr [esp + 0x18]
            fld dword ptr [edx]
            fabs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c4ac6
            fstp st(0)
            fld dword ptr [esp + 0x18]
    L004c4ac6:
            fstp dword ptr [esp + 0x18]
            add edx, 4
            dec ecx
            jne L004c4aad
    L004c4ad0:
            fld dword ptr [esp + 0x18]
            fcomp qword ptr [gDOUBLE_0058a8c0]
            fnstsw ax
            test ah, 0x40
            jne L004c4ce4
            fld dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x10]
            fabs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c4b00
            fstp st(0)
            fld dword ptr [esp + 0x18]
    L004c4b00:
            cmp esi, ebx
            jge L004c4b19
            mov ecx, ebx
            lea eax, [ebp + esi*4]
            sub ecx, esi
    L004c4b0c:
            fld dword ptr [eax]
            fdiv st(0), st(1)
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L004c4b0c
    L004c4b19:
            fld dword ptr [esp + 0x10]
            fdiv st(0), st(1)
            cmp esi, ebx
            fld dword ptr [gFLOAT_0058a8b8]
            jge L004c4b41
            mov eax, ebx
            lea ecx, [ebp + esi*4]
            sub eax, esi
    L004c4b31:
            fld dword ptr [ecx]
            fld st(0)
            fmul st(0), st(1)
            add ecx, 4
            dec eax
            faddp st(2), st(0)
            fstp st(0)
            jne L004c4b31
    L004c4b41:
            fld st(1)
            fld st(2)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fcomp qword ptr [gDOUBLE_0058a8c0]
            faddp st(1), st(0)
            fnstsw ax
            fsqrt
            test ah, 0x41
            fabs
            je L004c4b60
            fchs
    L004c4b60:
            fxch st(1)
            fadd st(0), st(1)
            test ebx, ebx
            mov edi, 0
            fst dword ptr [esp + 0x10]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x14]
            jle L004c4c20
            mov eax, dword ptr [esp + 0x38]
            add eax, ebp
            mov dword ptr [esp + 0x24], eax
    L004c4b85:
            fld dword ptr [esp + 0x10]
            fmul dword ptr [eax]
            cmp esi, ebx
            jge L004c4bc0
            lea eax, [esi + esi*4]
            lea edx, [ebp + esi*4]
            lea ecx, [eax + eax*4]
            lea eax, [edi + ecx*4]
            mov ecx, dword ptr [esp + 0x1d8]
            lea ecx, [ecx + eax*4]
            mov eax, ebx
            sub eax, esi
    L004c4baa:
            fld dword ptr [ecx]
            fmul dword ptr [edx]
            add ecx, 0x190
            add edx, 4
            dec eax
            faddp st(1), st(0)
            jne L004c4baa
            mov eax, dword ptr [esp + 0x24]
    L004c4bc0:
            fdiv dword ptr [esp + 0x14]
            cmp esi, ebx
            jge L004c4c02
            lea eax, [esi + esi*4]
            lea edx, [ebp + esi*4]
            lea eax, [eax + eax*4]
            lea ecx, [edi + eax*4]
            mov eax, dword ptr [esp + 0x1d8]
            lea eax, [eax + ecx*4]
            mov ecx, ebx
            sub ecx, esi
    L004c4be3:
            fld st(0)
            fmul dword ptr [edx]
            add edx, 4
            add eax, 0x190
            dec ecx
            fsubr dword ptr [eax - 0x190]
            fstp dword ptr [eax - 0x190]
            jne L004c4be3
            mov eax, dword ptr [esp + 0x24]
    L004c4c02:
            fld dword ptr [esp + 0x10]
            fmul st(0), st(1)
            inc edi
            add eax, 4
            cmp edi, ebx
            mov dword ptr [esp + 0x24], eax
            fsubr dword ptr [eax - 4]
            fstp dword ptr [eax - 4]
            fstp st(0)
            jl L004c4b85
    L004c4c20:
            mov ecx, dword ptr [esp + 0x20]
            inc ecx
            cmp ecx, ebx
            jge L004c4cc8
            mov edx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x34]
            add edx, eax
            mov eax, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x30]
            lea eax, [eax + edx*4]
            mov edx, ebx
            sub edx, ecx
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x2c], edx
    L004c4c4e:
            fld dword ptr [esp + 0x10]
            fmul dword ptr [eax]
            cmp esi, ebx
            jge L004c4c75
            mov eax, ebx
            lea edx, [ebp + esi*4]
            mov ecx, edi
            sub eax, esi
    L004c4c62:
            fld dword ptr [ecx]
            fmul dword ptr [edx]
            add ecx, 4
            add edx, 4
            dec eax
            faddp st(1), st(0)
            jne L004c4c62
            mov eax, dword ptr [esp + 0x24]
    L004c4c75:
            fdiv dword ptr [esp + 0x14]
            cmp esi, ebx
            jge L004c4c9e
            mov ecx, ebx
            lea edx, [ebp + esi*4]
            mov eax, edi
            sub ecx, esi
    L004c4c87:
            fld st(0)
            fmul dword ptr [edx]
            add edx, 4
            add eax, 4
            dec ecx
            fsubr dword ptr [eax - 4]
            fstp dword ptr [eax - 4]
            jne L004c4c87
            mov eax, dword ptr [esp + 0x24]
    L004c4c9e:
            fld dword ptr [esp + 0x10]
            fmul st(0), st(1)
            mov ecx, dword ptr [esp + 0x2c]
            add edi, 0x190
            fsubr dword ptr [eax]
            add eax, 0x190
            dec ecx
            mov dword ptr [esp + 0x24], eax
            mov dword ptr [esp + 0x2c], ecx
            fstp dword ptr [eax - 0x190]
            fstp st(0)
            jne L004c4c4e
    L004c4cc8:
            mov ecx, dword ptr [esp + 0x1c]
            cmp esi, ebx
            fmul st(0), st(1)
            fchs
            fstp dword ptr [ecx]
            fstp st(0)
            jge L004c4ce4
            mov ecx, ebx
            lea edi, [ebp + esi*4]
            sub ecx, esi
            xor eax, eax
            rep stosd
    L004c4ce4:
            mov eax, dword ptr [esp + 0x20]
            mov ecx, dword ptr [esp + 0x34]
            mov edi, dword ptr [esp + 0x30]
            mov edx, dword ptr [esp + 0x1c]
            inc eax
            add ebp, 0x190
            add ecx, 0x64
            add edi, 0x190
            add edx, 0x194
            cmp eax, esi
            mov dword ptr [esp + 0x20], eax
            mov dword ptr [esp + 0x34], ecx
            mov dword ptr [esp + 0x30], edi
            mov dword ptr [esp + 0x1c], edx
            jl L004c4a91
    L004c4d22:
            cmp esi, ebx
            mov edx, esi
            jge L004c4f2e
            lea eax, [esi + esi*4]
            lea eax, [eax + eax*4]
            shl eax, 2
            mov dword ptr [esp + 0x10], eax
            lea eax, [esi + esi*4]
            lea eax, [eax + eax*4]
            lea ecx, [esi + eax*4]
            mov eax, dword ptr [esp + 0x28]
            lea ebp, [eax + ecx*4]
    L004c4d49:
            cmp edx, ebx
            mov dword ptr [esp + 0x18], 0
            jge L004c4d7e
            mov ecx, ebx
            mov esi, ebp
            sub ecx, edx
    L004c4d5b:
            fld dword ptr [esp + 0x18]
            fld dword ptr [esi]
            fabs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c4d74
            fstp st(0)
            fld dword ptr [esp + 0x18]
    L004c4d74:
            fstp dword ptr [esp + 0x18]
            add esi, 4
            dec ecx
            jne L004c4d5b
    L004c4d7e:
            fld dword ptr [esp + 0x18]
            fcomp dword ptr [gFLOAT_0058a8b8]
            fnstsw ax
            test ah, 0x40
            jne L004c4f14
            cmp edx, ebx
            jge L004c4dac
            mov ecx, ebx
            mov eax, ebp
            sub ecx, edx
    L004c4d9d:
            fld dword ptr [eax]
            fdiv dword ptr [esp + 0x18]
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L004c4d9d
    L004c4dac:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp edx, ebx
            jge L004c4dcc
            mov eax, ebx
            mov ecx, ebp
            sub eax, edx
    L004c4dbc:
            fld dword ptr [ecx]
            fld st(0)
            fmul st(0), st(1)
            add ecx, 4
            dec eax
            faddp st(2), st(0)
            fstp st(0)
            jne L004c4dbc
    L004c4dcc:
            fld dword ptr [ebp]
            fcomp qword ptr [gDOUBLE_0058a8c0]
            fsqrt
            fnstsw ax
            test ah, 0x41
            fabs
            je L004c4de2
            fchs
    L004c4de2:
            fld st(0)
            fadd dword ptr [ebp]
            fld st(1)
            test ebx, ebx
            fmul st(0), st(1)
            fxch st(1)
            fstp dword ptr [ebp]
            mov edi, 0
            fstp dword ptr [esp + 0x14]
            jle L004c4e74
    L004c4dfd:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp edx, ebx
            jge L004c4e2f
            mov eax, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x1d8]
            add eax, edi
            mov ecx, ebp
            lea esi, [esi + eax*4]
            mov eax, ebx
            sub eax, edx
    L004c4e1d:
            fld dword ptr [ecx]
            fmul dword ptr [esi]
            add ecx, 4
            add esi, 0x190
            dec eax
            faddp st(1), st(0)
            jne L004c4e1d
    L004c4e2f:
            fdiv dword ptr [esp + 0x14]
            cmp edx, ebx
            fstp dword ptr [esp + 0x1c]
            jge L004c4e6f
            mov ecx, dword ptr [esp + 0x10]
            mov esi, ebp
            lea eax, [edi + ecx]
            mov ecx, dword ptr [esp + 0x1d8]
            lea eax, [ecx + eax*4]
            mov ecx, ebx
            sub ecx, edx
    L004c4e52:
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esi]
            add esi, 4
            add eax, 0x190
            dec ecx
            fsubr dword ptr [eax - 0x190]
            fstp dword ptr [eax - 0x190]
            jne L004c4e52
    L004c4e6f:
            inc edi
            cmp edi, ebx
            jl L004c4dfd
    L004c4e74:
            lea eax, [edx + 1]
            cmp eax, ebx
            jge L004c4eef
            mov ecx, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x28]
            add ecx, edx
            lea edi, [esi + ecx*4 + 0x190]
            mov ecx, ebx
            sub ecx, eax
            mov dword ptr [esp + 0x2c], ecx
    L004c4e94:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp edx, ebx
            jge L004c4eb5
            mov eax, ebx
            mov esi, edi
            mov ecx, ebp
            sub eax, edx
    L004c4ea6:
            fld dword ptr [esi]
            fmul dword ptr [ecx]
            add ecx, 4
            add esi, 4
            dec eax
            faddp st(1), st(0)
            jne L004c4ea6
    L004c4eb5:
            fdiv dword ptr [esp + 0x14]
            cmp edx, ebx
            fstp dword ptr [esp + 0x1c]
            jge L004c4ede
            mov ecx, ebx
            mov eax, edi
            mov esi, ebp
            sub ecx, edx
    L004c4ec9:
            fld dword ptr [esp + 0x1c]
            fmul dword ptr [esi]
            add esi, 4
            add eax, 4
            dec ecx
            fsubr dword ptr [eax - 4]
            fstp dword ptr [eax - 4]
            jne L004c4ec9
    L004c4ede:
            mov eax, dword ptr [esp + 0x2c]
            add edi, 0x190
            dec eax
            mov dword ptr [esp + 0x2c], eax
            jne L004c4e94
    L004c4eef:
            fmul dword ptr [esp + 0x18]
            lea eax, [edx + 1]
            cmp eax, ebx
            fchs
            fstp dword ptr [ebp]
            jge L004c4f14
            mov ecx, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x28]
            add ecx, eax
            lea edi, [esi + ecx*4]
            mov ecx, ebx
            sub ecx, eax
            xor eax, eax
            rep stosd
    L004c4f14:
            mov ecx, dword ptr [esp + 0x10]
            inc edx
            add ebp, 0x194
            add ecx, 0x64
            cmp edx, ebx
            mov dword ptr [esp + 0x10], ecx
            jl L004c4d49
    L004c4f2e:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1bc
            ret 0x10
            nop
            nop
            nop
            nop
            nop
    }
}
