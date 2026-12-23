/* Original assembly of CullPlacementFaces. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// UNLABELED: CARMA2_HW 0x00423320
int C2_NAKED C2_HOOK_FASTCALL CullPlacementFaces(tPhysics_object* pObject, tPhysics_shape* pShape, br_matrix34* pMat) {
    __asm {
            sub esp, 0x3c
            mov eax, dword ptr [esp + 0x40]
            push ebx
            mov ebx, dword ptr [ecx]
            push ebp
            push esi
            mov esi, edx
            push edi
            mov dword ptr [esp + 0x14], ecx
            lea edi, [esi + 0x1c]
            xor ebp, ebp
            push eax
            lea edx, [esi + 4]
            mov ecx, edi
            mov dword ptr [esp + 0x14], ebp
            mov dword ptr [esp + 0x1c], edi
            add ebx, 0x2c
            call GetNewBoundingBox
            lea edx, [esi + 0x10]
            mov ecx, edi
            mov esi, 3
    L00423358:
            fld dword ptr [ecx]
            fcomp dword ptr [edx - 0xc]
            fnstsw ax
            test ah, 0x41
            jne L00423369
            mov eax, dword ptr [edx - 0xc]
            mov dword ptr [ecx], eax
    L00423369:
            fld dword ptr [ecx + 0xc]
            fcomp dword ptr [edx]
            fnstsw ax
            test ah, 1
            je L0042337a
            mov eax, dword ptr [edx]
            mov dword ptr [ecx + 0xc], eax
    L0042337a:
            add ecx, 4
            add edx, 4
            dec esi
            jne L00423358
            push ebx
            lea ecx, [esp + 0x20]
            push edi
            push ecx
            call BrMatrix34ApplyV
            fld dword ptr [esp + 0x28]
            fadd dword ptr [ebx + 0x24]
            lea esi, [esp + 0x34]
            add esp, 0xc
            mov ecx, edi
            lea edx, [esp + 0x2c]
            lea eax, [ebx + 8]
            sub esi, ebx
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esp + 0x20]
            fadd dword ptr [ebx + 0x28]
            mov edi, 3
            fstp dword ptr [esp + 0x20]
            fld dword ptr [esp + 0x24]
            fadd dword ptr [ebx + 0x2c]
            fstp dword ptr [esp + 0x24]
    L004233c7:
            fld dword ptr [ecx + 0xc]
            fsub dword ptr [ecx]
            fld dword ptr [eax - 8]
            fld dword ptr [eax - 4]
            fld dword ptr [eax]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [edx - 4]
            fxch st(1)
            fstp dword ptr [edx]
            add ecx, 4
            add edx, 0xc
            fstp dword ptr [esi + eax]
            add eax, 0xc
            dec edi
            fstp st(0)
            jne L004233c7
            mov edi, dword ptr [esp + 0x14]
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [edi + 0x174]
            mov dx, word ptr [edi + 0x176]
            sub edx, eax
            lea ecx, [eax + eax*4]
            shl ecx, 4
            add ecx, offset gFace_list__car
            test edx, edx
            jle L0042368d
    L00423426:
            fld dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x1c]
            fsub dword ptr [ecx + 4]
            fxch st(1)
            fsub dword ptr [ecx + 0xc]
            fld dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [ecx + 0x3c]
            fxch st(2)
            fsub dword ptr [ecx + 8]
            fxch st(1)
            fmulp st(4), st(0)
            fxch st(1)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            lea edx, [esp + 0x30]
            mov esi, 3
            fmul dword ptr [ecx + 0x38]
            faddp st(1), st(0)
            fld st(0)
            fst dword ptr [esp + 0x50]
    L00423465:
            fld dword ptr [edx - 8]
            fld dword ptr [ecx + 0x34]
            fld dword ptr [edx - 4]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [edx]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 0x3c]
            faddp st(1), st(0)
            fst dword ptr [esp + 0x50]
            fcomp dword ptr [gFLOAT_00589978]
            fnstsw ax
            test ah, 1
            je L00423497
            fadd dword ptr [esp + 0x50]
            jmp L0042349d
    L00423497:
            fld dword ptr [esp + 0x50]
            faddp st(2), st(0)
    L0042349d:
            add edx, 0xc
            dec esi
            jne L00423465
            fst dword ptr [esp + 0x50]
            fld st(1)
            fcomp dword ptr [gFLOAT_005899a0]
            fnstsw ax
            test ah, 0x41
            jne L004234c5
            fcomp dword ptr [gFLOAT_005899a0]
            fnstsw ax
            test ah, 0x41
            je L00423508
            jmp L004234c7
    L004234c5:
            fstp st(0)
    L004234c7:
            fcomp dword ptr [gFLOAT_005899a4]
            fnstsw ax
            test ah, 1
            je L004234e5
            fld dword ptr [esp + 0x50]
            fcomp dword ptr [gFLOAT_005899a4]
            fnstsw ax
            test ah, 1
            jne L0042350a
    L004234e5:
            mov eax, dword ptr [ecx]
            test eax, eax
            je L004234f3
            mov edx, dword ptr [eax + 4]
            cmp byte ptr [edx], 0x21
            je L0042350a
    L004234f3:
            mov eax, dword ptr [eax + 4]
            cmp byte ptr [eax], 0x3e
            jne L00423517
            mov eax, dword ptr [ecx + 0x40]
            or al, 0x80
            mov dword ptr [ecx + 0x40], eax
            jmp L0042366d
    L00423508:
            fstp st(0)
    L0042350a:
            mov eax, dword ptr [ecx + 0x40]
            or al, 0x80
            mov dword ptr [ecx + 0x40], eax
            jmp L0042366d
    L00423517:
            mov esi, dword ptr [esp + 0x18]
            lea edx, [ebx + 8]
            mov edi, 3
    L00423523:
            fld dword ptr [edx]
            fld dword ptr [ebx + 0x2c]
            fld dword ptr [ebx + 0x24]
            fld dword ptr [edx - 8]
            fld dword ptr [edx - 4]
            fld dword ptr [ebx + 0x28]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [edx]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(4), st(0)
            fld dword ptr [edx - 8]
            fxch st(3)
            fmulp st(1), st(0)
            faddp st(3), st(0)
            fmul dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 4]
            fld dword ptr [edx - 4]
            fld dword ptr [ecx + 8]
            fxch st(2)
            fmulp st(4), st(0)
            fxch st(3)
            faddp st(2), st(0)
            fmulp st(2), st(0)
            fld dword ptr [esi]
            fsub dword ptr [gFLOAT_005899a0]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            fadd st(0), st(2)
            fld st(1)
            fxch st(1)
            fstp dword ptr [esp + 0x50]
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 1
            je L004235da
            fstp st(0)
            fstp st(0)
            fld dword ptr [ecx + 0x14]
            fld dword ptr [edx - 4]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [edx - 8]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx]
            faddp st(1), st(0)
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 1
            je L0042364a
            fld dword ptr [ecx + 0x20]
            fld dword ptr [edx - 4]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [edx - 8]
            fld dword ptr [ecx + 0x24]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx]
            faddp st(1), st(0)
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 1
            je L0042364a
            jmp L00423642
    L004235da:
            fld dword ptr [esi + 0xc]
            fadd st(0), st(2)
            fsub dword ptr [gFLOAT_005899a4]
            fstp dword ptr [esp + 0x50]
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            jne L0042364a
            fld dword ptr [ecx + 0x14]
            fld dword ptr [edx - 4]
            fld dword ptr [ecx + 0x10]
            fld dword ptr [edx - 8]
            fld dword ptr [ecx + 0x18]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx]
            faddp st(1), st(0)
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0042364a
            fld dword ptr [ecx + 0x20]
            fld dword ptr [edx - 4]
            fld dword ptr [ecx + 0x1c]
            fld dword ptr [edx - 8]
            fld dword ptr [ecx + 0x24]
            fxch st(3)
            fmulp st(4), st(0)
            fmulp st(1), st(0)
            faddp st(2), st(0)
            fmul dword ptr [edx]
            faddp st(1), st(0)
            fcomp dword ptr [esp + 0x50]
            fnstsw ax
            test ah, 0x41
            jne L0042364a
    L00423642:
            mov eax, dword ptr [ecx + 0x40]
            or al, 0x80
            mov dword ptr [ecx + 0x40], eax
    L0042364a:
            add esi, 4
            add edx, 0xc
            dec edi
            jne L00423523
            mov edx, dword ptr [ecx + 0x40]
            mov eax, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x14]
            and dl, 0x7f
            inc eax
            mov dword ptr [ecx + 0x40], edx
            mov dword ptr [esp + 0x10], eax
    L0042366d:
            xor edx, edx
            xor eax, eax
            mov dx, word ptr [edi + 0x174]
            mov ax, word ptr [edi + 0x176]
            inc ebp
            sub eax, edx
            add ecx, 0x50
            cmp ebp, eax
            jl L00423426
    L0042368d:
            mov eax, dword ptr [esp + 0x10]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 4
            nop
            nop
            nop
            nop
            nop
    }
}
