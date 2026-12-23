/* Original assembly of ControlCar4. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004175e0
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar4(tCar_spec* c, undefined4 pArg2, br_scalar dt) {
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [ecx + 0x12d0]
            push edi
            mov edi, esi
            and edi, 0x10000
            je L0041777e
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417614
            mov dword ptr [ecx + 0x125c], 0
    L00417614:
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x1b0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L00417649
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589718]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L0041777e
    L00417649:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L00417670
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gMatchDouble_00589720]
            fnstsw ax
            test ah, 1
            je L0041770f
    L00417670:
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L0041770f
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fstp st(1)
            fst dword ptr [ecx + 0x125c]
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gDouble_00589740]
            fnstsw ax
            test ah, 1
            je L0041777c
            fld dword ptr [esp + 0x10]
            fmul dword ptr [edx + 0x78]
            fmul qword ptr [gMatchDouble_00589748]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L0041777e
    L0041770f:
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589718]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
    L0041777c:
            fstp st(0)
    L0041777e:
            and esi, 0x20000
            je L00417917
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004177a7
            mov dword ptr [ecx + 0x125c], 0
    L004177a7:
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x1b0]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004177dc
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589748]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417917
    L004177dc:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L00417803
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gMatchDouble_00589750]
            fnstsw ax
            test ah, 0x41
            jne L004178a8
    L00417803:
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x40
            je L004178a8
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul qword ptr [gMatchDouble_00589758]
            fstp st(1)
            fst dword ptr [ecx + 0x125c]
            fld dword ptr [edx + 0x78]
            fcomp qword ptr [gDouble_00589740]
            fnstsw ax
            test ah, 1
            je L00417915
            fld dword ptr [esp + 0x10]
            fmul dword ptr [edx + 0x78]
            fmul qword ptr [gMatchDouble_00589748]
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417917
    L004178a8:
            fld dword ptr [edx + 0x68]
            fld dword ptr [edx + 0x6c]
            fld dword ptr [edx + 0x70]
            fxch st(2)
            fst dword ptr [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 8]
            fmul dword ptr [esp + 8]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_005896f0]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsqrt
            fst dword ptr [esp + 8]
            fmul qword ptr [gDouble_00589728]
            fsubr qword ptr [gMatchDouble_00589730]
            fdivr qword ptr [gDouble_00589738]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul qword ptr [gMatchDouble_00589748]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
    L00417915:
            fstp st(0)
    L00417917:
            test edi, edi
            jne L00417927
            test esi, esi
            jne L00417927
            mov dword ptr [ecx + 0x125c], esi
            jmp L00417975
    L00417927:
            fld dword ptr [esp + 0x10]
            fadd st(0), st(0)
            fmul dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x125c]
            fabs
            fxch st(1)
            fst dword ptr [esp + 0x10]
            fabs
            fst dword ptr [esp + 8]
            fcompp
            fnstsw ax
            test ah, 0x41
            jne L00417975
            fld dword ptr [ecx + 0x125c]
            fmul dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L00417975
            fld dword ptr [esp + 0x10]
            fchs
            fstp dword ptr [ecx + 0x125c]
    L00417975:
            fld dword ptr [ecx + 0x1254]
            fadd dword ptr [ecx + 0x125c]
            mov eax, dword ptr [ecx + 0x12d4]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            fstp dword ptr [ecx + 0x1254]
            jle L004179a5
            fild dword ptr [esp + 0x10]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_00589764]
            jmp L004179c3
    L004179a5:
            mov eax, dword ptr [ecx + 0x12d8]
            test eax, eax
            mov dword ptr [esp + 0x10], eax
            jl L004179d1
            fild dword ptr [esp + 0x10]
            fld st(0)
            fmul st(0), st(1)
            fmul dword ptr [gMatchFloat_00589764]
            fchs
    L004179c3:
            fmul dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fstp st(0)
    L004179d1:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [ecx + 0x1258]
            fnstsw ax
            test ah, 0x41
            jne L004179f0
            mov eax, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], eax
    L004179f0:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L00417a15
            fstp dword ptr [ecx + 0x1254]
            pop edi
            pop esi
            pop ecx
            ret 4
    L00417a15:
            pop edi
            pop esi
            fstp st(0)
            pop ecx
            ret 4
            nop
            nop
            nop
    }
}
