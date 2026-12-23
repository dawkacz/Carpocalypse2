/* Original assembly of CalcEngineForce. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00415300
void C2_NAKED C2_HOOK_FASTCALL CalcEngineForce(tCar_spec* pCar, br_scalar pDt) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [ecx + 8]
            push ebx
            push ebp
            xor ebp, ebp
            fld dword ptr [eax + 0x1b0]
            fchs
            fmul qword ptr [gDouble_00589628]
            push esi
            push edi
            mov dword ptr [ecx + 0x12b8], ebp
            fstp dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x1340]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L0041533d
            mov dword ptr [ecx + 0x135c], ebp
    L0041533d:
            mov edx, dword ptr [ecx + 0x12d0]
            mov esi, edx
            and esi, 0x1000000
            jne L0041535b
            mov ebx, dword ptr [ecx + 0x135c]
            cmp ebx, ebp
            mov dword ptr [esp + 0x14], ebx
            jl L00415386
    L0041535b:
            mov ebx, dword ptr [ecx + 0x135c]
            cmp ebx, ebp
            mov dword ptr [esp + 0x14], ebx
            jne L00415402
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_00589630]
            fnstsw ax
            test ah, 1
            je L00415402
            cmp esi, ebp
            jne L00415402
    L00415386:
            mov eax, edx
            not eax
            xor eax, edx
            and eax, 0x1000000
            xor eax, edx
            mov esi, eax
            mov edx, eax
            shr esi, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, edx
            mov esi, edx
            and eax, 0x40000
            and esi, 0x80000
            shl eax, 1
            xor eax, esi
            and edx, 0xfff7ffff
            or eax, edx
            mov edx, eax
            mov esi, eax
            shr edx, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, dword ptr [ecx + 0x12dc]
            mov dword ptr [ecx + 0x12d0], edx
            mov edx, dword ptr [ecx + 0x12e0]
            mov dword ptr [ecx + 0x12dc], edx
            mov dword ptr [ecx + 0x12e0], eax
    L00415402:
            mov edx, dword ptr [ecx + 0x12d0]
            mov esi, edx
            and esi, 0x1000000
            je L00415416
            cmp ebx, ebp
            jg L00415437
    L00415416:
            cmp ebx, ebp
            jne L0041552a
            fld dword ptr [esp + 0x10]
            fcomp qword ptr [gDouble_00589638]
            fnstsw ax
            test ah, 0x41
            jne L004154b3
            cmp esi, ebp
            je L004154b3
    L00415437:
            mov eax, edx
            not eax
            xor eax, edx
            and eax, 0x1000000
            xor eax, edx
            mov esi, eax
            mov edx, eax
            shr esi, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, edx
            mov esi, edx
            and eax, 0x40000
            and esi, 0x80000
            shl eax, 1
            xor eax, esi
            and edx, 0xfff7ffff
            or eax, edx
            mov edx, eax
            mov esi, eax
            shr edx, 1
            and edx, 0x40000
            and esi, 0x40000
            xor edx, esi
            and eax, 0xfffbffff
            or edx, eax
            mov eax, dword ptr [ecx + 0x12dc]
            mov dword ptr [ecx + 0x12d0], edx
            mov edx, dword ptr [ecx + 0x12e0]
            mov dword ptr [ecx + 0x12dc], edx
            mov dword ptr [ecx + 0x12e0], eax
    L004154b3:
            cmp ebx, ebp
            jne L0041552a
            mov edx, dword ptr [ecx + 0x12d0]
            test edx, 0x40000
            jne L0041552a
            mov esi, dword ptr [ecx + 0x12dc]
            cmp esi, ebp
            jg L0041552a
            test edx, 0x80000
            jne L004154df
            cmp dword ptr [ecx + 0x12e0], ebp
            jle L0041552a
    L004154df:
            test edx, 0x1000000
            jne L0041552a
            fld dword ptr [esp + 0x10]
            fabs
            fcomp dword ptr [gOne]
            fnstsw ax
            test ah, 1
            je L0041552a
            mov eax, edx
            or eax, 0x1000000
            mov edx, eax
            shr eax, 1
            and edx, 0xfff3ffff
            and eax, 0x40000
            or edx, eax
            mov eax, dword ptr [ecx + 0x12e0]
            mov dword ptr [ecx + 0x12d0], edx
            mov dword ptr [ecx + 0x12dc], eax
            mov dword ptr [ecx + 0x12e0], esi
    L0041552a:
            fld dword ptr [ecx + 0x1340]
            fld st(0)
            fmulp st(1), st(0)
            mov esi, dword ptr [ecx + 0x12d0]
            mov edi, esi
            fmul dword ptr [gFloat_00589640]
            and edi, 0x40000
            fsub qword ptr [gMatchDouble_00589648]
            fst dword ptr [ecx + 0x12bc]
            jne L00415571
            mov eax, dword ptr [ecx + 0x12dc]
            cmp eax, ebp
            jge L00415571
            fstp st(0)
            mov dword ptr [ecx + 0x12c4], 1
            jmp L00415618
    L00415571:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fmul dword ptr [gFloat_00589650]
            fxch st(1)
            fabs
            fxch st(1)
            fcompp
            fnstsw ax
            test ah, 1
            je L004155b5
            cmp ebx, 2
            jge L004155b5
            cmp ebx, ebp
            je L004155b5
            cmp dword ptr [ecx + 0x12c4], ebp
            je L004155b5
            mov eax, dword ptr [ecx + 0x12dc]
            cmp eax, ebp
            jge L004155b5
            fld dword ptr [gMatchFloat_00589654]
            jmp L004155d5
    L004155b5:
            mov eax, dword ptr [ecx + 0x12dc]
            cmp eax, ebp
            mov dword ptr [esp + 0x10], eax
            jl L004155cf
            fild dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589658]
            jmp L004155d5
    L004155cf:
            fld dword ptr [gMatchFloat_00589660]
    L004155d5:
            mov ebp, dword ptr [ecx + 0x18ac]
            mov edx, dword ptr [ecx + 0x4e0]
            fmul dword ptr [ecx + 0x4d4]
            cmp edx, 0xa
            fmul dword ptr [ebp*4 + gPower_starting_value]
            jle L0041560c
            add edx, -0xa
            mov dword ptr [esp + 0x10], edx
            fild dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_00589664]
            fsubr dword ptr [gOne]
            fmulp st(1), st(0)
    L0041560c:
            fadd st(0), st(1)
            xor ebp, ebp
            fstp dword ptr [ecx + 0x12bc]
            fstp st(0)
    L00415618:
            test esi, 0x80000
            jne L00415643
            cmp edi, ebp
            je L00415628
            cmp ebx, ebp
            je L00415643
    L00415628:
            cmp dword ptr [ecx + 0x12e0], ebp
            jg L00415643
            cmp eax, ebp
            jle L00415638
            cmp ebx, ebp
            je L00415643
    L00415638:
            mov dword ptr [ecx + 0x12c0], ebp
            jmp L004156cd
    L00415643:
            mov eax, dword ptr [ecx + 0x12e0]
            cmp eax, ebp
            jle L00415675
            cdq
            fld dword ptr [ecx + 0x12b0]
            and edx, 0xffff
            add eax, edx
            sar eax, 0x10
            mov dword ptr [esp + 0x10], eax
            fild dword ptr [esp + 0x10]
            fmulp st(1), st(0)
            fadd dword ptr [ecx + 0x12ac]
            fstp dword ptr [ecx + 0x12c0]
    L00415675:
            fld dword ptr [ecx + 0x12c0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L00415696
            mov edx, dword ptr [ecx + 0x12ac]
            mov dword ptr [ecx + 0x12c0], edx
            jmp L004156cd
    L00415696:
            fld dword ptr [ecx + 0x12b0]
            fmul dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x12ac]
            fadd dword ptr [ecx + 0x12b0]
            fxch st(1)
            fadd dword ptr [ecx + 0x12c0]
            fcom st(1)
            fstp dword ptr [ecx + 0x12c0]
            fnstsw ax
            test ah, 0x41
            jne L004156cb
            fstp dword ptr [ecx + 0x12c0]
            jmp L004156cd
    L004156cb:
            fstp st(0)
    L004156cd:
            cmp ebx, ebp
            je L004157d6
            fld dword ptr [ecx + 0x136c]
            fmul dword ptr [ecx + 0x12bc]
            fild dword ptr [esp + 0x14]
            fld dword ptr [ecx + 0x12c0]
            fcomp dword ptr [gFlyCarZero]
            fstp dword ptr [esp + 0x10]
            fdiv dword ptr [esp + 0x10]
            fst dword ptr [esp + 0x14]
            fstp dword ptr [ecx + 0x12b8]
            fnstsw ax
            test ah, 0x40
            jne L00415720
            mov eax, dword ptr [ecx + 0x1344]
            mov dword ptr [ecx + 0x1340], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
    L00415720:
            fld dword ptr [ecx + 0x1340]
            fsub dword ptr [gOne]
            fcomp dword ptr [ecx + 0x1344]
            fnstsw ax
            test ah, 0x41
            je L00415756
            fld dword ptr [ecx + 0x1340]
            fsub dword ptr [gFloat_00589668]
            fcomp dword ptr [ecx + 0x1344]
            fnstsw ax
            test ah, 1
            je L004157d6
    L00415756:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [ecx + 0x1368]
            fmul dword ptr [eax + 4]
            fld dword ptr [ecx + 0x136c]
            fxch st(1)
            fdivr qword ptr [gZero]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589678]
            fdivr qword ptr [gZero]
            fxch st(1)
            fdiv dword ptr [esp + 0x10]
            fld dword ptr [ecx + 0x12bc]
            fxch st(2)
            fst dword ptr [esp + 0x18]
            fxch st(2)
            fmul dword ptr [esp + 0x20]
            fld dword ptr [ecx + 0x1340]
            fsub dword ptr [ecx + 0x1344]
            fxch st(3)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589670]
            fxch st(1)
            faddp st(2), st(0)
            fxch st(2)
            faddp st(2), st(0)
            fmul dword ptr [esp + 0x20]
            fxch st(1)
            fst dword ptr [esp + 0x20]
            fxch st(1)
            fstp dword ptr [esp + 0x20]
            fdiv dword ptr [esp + 0x20]
            fadd dword ptr [esp + 0x14]
            fstp dword ptr [ecx + 0x12b8]
    L004157d6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
            ret 4
    }
}
