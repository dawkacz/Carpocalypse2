/* Original assembly of ControlCar3. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004173b0
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar3(tCar_spec* c, undefined4 arg2, br_scalar dt) {
    __asm {
            push ecx
            push esi
            mov esi, dword ptr [ecx + 0x12d0]
            push edi
            mov edi, esi
            and edi, 0x10000
            je L00417499
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L004173e4
            mov dword ptr [ecx + 0x125c], 0
    L004173e4:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L0041747f
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x78]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            jne L0041747f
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
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_005896f4]
            fmul qword ptr [gMatchDouble_00589700]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
            jmp L00417499
    L0041747f:
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589708]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
    L00417499:
            and esi, 0x20000
            je L00417577
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004174c2
            mov dword ptr [ecx + 0x125c], 0
    L004174c2:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L0041755d
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x78]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            je L0041755d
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
            fst dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(3)
            fmulp st(3), st(0)
            fxch st(2)
            fmul dword ptr [gFloat_00589650]
            fmul qword ptr [gMatchDouble_00589700]
            fsubp st(2), st(0)
            fxch st(1)
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
            jmp L00417577
    L0041755d:
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_00589710]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
    L00417577:
            test edi, edi
            jne L00417585
            test esi, esi
            jne L00417585
            mov dword ptr [ecx + 0x125c], esi
    L00417585:
            fld dword ptr [ecx + 0x125c]
            fadd dword ptr [ecx + 0x1254]
            fcom dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L004175b0
            mov eax, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], eax
    L004175b0:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L004175d5
            fstp dword ptr [ecx + 0x1254]
            pop edi
            pop esi
            pop ecx
            ret 4
    L004175d5:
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
