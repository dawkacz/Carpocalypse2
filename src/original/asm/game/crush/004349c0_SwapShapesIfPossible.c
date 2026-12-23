/* Original assembly of SwapShapesIfPossible. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004349c0
int C2_NAKED C2_HOOK_FASTCALL SwapShapesIfPossible(tCar_spec *pCar_spec) {
    __asm {
            sub esp, 0x48
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            xor esi, esi
            push edi
            mov ebx, dword ptr [ebp + 0x18d4]
            mov dword ptr [esp + 0x20], ebp
            cmp ebx, esi
            mov dword ptr [esp + 0x18], ebx
            je L00434f4d
            mov eax, dword ptr [ebx]
            cmp eax, esi
            je L00434f4d
            cmp dword ptr [ebx + 4], esi
            je L00434f4d
            cmp dword ptr [ebx + 0x1c], esi
            jne L00434a06
            mov dword ptr [ebx + 8], esi
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret
    L00434a06:
            xor ecx, ecx
            cmp eax, esi
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [esp + 0x24], esi
            mov dword ptr [esp + 0x28], esi
            jle L00434d10
            mov dword ptr [esp + 0x2c], esi
    L00434a20:
            mov edx, dword ptr [ebx + 4]
            xor eax, eax
            add esi, edx
            cmp dword ptr [esi + 8], eax
            jne L00434cec
            test byte ptr [ebx + 8], 4
            je L00434c07
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x14], eax
            cmp ecx, eax
            jle L00434c07
            mov dword ptr [esp + 0x10], eax
    L00434a4d:
            mov edi, dword ptr [esi]
            mov eax, dword ptr [esi + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            add edi, 0x38
            xor ebp, ebp
            lea edx, [ecx + eax + 0x18]
            mov eax, dword ptr [edi + 8]
            test eax, eax
            jle L00434af6
            xor ebx, ebx
    L00434a6c:
            mov eax, dword ptr [edi + 0x14]
            fld dword ptr [edx + 4]
            fld dword ptr [ebx + eax]
            fld dword ptr [ebx + eax + 4]
            fld dword ptr [ebx + eax + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x0a
            fxch st(3)
            fmulp st(1), st(0)
            lea ecx, [ebx + eax]
            faddp st(2), st(0)
            fmul dword ptr [edx + 8]
            faddp st(1), st(0)
            fadd dword ptr [ecx + 0xc]
            fcom dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L00434ae5
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fxch st(2)
            fchs
            _emit 0xd9
        _emit 0x01
            fxch st(1)
            fxch st(3)
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fst dword ptr [esp + 0x50]
            fxch st(1)
            fst dword ptr [esp + 0x54]
            fxch st(1)
            fadd dword ptr [edx + 4]
            fxch st(1)
            fadd dword ptr [edx + 8]
            fxch st(2)
            _emit 0xd8
        _emit 0x02
            fxch st(1)
            fstp dword ptr [edx + 4]
            fxch st(1)
            fstp dword ptr [edx + 8]
            _emit 0xd9
        _emit 0x1a
    L00434ae5:
            mov eax, dword ptr [edi + 8]
            inc ebp
            add ebx, 0x10
            cmp ebp, eax
            fstp st(0)
            jl L00434a6c
    L00434af6:
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [esi + 0x18]
            mov edx, dword ptr [esp + 0x10]
            add eax, 0x38
            xor edi, edi
            lea ebx, [edx + ecx]
            mov edx, dword ptr [eax + 8]
            test edx, edx
            mov dword ptr [esp + 0x30], ebx
            lea ebp, [ebx + 0x18]
            jle L00434b4f
            mov ecx, dword ptr [eax + 0x14]
    L00434b18:
            _emit 0xd9
        _emit 0x01
            fld dword ptr [ecx + 4]
            fld dword ptr [ebp + 4]
            fld dword ptr [ecx + 8]
            fxch st(3)
            _emit 0xd8
        _emit 0x4d
        _emit 0x00
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fxch st(1)
            fmul dword ptr [ebp + 8]
            faddp st(1), st(0)
            fadd dword ptr [ecx + 0xc]
            fcomp qword ptr [gCrushShapeOutsideTolerance]
            fnstsw ax
            test ah, 1
            jne L00434ba6
            inc edi
            add ecx, 0x10
            cmp edi, edx
            jl L00434b18
    L00434b4f:
            xor ecx, ecx
            xor edx, edx
            mov cx, word ptr [ebx + 0x28]
            mov edi, ebp
    L00434b59:
            mov ebx, dword ptr [esp + 0x18]
            mov eax, ecx
            _emit 0xd9
        _emit 0x07
            and eax, 3
            add eax, edx
            fcomp dword ptr [ebx + eax*4 + 0xbc]
            fnstsw ax
            test ah, 1
            jne L00434ba2
            _emit 0xd9
        _emit 0x07
            sar ecx, 2
            mov eax, ecx
            and eax, 3
            add eax, edx
            fcomp dword ptr [ebx + eax*4 + 0xcc]
            fnstsw ax
            test ah, 0x41
            je L00434ba2
            add edx, 8
            add edi, 4
            sar ecx, 2
            cmp edx, 0x18
            jl L00434b59
            mov edi, dword ptr [esp + 0x10]
            jmp L00434bca
    L00434ba2:
            mov ebx, dword ptr [esp + 0x30]
    L00434ba6:
            mov ecx, dword ptr [ebx + 0xc]
            mov edi, dword ptr [esp + 0x10]
            mov dword ptr [ebp], ecx
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [edi + edx + 0x10]
            lea eax, [edi + edx]
            mov dword ptr [eax + 0x1c], ecx
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [edi + edx + 0x14]
            lea eax, [edi + edx]
            mov dword ptr [eax + 0x20], ecx
    L00434bca:
            mov edx, dword ptr [esi + 0x18]
            lea ecx, [edi + edx + 0x18]
            call DRVector3TestForNan
            test eax, eax
            je L00434be4
            mov ecx, 0x58fbcc
            call PDEnterDebugger
    L00434be4:
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esi + 0xc]
            inc eax
            add edi, 0x38
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x10], edi
            jl L00434a4d
            mov ebx, dword ptr [esp + 0x18]
            mov ebp, dword ptr [esp + 0x20]
    L00434c07:
            test byte ptr [ebx + 8], 2
            je L00434cc8
            mov eax, dword ptr [esi + 4]
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [esp + 0x14], 0
            mov dword ptr [eax + 0x38], ecx
            mov eax, dword ptr [esi + 0xc]
            test eax, eax
            jle L00434cc0
            xor ebp, ebp
            xor edi, edi
    L00434c31:
            mov eax, dword ptr [gNet_mode]
            test eax, eax
            je L00434c6f
            mov edx, dword ptr [esi + 0x18]
            push 0x40200000
            push 0xc0200000
            lea ecx, [esp + 0x3c]
            lea ebx, [edi + edx + 0x18]
            mov edx, ebx
            call CompressVector3
            lea edx, [esp + 0x34]
            mov ecx, ebx
            push 0x40200000
            push 0xc0200000
            call ExpandVector3
            mov ebx, dword ptr [esp + 0x18]
    L00434c6f:
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [esi + 0x18]
            add ebp, 0xc
            mov edx, dword ptr [ecx + 0x44]
            mov eax, dword ptr [edi + eax + 0x18]
            add edi, 0x38
            mov dword ptr [edx + ebp - 0xc], eax
            mov edx, dword ptr [esi + 4]
            mov ecx, dword ptr [esi + 0x18]
            mov eax, dword ptr [edx + 0x44]
            mov ecx, dword ptr [edi + ecx - 0x1c]
            mov dword ptr [eax + ebp - 8], ecx
            mov eax, dword ptr [esi + 4]
            mov edx, dword ptr [esi + 0x18]
            mov ecx, dword ptr [eax + 0x44]
            mov eax, dword ptr [esp + 0x14]
            mov edx, dword ptr [edi + edx - 0x18]
            inc eax
            mov dword ptr [ecx + ebp - 4], edx
            mov ecx, dword ptr [esi + 0xc]
            cmp eax, ecx
            mov dword ptr [esp + 0x14], eax
            jl L00434c31
            mov ebp, dword ptr [esp + 0x20]
    L00434cc0:
            mov ecx, dword ptr [esi + 4]
            call FillInShape
    L00434cc8:
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            jne L00434cd7
            mov eax, dword ptr [esi + 4]
            mov dword ptr [esp + 0x1c], eax
    L00434cd7:
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            je L00434ce5
            mov ecx, dword ptr [esi + 4]
            mov dword ptr [eax + 0x34], ecx
    L00434ce5:
            mov edx, dword ptr [esi + 4]
            mov dword ptr [esp + 0x24], edx
    L00434cec:
            mov eax, dword ptr [esp + 0x28]
            mov esi, dword ptr [esp + 0x2c]
            mov ecx, dword ptr [ebx]
            inc eax
            add esi, 0x1c
            cmp eax, ecx
            mov dword ptr [esp + 0x28], eax
            mov dword ptr [esp + 0x2c], esi
            jl L00434a20
            mov ecx, dword ptr [esp + 0x1c]
            xor esi, esi
    L00434d10:
            cmp ecx, esi
            je L00434f4d
            mov eax, dword ptr [ebp + 8]
            mov edi, dword ptr [eax + 0x20]
            mov dword ptr [eax + 0x20], ecx
            mov ecx, dword ptr [ebp + 8]
            call UpdateCollisionObject
            mov ecx, ebp
            call GetCarOverallBoundsMinY
            mov eax, dword ptr [ebp + 8]
            fstp dword ptr [eax + 0x40]
            test byte ptr [ebx + 8], 4
            jne L00434ead
            mov eax, dword ptr [ebp + 8]
            mov dword ptr [esp + 0x10], 0x3bed7304
            mov dword ptr [esp + 0x40], 0
            mov dword ptr [esp + 0x44], 0
            mov ecx, dword ptr [eax + 0xb0]
            mov edx, dword ptr [eax + 0xb4]
            mov eax, dword ptr [eax + 0xb8]
            mov dword ptr [esp + 0x4c], ecx
            mov dword ptr [esp + 0x50], edx
            mov dword ptr [esp + 0x54], eax
            mov dword ptr [esp + 0x48], 0
    L00434d81:
            lea edx, [esp + 0x34]
            mov ecx, ebp
            call TestForCarInSensiblePlace
            test eax, eax
            jne L00434eab
            fld dword ptr [esp + 0x38]
            fld dword ptr [esp + 0x34]
            fmul dword ptr [esp + 0x40]
            fld dword ptr [esp + 0x3c]
            fxch st(2)
            fmul dword ptr [esp + 0x44]
            fxch st(2)
            fmul dword ptr [esp + 0x48]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fcomp dword ptr [gCrushSqrtHalf]
            fnstsw ax
            test ah, 0x41
            jne L00434dd1
            fld dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fstp dword ptr [esp + 0x10]
            jmp L00434df1
    L00434dd1:
            mov ecx, dword ptr [esp + 0x34]
            mov edx, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x3c]
            mov dword ptr [esp + 0x40], ecx
            mov dword ptr [esp + 0x44], edx
            mov dword ptr [esp + 0x48], eax
            mov dword ptr [esp + 0x10], 0x3bed7304
    L00434df1:
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x34]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 0x38]
            fxch st(1)
            fmul dword ptr [esp + 0x3c]
            fxch st(2)
            fst dword ptr [esp + 0x34]
            mov eax, dword ptr [ebp + 8]
            inc esi
            fxch st(1)
            fstp dword ptr [esp + 0x38]
            fxch st(1)
            fstp dword ptr [esp + 0x3c]
            cmp esi, 0xa
            fadd dword ptr [eax + 0xb0]
            fstp dword ptr [eax + 0xb0]
            mov eax, dword ptr [ebp + 8]
            fld dword ptr [esp + 0x38]
            fadd dword ptr [eax + 0xb4]
            fstp dword ptr [eax + 0xb4]
            mov eax, dword ptr [ebp + 8]
            fld dword ptr [esp + 0x3c]
            fadd dword ptr [eax + 0xb8]
            fstp dword ptr [eax + 0xb8]
            jl L00434d81
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [esp + 0x4c]
            mov dword ptr [ecx + 0xb0], edx
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [esp + 0x50]
            mov dword ptr [eax + 0xb4], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [esp + 0x54]
            mov dword ptr [edx + 0xb8], eax
            mov ecx, dword ptr [ebp + 8]
            mov dword ptr [ecx + 0x20], edi
            mov ecx, dword ptr [ebp + 8]
            call UpdateCollisionObject
            mov ecx, ebp
            call GetCarOverallBoundsMinY
            mov edx, dword ptr [ebp + 8]
            mov eax, 1
            fstp dword ptr [edx + 0x40]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x48
            ret
    L00434eab:
            xor esi, esi
    L00434ead:
            test byte ptr [ebx + 8], 8
            je L00434ece
            mov eax, dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 0x10]
            mov dword ptr [eax + 0x14], ecx
            mov edx, dword ptr [ebp + 8]
            mov eax, dword ptr [ebx + 0x14]
            mov dword ptr [edx + 0x18], eax
            mov ecx, dword ptr [ebp + 8]
            mov edx, dword ptr [ebx + 0x18]
            mov dword ptr [ecx + 0x1c], edx
    L00434ece:
            mov eax, dword ptr [ebx]
            xor ebp, ebp
            test eax, eax
            mov dword ptr [ebx + 8], esi
            jle L00434f38
            xor edi, edi
    L00434edb:
            mov edx, dword ptr [ebx + 4]
            mov eax, edi
            add eax, edx
            mov ecx, dword ptr [eax + 8]
            test ecx, ecx
            jne L00434f2e
            mov ecx, dword ptr [eax]
            mov edx, dword ptr [eax + 4]
            mov dword ptr [eax + 4], ecx
            mov ecx, dword ptr [eax + 0xc]
            xor esi, esi
            mov dword ptr [eax], edx
            test ecx, ecx
            jle L00434f2e
            xor ecx, ecx
    L00434efe:
            mov edx, dword ptr [eax + 0x18]
            add edx, ecx
            mov ebx, dword ptr [edx + 0x18]
            mov dword ptr [edx + 0xc], ebx
            mov edx, dword ptr [eax + 0x18]
            add edx, ecx
            mov ebx, dword ptr [edx + 0x1c]
            mov dword ptr [edx + 0x10], ebx
            mov edx, dword ptr [eax + 0x18]
            add edx, ecx
            inc esi
            add ecx, 0x38
            mov ebx, dword ptr [edx + 0x20]
            mov dword ptr [edx + 0x14], ebx
            mov edx, dword ptr [eax + 0xc]
            cmp esi, edx
            jl L00434efe
            mov ebx, dword ptr [esp + 0x18]
    L00434f2e:
            mov eax, dword ptr [ebx]
            inc ebp
            add edi, 0x1c
            cmp ebp, eax
            jl L00434edb
    L00434f38:
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [ebx + 0x28], 1
            xor edx, edx
            mov ecx, dword ptr [eax + 8]
            call SetCollisionInfoChildsDoNothing
    L00434f4d:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x48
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
    }
}
