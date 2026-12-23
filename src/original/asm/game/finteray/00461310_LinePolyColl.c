/* Original assembly of LinePolyColl. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x00461310
int C2_NAKED C2_HOOK_FASTCALL LinePolyColl(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_polyhedron_data* pPoly, br_vector3* pPoint, br_scalar pRadius, br_scalar* pT) {
    __asm {
            sub esp, 0x214
            mov eax, dword ptr [esp + 0x224]
            push ebx
            fld dword ptr [gUNK_00589fac]
            mov dword ptr [eax], 0x40000000
            mov eax, dword ptr [esp + 0x21c]
            fld dword ptr [edx]
            fsub dword ptr [ecx]
            mov ebx, dword ptr [eax + 8]
            push ebp
            push esi
            push edi
            or edi, 0xffffffff
            xor esi, esi
            fstp dword ptr [esp + 0x10]
            fld dword ptr [edx + 4]
            fsub dword ptr [ecx + 4]
            test ebx, ebx
            mov ebp, 1
            mov dword ptr [esp + 0x1c], edi
            fstp dword ptr [esp + 0x14]
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
            fstp dword ptr [esp + 0x18]
            jle L00461439
            mov edx, dword ptr [eax + 0x14]
    L0046136c:
            fld dword ptr [edx]
            fld dword ptr [ecx + 4]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx + 8]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [edx + 4]
            fmul dword ptr [esp + 0x14]
            faddp st(1), st(0)
            fld dword ptr [edx]
            fmul dword ptr [esp + 0x10]
            faddp st(1), st(0)
            fst dword ptr [esp + esi*4 + 0x124]
            fxch st(4)
            fmul dword ptr [ecx]
            fxch st(3)
            fmulp st(2), st(0)
            fxch st(1)
            faddp st(2), st(0)
            fmul dword ptr [ecx + 8]
            fld dword ptr [edx + 0xc]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(1)
            fadd dword ptr [esp + 0x230]
            fstp dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x20]
            fcom dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L004613cc
            xor ebp, ebp
    L004613cc:
            fld st(1)
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x40
            jne L004613e5
            fdiv st(0), st(1)
            fchs
            fstp dword ptr [esp + esi*4 + 0x24]
            jmp L004613f6
    L004613e5:
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            jne L00461503
    L004613f6:
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 0x41
            jne L00461429
            fcom dword ptr [esp + esi*4 + 0x24]
            lea edi, [esp + esi*4 + 0x24]
            fnstsw ax
            test ah, 0x41
            je L00461429
            fstp st(0)
            fld dword ptr [edi]
            fcomp dword ptr [gUNK_00589fb0]
            fnstsw ax
            test ah, 0x41
            je L00461492
            fld dword ptr [edi]
            mov dword ptr [esp + 0x1c], esi
    L00461429:
            inc esi
            add edx, 0x10
            cmp esi, ebx
            jl L0046136c
            mov edi, dword ptr [esp + 0x1c]
    L00461439:
            test ebp, ebp
            je L0046144f
            fstp st(0)
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret 0x10
    L0046144f:
            test edi, edi
            jge L00461464
            fstp st(0)
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret 0x10
    L00461464:
            xor edx, edx
            test ebx, ebx
            jle L004614a1
    L0046146a:
            fld dword ptr [esp + edx*4 + 0x124]
            fcomp dword ptr [gUNK_00589fac]
            fnstsw ax
            test ah, 1
            je L00461489
            fcom dword ptr [esp + edx*4 + 0x24]
            fnstsw ax
            test ah, 0x41
            je L00461490
    L00461489:
            inc edx
            cmp edx, ebx
            jl L0046146a
            jmp L004614a1
    L00461490:
            fstp st(0)
    L00461492:
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret 0x10
    L004614a1:
            fld st(0)
            fld st(1)
            fld st(2)
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x22c]
            lea eax, [edi + 1]
            fld st(1)
            fld st(3)
            fld st(2)
            fxch st(2)
            fstp dword ptr [edx]
            fstp dword ptr [edx + 4]
            fstp dword ptr [edx + 8]
            fld dword ptr [ecx]
            fadd st(0), st(2)
            fstp dword ptr [edx]
            fxch st(2)
            fadd dword ptr [ecx + 4]
            fstp dword ptr [edx + 4]
            fxch st(1)
            fadd dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 0x234]
            fstp dword ptr [edx + 8]
            fxch st(1)
            fstp dword ptr [ecx]
            fstp st(0)
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret 0x10
    L00461503:
            pop edi
            pop esi
            fstp st(0)
            pop ebp
            xor eax, eax
            fstp st(0)
            pop ebx
            add esp, 0x214
            ret 0x10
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
