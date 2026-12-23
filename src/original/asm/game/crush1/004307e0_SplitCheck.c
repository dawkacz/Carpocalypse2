/* Original assembly of SplitCheck. crush1.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004307e0
int C2_NAKED C2_HOOK_FASTCALL SplitCheck(tCar_spec* pCar, int pMode, const br_vector3* pLine, br_scalar pHeight, br_vector4* pPlane) {
    __asm {
            sub esp, 0x44
            mov eax, dword ptr [ecx + 0x1b4]
            push ebx
            xor ebx, ebx
            push ebp
            push esi
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x1c], ecx
            je L00430803
            cmp dword ptr [ecx + 0x1d4], ebx
            je L00430d74
    L00430803:
            fld dword ptr [ecx + 0x4c8]
            fcomp qword ptr [gDOUBLE_00589a60]
            fnstsw ax
            test ah, 0x40
            je L00430d74
            mov eax, dword ptr [ecx + 0x18d4]
            cmp eax, ebx
            mov dword ptr [esp + 0x20], eax
            je L00430d74
            cmp byte ptr [eax + 0x144], bl
            jne L00430d74
            cmp byte ptr [eax + 0x4b8], bl
            jne L00430d74
            mov edi, dword ptr [ecx + 8]
            mov eax, edx
            add edi, 0x24
            sub eax, ebx
            fld dword ptr [edi + 0xc]
            fsub dword ptr [edi]
            fld dword ptr [edi + 0x14]
            fsub dword ptr [edi + 8]
            fld dword ptr [edi + 0x10]
            fsub dword ptr [edi + 4]
            fxch st(2)
            fst dword ptr [esp + 0x30]
            fmul dword ptr [gFLOAT_00589a28]
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a28]
            fld dword ptr [edi]
            fld dword ptr [edi + 0xc]
            fld dword ptr [edi + 0x14]
            fxch st(5)
            fst dword ptr [esp + 0x34]
            fxch st(4)
            fstp dword ptr [esp + 0x24]
            fxch st(1)
            fadd dword ptr [esp + 0x24]
            fxch st(1)
            fsub dword ptr [esp + 0x24]
            fxch st(3)
            fmul dword ptr [gFLOAT_00589a28]
            fxch st(2)
            fst dword ptr [esp + 0x2c]
            fadd dword ptr [edi + 8]
            fxch st(4)
            fsub dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esp + 0x28]
            fstp dword ptr [esp + 0x3c]
            fxch st(2)
            fstp dword ptr [esp + 0x44]
            fstp dword ptr [esp + 0x48]
            fstp dword ptr [esp + 0x50]
            je L0043090b
            dec eax
            jne L00430d74
            mov esi, dword ptr [esp + 0x60]
            mov eax, dword ptr [esp + 0x5c]
            lea ebp, [esi + 0xc]
            mov dword ptr [esi], ebx
            mov dword ptr [esi + 4], 0x3f800000
            mov dword ptr [esi + 8], ebx
            mov dword ptr [ebp], eax
            mov ecx, dword ptr [edi + 0x10]
            mov edx, dword ptr [edi + 4]
            push ecx
            push edx
            push 0x3ca3d70a
            mov ecx, ebp
            call QuantizeWithinBounds
            test eax, eax
            jne L00430bb1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x44
            ret 0xc
    L0043090b:
            mov esi, dword ptr [esp + 0x58]
            fld dword ptr [esi]
            fabs
            fcomp dword ptr [gFLOAT_00589a7c]
            fnstsw ax
            test ah, 0x41
            jne L00430a60
            fld dword ptr [edi + 4]
            fld dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fxch st(1)
            fmulp st(2), st(0)
            fld dword ptr [esi + 4]
            fxch st(2)
            fsubp st(1), st(0)
            fld dword ptr [esi + 8]
            fxch st(1)
            fdiv dword ptr [esi]
            lea ecx, [esp + 0x5c]
            fstp dword ptr [esp + 0x5c]
            fld dword ptr [edi + 0x10]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fsubp st(1), st(0)
            fdiv dword ptr [esi]
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [edi + 0xc]
            mov edx, dword ptr [edi]
            push eax
            push edx
            push 0x3ca3d70a
            call QuantizeWithinBounds
            test eax, eax
            je L00430a60
            mov eax, dword ptr [edi + 0xc]
            mov ecx, dword ptr [edi]
            push eax
            push ecx
            push 0x3ca3d70a
            lea ecx, [esp + 0x1c]
            call QuantizeWithinBounds
            test eax, eax
            je L00430a60
            fld dword ptr [esp + 0x10]
            fadd dword ptr [esp + 0x5c]
            fmul dword ptr [gFLOAT_00589a2c]
            fcom dword ptr [esp + 0x3c]
            fnstsw ax
            test ah, 1
            jne L00430a5e
            fcomp dword ptr [esp + 0x48]
            fnstsw ax
            test ah, 0x41
            je L00430a60
            fld dword ptr [esp + 0x10]
            fsub dword ptr [esp + 0x5c]
            fld dword ptr [esp + 0x34]
            fchs
            fld st(1)
            fld st(1)
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld st(2)
            fxch st(2)
            fmul st(0), st(3)
            mov esi, dword ptr [esp + 0x60]
            fld st(4)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esi]
            fxch st(1)
            fstp dword ptr [esi + 8]
            mov dword ptr [esi + 4], ebx
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00430a1f
            fdivr qword ptr [gDOUBLE_00589a60]
            mov dword ptr [esi + 4], ebx
            fld st(0)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi]
            fstp dword ptr [esi + 8]
            fstp st(0)
            fstp st(0)
            jmp L00430a31
    L00430a1f:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esi], 0x3f800000
            mov dword ptr [esi + 4], ebx
            mov dword ptr [esi + 8], ebx
    L00430a31:
            fld dword ptr [edi + 4]
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fmul dword ptr [esp + 0x5c]
            fxch st(2)
            fstp dword ptr [esp + 0x2c]
            mov edx, dword ptr [esp + 0x5c]
            mov dword ptr [esp + 0x28], 0
            fmul dword ptr [esp + 0x2c]
            fxch st(1)
            mov dword ptr [esp + 0x24], edx
            jmp L00430ba9
    L00430a5e:
            fstp st(0)
    L00430a60:
            fld dword ptr [esi + 4]
            fabs
            fcomp dword ptr [gFLOAT_00589a7c]
            fnstsw ax
            test ah, 0x41
            jne L00430d74
            fld dword ptr [edi]
            fmul dword ptr [esi]
            fld dword ptr [esi + 8]
            fxch st(1)
            fsubp st(1), st(0)
            fld dword ptr [esi + 8]
            fxch st(1)
            fdiv dword ptr [esi + 4]
            lea ecx, [esp + 0x58]
            fstp dword ptr [esp + 0x58]
            fld dword ptr [edi + 0xc]
            fmul dword ptr [esi]
            fsubp st(1), st(0)
            fdiv dword ptr [esi + 4]
            fstp dword ptr [esp + 0x14]
            mov eax, dword ptr [edi + 0x14]
            mov edx, dword ptr [edi + 8]
            push eax
            push edx
            push 0x3ca3d70a
            call QuantizeWithinBounds
            test eax, eax
            je L00430d74
            mov eax, dword ptr [edi + 0x14]
            mov ecx, dword ptr [edi + 8]
            push eax
            push ecx
            push 0x3ca3d70a
            lea ecx, [esp + 0x20]
            call QuantizeWithinBounds
            test eax, eax
            je L00430d74
            fld dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x58]
            fmul dword ptr [gFLOAT_00589a2c]
            fcom dword ptr [esp + 0x44]
            fnstsw ax
            test ah, 1
            jne L00430d72
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            je L00430d74
            fld dword ptr [esp + 0x30]
            fld dword ptr [esp + 0x14]
            fsub dword ptr [esp + 0x58]
            fxch st(1)
            fchs
            fld st(0)
            fld st(2)
            fxch st(1)
            fst dword ptr [esp + 0x18]
            fmul dword ptr [esp + 0x18]
            fld st(3)
            fxch st(2)
            fmul st(0), st(4)
            mov esi, dword ptr [esp + 0x60]
            fld st(3)
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esi]
            fxch st(1)
            fstp dword ptr [esi + 8]
            mov dword ptr [esi + 4], ebx
            fsqrt
            fcom dword ptr [gFLOAT_00589a5c]
            fxch st(1)
            fxch st(2)
            fxch st(1)
            fnstsw ax
            test ah, 0x41
            jne L00430b70
            fdivr qword ptr [gDOUBLE_00589a60]
            mov dword ptr [esi + 4], ebx
            fld st(0)
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi]
            fstp dword ptr [esi + 8]
            fstp st(0)
            fstp st(0)
            jmp L00430b82
    L00430b70:
            fstp st(0)
            fstp st(0)
            fstp st(0)
            mov dword ptr [esi], 0x3f800000
            mov dword ptr [esi + 4], ebx
            mov dword ptr [esi + 8], ebx
    L00430b82:
            fld dword ptr [esi + 8]
            mov edx, dword ptr [edi]
            mov eax, dword ptr [esp + 0x58]
            fld dword ptr [esi]
            mov dword ptr [esp + 0x24], edx
            mov dword ptr [esp + 0x28], 0
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul dword ptr [esp + 0x58]
            fxch st(1)
            mov dword ptr [esp + 0x2c], eax
    L00430ba9:
            faddp st(1), st(0)
            lea ebp, [esi + 0xc]
            fstp dword ptr [ebp]
    L00430bb1:
            fld dword ptr [esi]
            mov ecx, dword ptr [esp + 0x1c]
            fabs
            mov edx, dword ptr [ecx + 0xe10]
            fcomp dword ptr [gCrushSqrtHalf]
            mov ecx, dword ptr [edx + 0x18]
            add ecx, 0x34
            fnstsw ax
            test ah, 0x41
            jne L00430bd6
            xor edx, edx
            jmp L00430bf2
    L00430bd6:
            fld dword ptr [esi + 4]
            fabs
            fcomp dword ptr [gCrushSqrtHalf]
            mov edx, 1
            fnstsw ax
            test ah, 0x41
            je L00430bf2
            mov edx, 2
    L00430bf2:
            lea eax, [edx + 1]
            mov dword ptr [esp + 0x60], edx
            lea ebx, [edx + 2]
            mov edi, 3
            cdq
            fld dword ptr [esi + 4]
            idiv edi
            fld dword ptr [esi + 8]
            fld dword ptr [esi]
            fld dword ptr [ebp]
            mov eax, ebx
            mov ebx, edi
            mov edi, dword ptr [esp + 0x60]
            shl edi, 2
            fld dword ptr [esi + edi]
            fld dword ptr [ecx + edi]
            mov dword ptr [esp + edi + 0x24], 0
            mov edi, edx
            cdq
            fld dword ptr [ecx + edi*4]
            idiv ebx
            lea eax, [edi*4]
            fadd dword ptr [ecx + edi*4 + 0xc]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + eax + 0x24]
            fld dword ptr [ecx + edx*4]
            fadd dword ptr [ecx + edx*4 + 0xc]
            lea ebx, [edx*4]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + ebx + 0x24]
            fxch st(5)
            fmul dword ptr [esp + 0x28]
            fxch st(4)
            fmul dword ptr [esp + 0x2c]
            faddp st(4), st(0)
            fxch st(2)
            fmul dword ptr [esp + 0x24]
            fxch st(4)
            fsub dword ptr [gFLOAT_00589aa8]
            fxch st(4)
            faddp st(3), st(0)
            fsubp st(2), st(0)
            fdivp st(1), st(0)
            fchs
            fst dword ptr [esp + 0x18]
            fcompp
            fnstsw ax
            test ah, 1
            jne L00430d74
            mov eax, dword ptr [esp + 0x60]
            fld dword ptr [ecx + eax*4 + 0xc]
            fsub dword ptr [gFLOAT_00589aac]
            fld dword ptr [esp + 0x18]
            fcompp
            fnstsw ax
            test ah, 0x41
            je L00430d74
            mov eax, dword ptr [esp + 0x20]
            fld dword ptr [eax + 0x55c]
            fld dword ptr [esi + 4]
            fld dword ptr [eax + 0x560]
            fld dword ptr [eax + 0x558]
            fxch st(2)
            fmulp st(3), st(0)
            fmul dword ptr [esi + 8]
            fxch st(1)
            fmul dword ptr [esi]
            fxch st(1)
            faddp st(2), st(0)
            faddp st(1), st(0)
            fsub dword ptr [ebp]
            fcomp dword ptr [gCrushZero]
            fnstsw ax
            test ah, 1
            je L00430d0b
            fld dword ptr [esi]
            fchs
            fstp dword ptr [esi]
            fld dword ptr [esi + 4]
            fchs
            fstp dword ptr [esi + 4]
            fld dword ptr [esi + 8]
            fchs
            fstp dword ptr [esi + 8]
            fld dword ptr [ebp]
            fchs
            fstp dword ptr [ebp]
    L00430d0b:
            push 0x3f800000
            push 0xbf800000
            mov edx, esi
            lea ecx, [esp + 0x2c]
            call CompressVector3
            mov ecx, dword ptr [ebp]
            push 0x40200000
            push 0xc0200000
            push ecx
            call DRScalarToU16
            lea edx, [esp + 0x24]
            mov ecx, esi
            push 0x3f800000
            push 0xbf800000
            mov word ptr [esp + 0x32], ax
            call ExpandVector3
            mov ecx, dword ptr [esp + 0x2a]
            push 0x40200000
            push 0xc0200000
            call DRU16ToScalar
            fstp dword ptr [ebp]
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x44
            ret 0xc
    L00430d72:
            fstp st(0)
    L00430d74:
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            add esp, 0x44
            ret 0xc
    }
}
