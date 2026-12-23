/* Original assembly of FUN_00437480. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00437480
void C2_NAKED C2_HOOK_FASTCALL FUN_00437480(tPhysics_joint* pJoint, tCar_crush_detach_data* pDetach_data, tCar_crush_flap_data* pFlap_data, br_model* pModel, tPhysics_object* pObject, br_vector3* pPoint) {
    __asm {
            sub esp, 0xc
            push ebx
            mov ebx, dword ptr [esp + 0x18]
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ecx, dword ptr [esp + 0x2c]
            mov edi, dword ptr [esp + 0x20]
            test ecx, ecx
            mov ebp, edx
            mov dword ptr [esi], 3
            je L004374b3
            mov edx, dword ptr [ecx]
            lea eax, [esi + 8]
            mov dword ptr [eax], edx
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esi + 0xc], edx
            mov ecx, dword ptr [ecx + 8]
            jmp L00437527
    L004374b3:
            test edi, edi
            lea eax, [esi + 8]
            je L004374f3
            xor ecx, ecx
            mov cx, word ptr [edi + 0xa]
            lea edx, [ecx + ecx*4]
            mov ecx, dword ptr [ebx + 8]
            mov edx, dword ptr [ecx + edx*8]
            xor ecx, ecx
            mov dword ptr [eax], edx
            mov cx, word ptr [edi + 0xa]
            mov edx, dword ptr [ebx + 8]
            lea ecx, [ecx + ecx*4]
            mov ecx, dword ptr [edx + ecx*8 + 4]
            mov dword ptr [esi + 0xc], ecx
            xor ecx, ecx
            mov cx, word ptr [edi + 0xa]
            lea edx, [ecx + ecx*4]
            mov ecx, dword ptr [ebx + 8]
            mov edx, dword ptr [ecx + edx*8 + 8]
            mov dword ptr [esi + 0x10], edx
            jmp L0043752a
    L004374f3:
            mov edx, dword ptr [ebx + 8]
            xor ecx, ecx
            mov cx, word ptr [ebp + 0x30]
            lea ecx, [ecx + ecx*4]
            mov ecx, dword ptr [edx + ecx*8]
            mov dword ptr [eax], ecx
            xor ecx, ecx
            mov cx, word ptr [ebp + 0x30]
            lea edx, [ecx + ecx*4]
            mov ecx, dword ptr [ebx + 8]
            mov edx, dword ptr [ecx + edx*8 + 4]
            xor ecx, ecx
            mov dword ptr [esi + 0xc], edx
            mov cx, word ptr [ebp + 0x30]
            mov edx, dword ptr [ebx + 8]
            lea ecx, [ecx + ecx*4]
            mov ecx, dword ptr [edx + ecx*8 + 8]
    L00437527:
            mov dword ptr [esi + 0x10], ecx
    L0043752a:
            mov edx, dword ptr [esp + 0x28]
            mov ecx, dword ptr [edx]
            lea edx, [esp + 0x10]
            add ecx, 0x2c
            push ecx
            push eax
            push edx
            call BrMatrix34ApplyP
            mov eax, dword ptr [esp + 0x34]
            add esp, 0xc
            mov ecx, dword ptr [eax + 0x228]
            mov edx, dword ptr [ecx]
            lea ecx, [esi + 0x14]
            add edx, 0x2c
            push edx
            lea edx, [esp + 0x14]
            call DrMatrix34ApplyLPInverse
            xor edx, edx
            mov dword ptr [esi + 0x50], 2
            xor ecx, ecx
            lea eax, [esi + 0x58]
    L0043756c:
            mov dword ptr [eax - 4], edx
            mov dword ptr [eax], edx
            inc ecx
            add eax, 0x20
            cmp ecx, dword ptr [esi + 0x50]
            jl L0043756c
            cmp edi, edx
            je L004378c2
            xor eax, eax
            mov ecx, dword ptr [ebx + 8]
            mov ax, word ptr [edi + 0xe]
            lea ebp, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            fld dword ptr [ecx + ebp*8]
            lea eax, [eax + eax*4]
            fsub dword ptr [ecx + eax*8]
            xor eax, eax
            fstp dword ptr [esi + 0x5c]
            mov ax, word ptr [edi + 0xe]
            mov ecx, dword ptr [ebx + 8]
            lea ebp, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            fld dword ptr [ecx + ebp*8 + 4]
            lea eax, [eax + eax*4]
            fsub dword ptr [ecx + eax*8 + 4]
            xor eax, eax
            fstp dword ptr [esi + 0x60]
            mov ax, word ptr [edi + 0xe]
            mov ecx, dword ptr [ebx + 8]
            lea ebp, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            fld dword ptr [ecx + ebp*8 + 8]
            lea eax, [eax + eax*4]
            fsub dword ptr [ecx + eax*8 + 8]
            fst dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x5c]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x60]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437647
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x64]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            fstp dword ptr [esi + 0x64]
            fstp st(0)
            jmp L00437656
    L00437647:
            fstp st(0)
            mov dword ptr [esi + 0x5c], 0x3f800000
            mov dword ptr [esi + 0x60], edx
            mov dword ptr [esi + 0x64], edx
    L00437656:
            xor eax, eax
            mov ecx, dword ptr [ebx + 8]
            mov ax, word ptr [edi + 0x10]
            lea ebp, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            fld dword ptr [ecx + ebp*8]
            lea eax, [eax + eax*4]
            fsub dword ptr [ecx + eax*8]
            xor eax, eax
            fstp dword ptr [esi + 0x7c]
            mov ax, word ptr [edi + 0x10]
            mov ecx, dword ptr [ebx + 8]
            lea ebp, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            fld dword ptr [ecx + ebp*8 + 4]
            lea eax, [eax + eax*4]
            fsub dword ptr [ecx + eax*8 + 4]
            xor eax, eax
            fstp dword ptr [esi + 0x80]
            mov ax, word ptr [edi + 0x10]
            mov ebx, dword ptr [ebx + 8]
            lea ecx, [eax + eax*4]
            xor eax, eax
            mov ax, word ptr [edi + 0xa]
            fld dword ptr [ebx + ecx*8 + 8]
            lea eax, [eax + eax*4]
            fsub dword ptr [ebx + eax*8 + 8]
            fst dword ptr [esi + 0x84]
            fld dword ptr [esi + 0x7c]
            fstp dword ptr [esp + 0x28]
            fld dword ptr [esi + 0x80]
            fstp dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fmul dword ptr [esp + 0x2c]
            faddp st(1), st(0)
            fld st(1)
            fmul st(0), st(2)
            faddp st(1), st(0)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437730
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x80]
            fld dword ptr [esi + 0x84]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x7c]
            fxch st(1)
            fstp dword ptr [esi + 0x80]
            fstp dword ptr [esi + 0x84]
            fstp st(0)
            jmp L00437745
    L00437730:
            fstp st(0)
            mov dword ptr [esi + 0x7c], 0x3f800000
            mov dword ptr [esi + 0x80], edx
            mov dword ptr [esi + 0x84], edx
    L00437745:
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x64]
            fld dword ptr [esi + 0x84]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x84]
            fmul dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x80]
            fmul dword ptr [esi + 0x64]
            fsubp st(1), st(0)
            fstp dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x80]
            fld dword ptr [esi + 0x5c]
            fxch st(4)
            fmulp st(5), st(0)
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fsubp st(4), st(0)
            fld st(3)
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(2)
            fstp dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fmulp st(4), st(0)
            fld dword ptr [esi + 0x64]
            fxch st(4)
            fsubp st(3), st(0)
            fld dword ptr [esi + 0x60]
            fxch st(4)
            fmul dword ptr [gFLOAT_00589a58]
            faddp st(3), st(0)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(2)
            fstp dword ptr [esi + 0x70]
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(2)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(2)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x80]
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(1)
            fadd dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x84]
            fxch st(2)
            faddp st(3), st(0)
            fxch st(1)
            fmul dword ptr [gFLOAT_00589a58]
            fxch st(2)
            fadd st(0), st(3)
            fxch st(1)
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fadd dword ptr [esi + 0x70]
            fxch st(1)
            fst dword ptr [esp + 0x2c]
            fxch st(2)
            fstp dword ptr [esi + 0x68]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fstp dword ptr [esp + 0x20]
            fstp st(0)
            fld dword ptr [esp + 0x28]
            fld dword ptr [esp + 0x2c]
            fld dword ptr [esp + 0x20]
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x24]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x20]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            fstp dword ptr [esi + 0x70]
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L0043788e
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x70]
            fld st(1)
            fld st(2)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul dword ptr [esp + 0x2c]
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x68]
            fxch st(1)
            fstp dword ptr [esi + 0x6c]
            fstp dword ptr [esi + 0x70]
            fstp st(0)
            jmp L0043789d
    L0043788e:
            fstp st(0)
            mov dword ptr [esi + 0x68], 0x3f800000
            mov dword ptr [esi + 0x6c], edx
            mov dword ptr [esi + 0x70], edx
    L0043789d:
            mov ecx, dword ptr [esi + 0x68]
            mov edx, dword ptr [esi + 0x6c]
            mov eax, dword ptr [esi + 0x70]
            mov dword ptr [esi + 0x88], ecx
            mov dword ptr [esi + 0x8c], edx
            mov dword ptr [esi + 0x90], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x10
    L004378c2:
            xor eax, eax
            xor ebx, ebx
            mov al, byte ptr [ebp + 0x33]
            mov bl, byte ptr [ebp + 0x32]
            mov edi, eax
            mov ebp, eax
            sar edi, 1
            and ebp, 1
            mov dword ptr [esp + 0x2c], ebx
            mov dword ptr [esi + 0x68], edx
            mov dword ptr [esi + 0x6c], edx
            mov dword ptr [esi + 0x70], edx
            je L004378ec
            fld dword ptr [gFLOAT_00589a54]
            jmp L004378f2
    L004378ec:
            fld dword ptr [gFLOAT_00589b2c]
    L004378f2:
            fstp dword ptr [esi + edi*4 + 0x68]
            mov eax, dword ptr [esi + 0x70]
            mov edx, dword ptr [esi + 0x6c]
            mov ecx, dword ptr [esi + 0x68]
            mov dword ptr [esi + 0x90], eax
            lea eax, [edi + 1]
            mov dword ptr [esi + 0x8c], edx
            mov dword ptr [esi + 0x88], ecx
            mov ecx, 3
            cdq
            idiv ecx
            mov ecx, edx
            sar ebx, cl
            test bl, 1
            je L0043792d
            fld dword ptr [gFLOAT_00589b2c]
            jmp L00437933
    L0043792d:
            fld dword ptr [gFLOAT_00589a54]
    L00437933:
            lea eax, [edi + 2]
            mov ebx, 3
            cdq
            fstp dword ptr [esi + ecx*4 + 0x5c]
            idiv ebx
            xor ebx, ebx
            cmp ebp, ebx
            mov dword ptr [esi + edx*4 + 0x5c], ebx
            je L00437954
            fld dword ptr [gFLOAT_00589a58]
            jmp L0043795a
    L00437954:
            fld dword ptr [gFLOAT_00589b30]
    L0043795a:
            fstp dword ptr [esi + edi*4 + 0x5c]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x64]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L004379ce
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x5c]
            fld dword ptr [esi + 0x60]
            fld dword ptr [esi + 0x64]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x5c]
            fxch st(1)
            fstp dword ptr [esi + 0x60]
            fstp dword ptr [esi + 0x64]
            fstp st(0)
            jmp L004379dd
    L004379ce:
            fstp st(0)
            mov dword ptr [esi + 0x5c], 0x3f800000
            mov dword ptr [esi + 0x60], ebx
            mov dword ptr [esi + 0x64], ebx
    L004379dd:
            mov eax, dword ptr [esp + 0x2c]
            mov dword ptr [esi + ecx*4 + 0x7c], ebx
            mov ecx, edx
            sar eax, cl
            test al, 1
            je L004379f5
            fld dword ptr [gFLOAT_00589b2c]
            jmp L004379fb
    L004379f5:
            fld dword ptr [gFLOAT_00589a54]
    L004379fb:
            fstp dword ptr [esi + edx*4 + 0x7c]
            cmp ebp, ebx
            je L00437a0b
            fld dword ptr [gFLOAT_00589a58]
            jmp L00437a11
    L00437a0b:
            fld dword ptr [gFLOAT_00589b30]
    L00437a11:
            fstp dword ptr [esi + edi*4 + 0x7c]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x80]
            fld dword ptr [esi + 0x84]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0x28]
            fmul dword ptr [esp + 0x28]
            fxch st(3)
            faddp st(1), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fxch st(1)
            fsqrt
            fstp st(1)
            fcom dword ptr [gFLOAT_00589a5c]
            fnstsw ax
            test ah, 0x41
            jne L00437a9f
            fdivr qword ptr [gDOUBLE_00589a60]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x80]
            fld dword ptr [esi + 0x84]
            fxch st(2)
            fxch st(1)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(1)
            fmul st(0), st(3)
            fxch st(2)
            fmul st(0), st(3)
            fxch st(1)
            fstp dword ptr [esi + 0x7c]
            fxch st(1)
            fstp dword ptr [esi + 0x80]
            fstp dword ptr [esi + 0x84]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 0x10
    L00437a9f:
            mov dword ptr [esi + 0x7c], 0x3f800000
            mov dword ptr [esi + 0x80], ebx
            mov dword ptr [esi + 0x84], ebx
            pop edi
            pop esi
            pop ebp
            fstp st(0)
            pop ebx
            add esp, 0xc
            ret 0x10
    }
}
