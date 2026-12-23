/* Original assembly of FUN_004c5830. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c5830
undefined4 C2_NAKED C2_HOOK_FASTCALL FUN_004c5830(br_scalar* param_1, int param_2, undefined4* param_3) {
    __asm {
            sub esp, 0x38
            push ebx
            push ebp
            push esi
            push edi
            test edx, edx
            mov dword ptr [esp + 0x20], ecx
            mov dword ptr [esp + 0x3c], 0
            jle L004c5872
            mov esi, dword ptr [esp + 0x4c]
            mov ebp, edx
            mov ebx, esi
    L004c584f:
            mov ecx, edx
            xor eax, eax
            mov edi, ebx
            rep stosd
            lea eax, [edx*4]
            mov dword ptr [esi], 0x3f800000
            add ebx, eax
            lea eax, [edx*4 + 4]
            add esi, eax
            dec ebp
            jne L004c584f
    L004c5872:
            xor ebp, ebp
            xor ebx, ebx
            cmp edx, ebp
            jle L004c5b3a
            mov esi, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x4c]
            sub eax, esi
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x2c], ebp
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x40], eax
    L004c5898:
            cmp ebx, edx
            mov dword ptr [esp + 0x10], 0
            jge L004c58ce
            mov ecx, edx
            lea edi, [esi + ebp]
            sub ecx, ebx
    L004c58ab:
            fld dword ptr [esp + 0x10]
            fld dword ptr [edi]
            fabs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c58c4
            fstp st(0)
            fld dword ptr [esp + 0x10]
    L004c58c4:
            fstp dword ptr [esp + 0x10]
            add edi, 4
            dec ecx
            jne L004c58ab
    L004c58ce:
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gDOUBLE_0058a8c0]
            fnstsw ax
            test ah, 0x40
            je L004c58ec
            mov dword ptr [esp + 0x3c], 1
            jmp L004c5b13
    L004c58ec:
            cmp ebx, edx
            jge L004c5906
            mov ecx, edx
            lea eax, [esi + ebp]
            sub ecx, ebx
    L004c58f7:
            fld dword ptr [eax]
            fdiv dword ptr [esp + 0x10]
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L004c58f7
    L004c5906:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp ebx, edx
            jge L004c5927
            mov eax, edx
            lea ecx, [esi + ebp]
            sub eax, ebx
    L004c5917:
            fld dword ptr [ecx]
            fld st(0)
            fmul st(0), st(1)
            add ecx, 4
            dec eax
            faddp st(2), st(0)
            fstp st(0)
            jne L004c5917
    L004c5927:
            fld dword ptr [ebp + esi]
            add ebp, esi
            fcomp qword ptr [gDOUBLE_0058a8c0]
            mov dword ptr [esp + 0x34], ebp
            fsqrt
            fnstsw ax
            test ah, 0x41
            fabs
            je L004c5944
            fchs
    L004c5944:
            fld st(0)
            fadd dword ptr [ebp]
            mov eax, dword ptr [esp + 0x14]
            fld st(1)
            fmul st(0), st(1)
            fxch st(1)
            fstp dword ptr [ebp]
            test eax, eax
            fstp dword ptr [esp + 0x24]
            jl L004c59e6
            mov eax, dword ptr [esp + 0x40]
            lea ecx, [eax + esi]
            lea eax, [ebx + 1]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x30], eax
    L004c5974:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp ebx, edx
            jge L004c599d
            mov eax, edx
            mov esi, ebp
            sub eax, ebx
    L004c5984:
            fld dword ptr [esi]
            fmul dword ptr [ecx]
            lea edi, [edx*4]
            add esi, 4
            add ecx, edi
            dec eax
            faddp st(1), st(0)
            jne L004c5984
            mov esi, dword ptr [esp + 0x1c]
    L004c599d:
            fdiv dword ptr [esp + 0x24]
            cmp ebx, edx
            fstp dword ptr [esp + 0x28]
            jge L004c59d0
            mov eax, dword ptr [esp + 0x18]
            mov esi, edx
            mov ecx, ebp
            sub esi, ebx
    L004c59b3:
            fld dword ptr [esp + 0x28]
            fmul dword ptr [ecx]
            lea edi, [edx*4]
            add ecx, 4
            fsubr dword ptr [eax]
            fstp dword ptr [eax]
            add eax, edi
            dec esi
            jne L004c59b3
            mov esi, dword ptr [esp + 0x1c]
    L004c59d0:
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x30]
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x30], eax
            jne L004c5974
    L004c59e6:
            lea eax, [ebx + 1]
            cmp eax, edx
            jge L004c5aef
            mov ecx, dword ptr [esp + 0x2c]
            mov edi, dword ptr [esp + 0x4c]
            lea esi, [ecx + eax]
            lea esi, [edi + esi*4]
            lea edi, [ebx + edx]
            add edi, ecx
            mov ecx, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x30], esi
            lea ecx, [ecx + edi*4]
            mov dword ptr [esp + 0x18], ecx
            mov ecx, edx
            sub ecx, eax
            mov dword ptr [esp + 0x38], ecx
    L004c5a1b:
            fld dword ptr [gFLOAT_0058a8b8]
            cmp ebx, edx
            jge L004c5a3e
            mov eax, dword ptr [esp + 0x18]
            mov edi, edx
            mov ecx, ebp
            sub edi, ebx
    L004c5a2f:
            fld dword ptr [ecx]
            fmul dword ptr [eax]
            add eax, 4
            add ecx, 4
            dec edi
            faddp st(1), st(0)
            jne L004c5a2f
    L004c5a3e:
            fdiv dword ptr [esp + 0x24]
            cmp ebx, edx
            fstp dword ptr [esp + 0x44]
            fld dword ptr [gFLOAT_0058a8b8]
            jge L004c5a7c
            lea eax, [edx + 1]
            mov ecx, dword ptr [esp + 0x20]
            imul eax, ebx
            mov edi, edx
            lea eax, [ecx + eax*4]
            mov ecx, esi
            sub edi, ebx
    L004c5a63:
            fld dword ptr [ecx]
            fmul dword ptr [eax]
            lea ebp, [edx*4]
            add eax, 4
            add ecx, ebp
            dec edi
            faddp st(1), st(0)
            jne L004c5a63
            mov ebp, dword ptr [esp + 0x34]
    L004c5a7c:
            fdiv dword ptr [esp + 0x24]
            cmp ebx, edx
            fstp dword ptr [esp + 0x28]
            jge L004c5ac4
            mov eax, dword ptr [esp + 0x18]
            mov edi, edx
            mov ecx, ebp
            sub edi, ebx
    L004c5a92:
            fld dword ptr [esp + 0x44]
            fmul dword ptr [ecx]
            fld dword ptr [esp + 0x28]
            fxch st(1)
            fsubr dword ptr [eax]
            lea ebp, [edx*4]
            add eax, 4
            add ecx, 4
            fstp dword ptr [eax - 4]
            fmul dword ptr [ecx - 4]
            fsubr dword ptr [esi]
            fstp dword ptr [esi]
            add esi, ebp
            dec edi
            jne L004c5a92
            mov esi, dword ptr [esp + 0x30]
            mov ebp, dword ptr [esp + 0x34]
    L004c5ac4:
            mov ecx, dword ptr [esp + 0x18]
            lea eax, [edx*4]
            add ecx, eax
            mov eax, dword ptr [esp + 0x38]
            add esi, 4
            dec eax
            mov dword ptr [esp + 0x30], esi
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x38], eax
            jne L004c5a1b
            mov esi, dword ptr [esp + 0x1c]
    L004c5aef:
            fmul dword ptr [esp + 0x10]
            lea eax, [ebx + 1]
            cmp eax, edx
            fchs
            fstp dword ptr [ebp]
            jge L004c5b0f
            mov ecx, dword ptr [esp + 0x14]
            lea edi, [esi + ecx + 4]
            mov ecx, edx
            sub ecx, eax
            xor eax, eax
            rep stosd
    L004c5b0f:
            mov ebp, dword ptr [esp + 0x14]
    L004c5b13:
            mov eax, dword ptr [esp + 0x2c]
            inc ebx
            add eax, edx
            add ebp, 4
            mov dword ptr [esp + 0x2c], eax
            lea eax, [edx*4]
            add esi, eax
            cmp ebx, edx
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x14], ebp
            jl L004c5898
    L004c5b3a:
            mov eax, dword ptr [esp + 0x3c]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x38
            ret 4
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
