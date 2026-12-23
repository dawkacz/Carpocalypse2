/* Original assembly of ControlCar2. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00417180
void C2_NAKED C2_HOOK_FAKE_THISCALL ControlCar2(tCar_spec* c, undefined4 arg2, br_scalar dt) {
    __asm {
            push ecx
            mov edx, dword ptr [ecx + 0x12d0]
            push esi
            push edi
            xor edi, edi
            test edx, 0x40000
            mov dword ptr [ecx + 0x12b8], edi
            je L004171ab
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fstp dword ptr [ecx + 0x12b8]
    L004171ab:
            test edx, 0x80000
            je L004171c7
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fmul dword ptr [gFloat_005896d8]
            fchs
            fstp dword ptr [ecx + 0x12b8]
    L004171c7:
            mov esi, edx
            and esi, 0x10000
            je L00417283
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L004171ee
            mov dword ptr [ecx + 0x125c], edi
    L004171ee:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 1
            je L0041721d
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_005896e0]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L00417283
    L0041721d:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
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
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_005896f4]
            fsubr dword ptr [ecx + 0x125c]
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L00417283:
            and edx, 0x20000
            je L0041733d
            fld dword ptr [ecx + 0x125c]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004172a8
            mov dword ptr [ecx + 0x125c], edi
    L004172a8:
            fld dword ptr [ecx + 0x1254]
            fcomp dword ptr [gFlyCarZero]
            fnstsw ax
            test ah, 0x41
            jne L004172d7
            fld dword ptr [esp + 0x10]
            fmul qword ptr [gMatchDouble_005896f8]
            fld dword ptr [ecx + 0x125c]
            fxch st(1)
            fsubp st(1), st(0)
            fstp dword ptr [ecx + 0x125c]
            jmp L0041733d
    L004172d7:
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x68]
            fld dword ptr [eax + 0x6c]
            fld dword ptr [eax + 0x70]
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
            fst dword ptr [esp + 0x10]
            fsub dword ptr [gMatchFloat_005896e8]
            fdivr dword ptr [gMatchFloat_005896ec]
            fxch st(2)
            fmulp st(2), st(0)
            fxch st(1)
            fmul dword ptr [gFloat_00589650]
            fsubr dword ptr [ecx + 0x125c]
            fstp dword ptr [ecx + 0x125c]
            fstp st(0)
    L0041733d:
            cmp esi, edi
            jne L0041734b
            cmp edx, edi
            jne L0041734b
            mov dword ptr [ecx + 0x125c], edi
    L0041734b:
            fld dword ptr [ecx + 0x125c]
            fadd dword ptr [ecx + 0x1254]
            fcom dword ptr [ecx + 0x1258]
            fstp dword ptr [ecx + 0x1254]
            fnstsw ax
            test ah, 0x41
            jne L00417376
            mov edx, dword ptr [ecx + 0x1258]
            mov dword ptr [ecx + 0x1254], edx
    L00417376:
            fld dword ptr [ecx + 0x1254]
            fld dword ptr [ecx + 0x1258]
            fchs
            fxch st(1)
            fcomp st(1)
            fnstsw ax
            test ah, 1
            je L0041739b
            fstp dword ptr [ecx + 0x1254]
            pop edi
            pop esi
            pop ecx
            ret 4
    L0041739b:
            pop edi
            pop esi
            fstp st(0)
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
