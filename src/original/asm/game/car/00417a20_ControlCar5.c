/* Original assembly of ControlCar5. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00417a20
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar5(tCar_spec* c, undefined4 arg2, br_scalar dt) {
    __asm {
            push ecx
            mov edx, dword ptr [ecx + 0x12d0]
            push ebx
            xor ebx, ebx
            push esi
            test edx, 0x40000
            push edi
            mov dword ptr [ecx + 0x12b8], ebx
            je L00417a4c
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fstp dword ptr [ecx + 0x12b8]
    L00417a4c:
            test edx, 0x80000
            je L00417a68
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fchs
            fstp dword ptr [ecx + 0x12b8]
    L00417a68:
            mov edi, edx
            and edi, 0x10000
            je L00417b30
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417a8f
            mov dword ptr [ecx + 0x125c], ebx
    L00417a8f:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417abe
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589768]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417b30
    L00417abe:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0xc]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896f4]
            fmul qword ptr [gDouble_00589638]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L00417b30:
            mov esi, edx
            and esi, 0x20000
            je L00417bf8
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417b57
            mov dword ptr [ecx + 0x125c], ebx
    L00417b57:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417b86
            fld dword ptr [esp + 0x14]
            fmul qword ptr [gMatchDouble_00589770]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417bf8
    L00417b86:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0xc]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fmul qword ptr [gDouble_00589638]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L00417bf8:
            cmp edi, ebx
            jne L00417d61
            cmp esi, ebx
            jne L00417d61
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            mov dword ptr [ecx + 0x125c], ebx
            fnstsw ax
            test ah, 1
            je L00417cb9
            test edx, 0x800000
            jne L00417cb9
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896f4]
            fmul qword ptr [gMatchDouble_00589778]
            fsubp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [gFlyCarZero]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L00417d61
            jmp L00417d5b
    L00417cb9:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417d61
            test edx, 0x800000
            jne L00417d61
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
            fxch st(2)
            fst dword ptr [esp + 0xc]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 0xc]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 0xc]
            fmul dword ptr [esp + 0xc]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x1254]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 0x14]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fmul qword ptr [gMatchDouble_00589778]
            fsubp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fcom dword ptr [gFlyCarZero]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 1
            je L00417d61
    L00417d5b:
            mov dword ptr [ecx + 0x1254], ebx
    L00417d61:
            fld dword ptr [ecx + 0x125c]
            fadd dword ptr [ecx + 0x1254]
            fcom dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L00417d8c
            mov eax, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], eax
    L00417d8c:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00417dbe
            fstp dword ptr [ecx + 0x1254]
            or edx, 0x10000
            mov dword ptr [ecx + 0x12d0], edx
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret 4
    L00417dbe:
            or edx, 0x10000
            pop edi
            pop esi
            mov dword ptr [ecx + 0x12d0], edx
            fstp st(0)
            pop ebx
            pop ecx
            ret 4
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
