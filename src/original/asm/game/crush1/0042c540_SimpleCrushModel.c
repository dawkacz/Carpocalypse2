/* Original assembly of SimpleCrushModel. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042c540
void C2_NAKED C2_HOOK_FASTCALL SimpleCrushModel(br_model* pModel, int pCount, float* pPoints, float* pDir, float* pBounds) {
    __asm {
            mov eax, 0x1050
            call _chkstk
            push ebx
            push ebp
            push esi
            push edi
            mov edi, ecx
            mov esi, edx
            test edi, edi
            mov dword ptr [esp + 0x18], edi
            je L0042c896
            cmp word ptr [edi + 0x10], 0x400
            jbe L0042c570
            mov ecx, offset gMatchFloat_0058fa98
            call PDFatalError
    L0042c570:
            cmp esi, 1
            jl L0042c896
            cmp esi, 4
            jle L0042c583
            mov esi, 4
    L0042c583:
            mov edx, dword ptr [esp + 0x1064]
            mov ebp, 1
            cmp esi, ebp
            mov eax, dword ptr [edx]
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x30], eax
            mov eax, dword ptr [edx + 8]
            mov dword ptr [esp + 0x34], ecx
            mov dword ptr [esp + 0x38], eax
            jle L0042c639
            add edx, 0xc
            dec esi
            lea ebx, [esp + 0x40]
            mov dword ptr [esp + 0x10], esi
    L0042c5b7:
            xor esi, esi
            mov edi, 1
            test ebp, ebp
            jle L0042c60f
            lea ecx, [esp + 0x34]
    L0042c5c6:
            fld dword ptr [ecx - 4]
            _emit 0xd8
        _emit 0x22
            fabs
            fcomp dword ptr [gFloat_00589a70]
            fnstsw ax
            test ah, 1
            je L0042c603
            _emit 0xd9
        _emit 0x01
            fsub dword ptr [edx + 4]
            fabs
            fcomp dword ptr [gFloat_00589a70]
            fnstsw ax
            test ah, 1
            je L0042c603
            fld dword ptr [ecx + 4]
            fsub dword ptr [edx + 8]
            fabs
            fcomp dword ptr [gFloat_00589a70]
            fnstsw ax
            test ah, 1
            jne L0042c60d
    L0042c603:
            inc esi
            add ecx, 0xc
            cmp esi, ebp
            jl L0042c5c6
            jmp L0042c60f
    L0042c60d:
            xor edi, edi
    L0042c60f:
            test edi, edi
            je L0042c627
            mov ecx, dword ptr [edx]
            inc ebp
            mov dword ptr [ebx - 4], ecx
            mov eax, dword ptr [edx + 4]
            mov dword ptr [ebx], eax
            mov ecx, dword ptr [edx + 8]
            mov dword ptr [ebx + 4], ecx
            add ebx, 0xc
    L0042c627:
            mov eax, dword ptr [esp + 0x10]
            add edx, 0xc
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L0042c5b7
            mov edi, dword ptr [esp + 0x18]
    L0042c639:
            mov edx, dword ptr [gMax_crush_dist_sq]
            lea eax, [esp + 0x30]
            push edx
            push eax
            mov edx, ebp
            mov ecx, edi
            call TooFarToCrush
            test eax, eax
            jne L0042c896
            mov ebx, dword ptr [esp + 0x1068]
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x03
            fxch st(2)
            fst dword ptr [esp + 0x10]
            fxch st(1)
            fst dword ptr [esp + 0x14]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fld st(2)
            fmul st(0), st(3)
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0042c6b5
            fdivr qword ptr [gDOUBLE_00589a60]
            _emit 0xd9
        _emit 0x03
            fld dword ptr [ebx + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp st(2)
            fstp dword ptr [esp + 0x28]
            jmp L0042c6c5
    L0042c6b5:
            fstp st(0)
            fld dword ptr [gFLOAT_00589a54]
            mov dword ptr [esp + 0x28], 0
    L0042c6c5:
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            jne L0042c6de
            mov dword ptr [esp + 0x14], 0
            jmp L0042c701
    L0042c6de:
            fld dword ptr [esp + 0x28]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov dword ptr [esp + 0x14], 1
            fnstsw ax
            test ah, 0x41
            je L0042c701
            mov dword ptr [esp + 0x14], 2
    L0042c701:
            cmp word ptr [edi + 0x10], 0
            mov dword ptr [esp + 0x10], 0
            jbe L0042c859
    L0042c714:
            mov edi, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x18]
            and edi, 0xffff
            mov eax, dword ptr [edx + 8]
            mov edx, ebp
            lea ecx, [edi + edi*4]
            lea esi, [eax + ecx*8]
            lea ecx, [esp + 0x30]
            push ecx
            mov ecx, esi
            call DistSq
            fcom dword ptr [gMax_crush_dist_sq]
            fnstsw ax
            test ah, 0x41
            jne L0042c752
            fstp st(0)
            mov dword ptr [esp + 0x1c], 0
            jmp L0042c764
    L0042c752:
            fmul dword ptr [gFloat_00589a78]
            fsqrt
            fsubr dword ptr [gFLOAT_00589a54]
            fstp dword ptr [esp + 0x1c]
    L0042c764:
            fld dword ptr [esp + 0x1c]
            fcomp dword ptr [gCrushZero]
            fld dword ptr [esp + 0x1c]
            lea ecx, [esp + edi*4 + 0x60]
            _emit 0xd9
        _emit 0x19
            fnstsw ax
            test ah, 0x40
            jne L0042c840
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x106c]
            fld dword ptr [eax + edx*4]
            fld dword ptr [esi + edx*4]
            fld dword ptr [eax + edx*4 + 0xc]
            lea edi, [edx*4]
            fld dword ptr [esi + edi]
            fld dword ptr [ebx + edi]
            fxch st(3)
            fsubp st(4), st(0)
            fsubp st(1), st(0)
            fxch st(1)
            fdivp st(2), st(0)
            fdiv dword ptr [ebx + edi]
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fcomp dword ptr [esp + 0x20]
            fnstsw ax
            test ah, 1
            jne L0042c7cb
            fstp st(0)
            fld dword ptr [esp + 0x20]
    L0042c7cb:
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x41
            je L0042c7e2
            fstp st(0)
            mov dword ptr [ecx], 0
            jmp L0042c7f5
    L0042c7e2:
            fld dword ptr [esp + 0x1c]
            fcomp st(1)
            fnstsw ax
            test ah, 0x41
            jne L0042c7f3
            _emit 0xd9
        _emit 0x19
            jmp L0042c7f5
    L0042c7f3:
            fstp st(0)
    L0042c7f5:
            _emit 0xd9
        _emit 0x01
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 0x40
            jne L0042c840
            _emit 0xd9
        _emit 0x01
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ebx + 4]
            fld dword ptr [ebx + 8]
            _emit 0xd9
        _emit 0x01
            fxch st(2)
            fmulp st(4), st(0)
            fmulp st(2), st(0)
            _emit 0xd8
        _emit 0x0b
            _emit 0xd9
        _emit 0x06
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fxch st(1)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fadd dword ptr [esp + 0x24]
            fxch st(2)
            fadd dword ptr [esi + 4]
            fxch st(1)
            fadd dword ptr [esi + 8]
            fxch st(2)
            _emit 0xd9
        _emit 0x1e
            fstp dword ptr [esi + 4]
            fstp dword ptr [esi + 8]
    L0042c840:
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x18]
            inc eax
            cmp ax, word ptr [edx + 0x10]
            mov dword ptr [esp + 0x10], eax
            jb L0042c714
            mov edi, edx
    L0042c859:
            lea eax, [esp + 0x60]
            mov edx, ebx
            push eax
            mov ecx, edi
            call FUN_004c7f40
            mov ax, word ptr [edi + 0x20]
            test al, 0x20
            je L0042c889
            mov ecx, dword ptr [edi + 0x28]
            test ecx, ecx
            je L0042c889
            mov dword ptr [ecx], 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1050
            ret 0xc
    L0042c889:
            or al, 0x20
            mov dword ptr [edi + 0x24], 0x431590
            mov word ptr [edi + 0x20], ax
    L0042c896:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x1050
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
            nop
            nop
    }
}
