/* Original assembly of FUN_004c53b0. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c53b0
void C2_NAKED C2_HOOK_FASTCALL FUN_004c53b0(float* pMatrix, float* pData, float* pJoint_data, float* pJoint_dt, int pCount) {
    __asm {
            sub esp, 0x2d4
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x2e8]
            push esi
            cmp ebp, 0xa
            push edi
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x24], ecx
            jl L004c5706
            test ebp, ebp
            jle L004c570e
            mov esi, edx
            mov ebx, ebp
    L004c53de:
            mov ecx, ebp
            xor eax, eax
            mov edi, edx
            rep stosd
            lea eax, [ebp*4]
            mov dword ptr [esi], 0x3f800000
            add edx, eax
            lea eax, [ebp*4 + 4]
            add esi, eax
            dec ebx
            jne L004c53de
            test ebp, ebp
            jle L004c570e
            mov edx, dword ptr [esp + 0x24]
            xor edi, edi
            mov ecx, 1
            mov dword ptr [esp + 0x20], edi
            lea eax, [edx + ebp*4]
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x28], edx
            mov dword ptr [esp + 0x14], eax
            jmp L004c5435
    L004c5429:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x20]
    L004c5435:
            fld dword ptr [edx + edi]
            lea eax, [ecx - 1]
            mov esi, ebp
            fstp dword ptr [esp + 0x64]
            imul esi, eax
            fld dword ptr [edx + edi]
            fabs
            fstp dword ptr [esp + 0x1c]
            mov word ptr [esp + 0x104], si
            cmp ecx, ebp
            mov byte ptr [esp + 0x3c], al
            mov esi, 1
            jge L004c54c6
            lea edx, [edx + edi + 4]
            lea ebx, [esp + 0x68]
            lea edi, [esp + 0x106]
    L004c5471:
            fld dword ptr [edx]
            fcom dword ptr [gFLOAT_0058a8b8]
            fnstsw ax
            test ah, 0x40
            jne L004c54bc
            fld dword ptr [esp + 0x1c]
            fxch st(1)
            fabs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L004c5499
            fstp st(0)
            fld dword ptr [esp + 0x1c]
    L004c5499:
            mov eax, ecx
            mov byte ptr [esp + esi + 0x3c], cl
            imul eax, ebp
            fstp dword ptr [esp + 0x1c]
            mov word ptr [edi], ax
            mov eax, dword ptr [edx]
            mov dword ptr [ebx], eax
            inc esi
            add edi, 2
            mov dword ptr [edx], 0
            add ebx, 4
            jmp L004c54be
    L004c54bc:
            fstp st(0)
    L004c54be:
            inc ecx
            add edx, 4
            cmp ecx, ebp
            jl L004c5471
    L004c54c6:
            fld dword ptr [esp + 0x1c]
            fcomp qword ptr [gDOUBLE_0058a8c0]
            fnstsw ax
            test ah, 0x40
            jne L004c56cc
            test esi, esi
            jle L004c54f4
            lea eax, [esp + 0x64]
            mov ecx, esi
    L004c54e5:
            fld dword ptr [eax]
            fdiv dword ptr [esp + 0x1c]
            add eax, 4
            dec ecx
            fstp dword ptr [eax - 4]
            jne L004c54e5
    L004c54f4:
            fld dword ptr [gFLOAT_0058a8b8]
            test esi, esi
            jle L004c5514
            lea eax, [esp + 0x64]
            mov ecx, esi
    L004c5504:
            fld dword ptr [eax]
            fld st(0)
            fmul st(0), st(1)
            add eax, 4
            dec ecx
            faddp st(2), st(0)
            fstp st(0)
            jne L004c5504
    L004c5514:
            fld dword ptr [esp + 0x64]
            fcomp qword ptr [gDOUBLE_0058a8c0]
            fsqrt
            fnstsw ax
            test ah, 0x41
            fabs
            je L004c552b
            fchs
    L004c552b:
            fld dword ptr [esp + 0x64]
            mov ecx, dword ptr [esp + 0x18]
            fadd st(0), st(1)
            lea eax, [ecx - 1]
            test eax, eax
            fst dword ptr [esp + 0x64]
            fmul st(0), st(1)
            fstp dword ptr [esp + 0x30]
            jl L004c55c0
            mov ebx, dword ptr [esp + 0x2c]
            mov edx, ecx
            mov dword ptr [esp + 0x10], edx
    L004c5550:
            fld dword ptr [gFLOAT_0058a8b8]
            test esi, esi
            jle L004c557d
            lea ecx, [esp + 0x64]
            lea eax, [esp + 0x104]
            mov edx, esi
    L004c5567:
            xor edi, edi
            add ecx, 4
            mov di, word ptr [eax]
            add eax, 2
            dec edx
            fld dword ptr [ebx + edi*4]
            fmul dword ptr [ecx - 4]
            faddp st(1), st(0)
            jne L004c5567
    L004c557d:
            fdiv dword ptr [esp + 0x30]
            test esi, esi
            fstp dword ptr [esp + 0x34]
            jle L004c55b2
            lea edx, [esp + 0x104]
            lea ecx, [esp + 0x64]
            mov edi, esi
    L004c5596:
            fld dword ptr [esp + 0x34]
            fmul dword ptr [ecx]
            xor eax, eax
            add ecx, 4
            mov ax, word ptr [edx]
            add edx, 2
            dec edi
            fsubr dword ptr [ebx + eax*4]
            lea eax, [ebx + eax*4]
            fstp dword ptr [eax]
            jne L004c5596
    L004c55b2:
            mov eax, dword ptr [esp + 0x10]
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004c5550
    L004c55c0:
            cmp dword ptr [esp + 0x18], ebp
            jge L004c56bb
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x2f0]
            mov ebx, dword ptr [esp + 0x14]
            lea ebp, [edx + ecx + 4]
            mov ecx, dword ptr [esp + 0x18]
            sub eax, ecx
            mov dword ptr [esp + 0x10], eax
    L004c55eb:
            fld dword ptr [gFLOAT_0058a8b8]
            xor eax, eax
            test esi, esi
            jle L004c5611
            lea edi, [esp + 0x64]
    L004c55fb:
            xor ecx, ecx
            add edi, 4
            mov cl, byte ptr [esp + eax + 0x3c]
            inc eax
            cmp eax, esi
            fld dword ptr [ebx + ecx*4]
            fmul dword ptr [edi - 4]
            faddp st(1), st(0)
            jl L004c55fb
    L004c5611:
            fdiv dword ptr [esp + 0x30]
            test esi, esi
            fstp dword ptr [esp + 0x38]
            fld dword ptr [gFLOAT_0058a8b8]
            jle L004c5647
            lea ecx, [esp + 0x64]
            lea eax, [esp + 0x104]
            mov edx, esi
    L004c5630:
            xor edi, edi
            add ecx, 4
            mov di, word ptr [eax]
            add eax, 2
            dec edx
            fld dword ptr [ebp + edi*4]
            fmul dword ptr [ecx - 4]
            faddp st(1), st(0)
            jne L004c5630
    L004c5647:
            fdiv dword ptr [esp + 0x30]
            xor eax, eax
            test esi, esi
            fstp dword ptr [esp + 0x34]
            jle L004c5696
            lea edi, [esp + 0x104]
            lea ecx, [esp + 0x64]
    L004c5660:
            fld dword ptr [esp + 0x38]
            fmul dword ptr [ecx]
            xor edx, edx
            add ecx, 4
            mov dl, byte ptr [esp + eax + 0x3c]
            add edi, 2
            fsubr dword ptr [ebx + edx*4]
            lea edx, [ebx + edx*4]
            fstp dword ptr [edx]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [ecx - 4]
            xor edx, edx
            inc eax
            mov dx, word ptr [edi - 2]
            cmp eax, esi
            fsubr dword ptr [ebp + edx*4]
            lea edx, [ebp + edx*4]
            fstp dword ptr [edx]
            jl L004c5660
    L004c5696:
            mov eax, dword ptr [esp + 0x2f0]
            add ebp, 4
            shl eax, 2
            add ebx, eax
            mov eax, dword ptr [esp + 0x10]
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L004c55eb
            mov ebp, dword ptr [esp + 0x2f0]
    L004c56bb:
            fmul dword ptr [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x20]
            mov edx, dword ptr [esp + 0x28]
            fchs
            fstp dword ptr [edx + ecx]
    L004c56cc:
            mov ebx, dword ptr [esp + 0x28]
            mov edi, dword ptr [esp + 0x14]
            mov edx, dword ptr [esp + 0x20]
            lea eax, [ebp*4]
            add ebx, eax
            add edi, eax
            mov eax, dword ptr [esp + 0x18]
            add edx, 4
            inc eax
            mov dword ptr [esp + 0x28], ebx
            mov dword ptr [esp + 0x18], eax
            dec eax
            cmp eax, ebp
            mov dword ptr [esp + 0x14], edi
            mov dword ptr [esp + 0x20], edx
            jl L004c5429
            jmp L004c570e
    L004c5706:
            push edx
            mov edx, ebp
            call FUN_004c5830
    L004c570e:
            mov eax, dword ptr [esp + 0x2e8]
            test eax, eax
            je L004c5818
            mov edx, dword ptr [esp + 0x2ec]
            test edx, edx
            je L004c5818
            mov ecx, dword ptr [esp + 0x24]
            fld dword ptr [eax]
            fdiv dword ptr [ecx]
            mov ecx, 1
            cmp ebp, ecx
            fstp dword ptr [esp + 0x154]
            jle L004c57b8
            mov edx, dword ptr [esp + 0x24]
            lea ebx, [esp + 0x158]
            add eax, 4
            lea edx, [edx + ebp*4]
            mov dword ptr [esp + 0x14], edx
    L004c5759:
            fld dword ptr [gFLOAT_0058a8b8]
            test ecx, ecx
            jle L004c577f
            mov edx, dword ptr [esp + 0x14]
            lea esi, [esp + 0x154]
            mov edi, ecx
    L004c5770:
            fld dword ptr [edx]
            fmul dword ptr [esi]
            add edx, 4
            add esi, 4
            dec edi
            faddp st(1), st(0)
            jne L004c5770
    L004c577f:
            fld dword ptr [eax]
            lea edx, [ebp + 1]
            mov esi, dword ptr [esp + 0x24]
            imul edx, ecx
            fsub st(0), st(1)
            fdiv dword ptr [esi + edx*4]
            mov esi, dword ptr [esp + 0x14]
            lea edx, [ebp*4]
            inc ecx
            add esi, edx
            add eax, 4
            add ebx, 4
            cmp ecx, ebp
            mov dword ptr [esp + 0x14], esi
            fstp dword ptr [ebx - 4]
            fstp st(0)
            jl L004c5759
            mov edx, dword ptr [esp + 0x2ec]
    L004c57b8:
            test ebp, ebp
            jle L004c5818
            mov ecx, dword ptr [esp + 0x2c]
            lea edi, [ebp*4]
            mov eax, edx
            mov dword ptr [esp + 0x10], ebp
            lea ebx, [ecx + edi]
            sub ecx, edx
            mov dword ptr [esp + 0x38], ecx
    L004c57d6:
            fld dword ptr [ecx + eax]
            fmul dword ptr [esp + 0x154]
            cmp ebp, 1
            fstp dword ptr [eax]
            jle L004c5807
            lea edx, [esp + 0x158]
            mov ecx, ebx
            lea esi, [ebp - 1]
    L004c57f3:
            fld dword ptr [ecx]
            fmul dword ptr [edx]
            add ecx, edi
            add edx, 4
            dec esi
            fadd dword ptr [eax]
            fstp dword ptr [eax]
            jne L004c57f3
            mov ecx, dword ptr [esp + 0x38]
    L004c5807:
            mov edx, dword ptr [esp + 0x10]
            add eax, 4
            add ebx, 4
            dec edx
            mov dword ptr [esp + 0x10], edx
            jne L004c57d6
    L004c5818:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x2d4
            ret 0xc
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
