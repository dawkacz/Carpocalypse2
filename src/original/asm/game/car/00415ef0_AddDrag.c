/* Original assembly of AddDrag. car.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00415ef0
void C2_NAKED C2_HOOK_FASTCALL AddDrag(tCar_spec* pCar, tPhysics_object* pObject, br_scalar pDt) {
    __asm {
            sub esp, 0x10
            fld dword ptr [esp + 0x14]
            fmul dword ptr [gFloat_0058969c]
            push esi
            mov esi, edx
            mov eax, dword ptr [esi + 0x258]
            fstp dword ptr [esp + 0x18]
            test eax, eax
            je L00415f32
            mov edx, dword ptr [ecx + 0x1b0]
            fld dword ptr [eax + 0x8c]
            test edx, edx
            je L00415f24
            fmul qword ptr [gDouble_005896a0]
    L00415f24:
            fmul dword ptr [esp + 0x18]
            fmul dword ptr [esi + 0x254]
            fstp dword ptr [esp + 0x18]
    L00415f32:
            fld dword ptr [esi + 0x68]
            fld dword ptr [esi + 0x6c]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fst dword ptr [esp + 4]
            lea ecx, [esi + 0x68]
            lea edx, [esp + 8]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 4]
            fxch st(3)
            faddp st(1), st(0)
            _emit 0xd9
        _emit 0x01
            fld dword ptr [esi + 0x6c]
            fxch st(2)
            fsqrt
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 0x18]
            fld dword ptr [esi + 0x70]
            fxch st(1)
            fmul qword ptr [gDouble_00589628]
            fst dword ptr [esp + 4]
            fxch st(5)
            fdivp st(5), st(0)
            fxch st(4)
            fstp dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(3)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(2)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            call DRVector3Diminish
            fld dword ptr [esi + 0x74]
            fld dword ptr [esi + 0x78]
            fld dword ptr [esi + 0x7c]
            fxch st(2)
            fst dword ptr [esp + 4]
            fld st(1)
            fxch st(1)
            fmul dword ptr [esp + 4]
            fxch st(1)
            fmul st(0), st(2)
            fxch st(3)
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 4]
            fxch st(3)
            faddp st(1), st(0)
            fld dword ptr [esi + 0x74]
            fxch st(3)
            faddp st(1), st(0)
            lea edx, [esp + 8]
            mov ecx, esi
            fsqrt
            fst dword ptr [esp + 4]
            fmul dword ptr [esp + 0x18]
            fstp st(1)
            fxch st(1)
            fmul st(0), st(1)
            fstp dword ptr [esp + 8]
            fld dword ptr [esi + 0x7c]
            fld dword ptr [esi + 0x78]
            fmul st(0), st(2)
            fxch st(1)
            fmul st(0), st(2)
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fstp dword ptr [esp + 0x10]
            fstp st(0)
            call ApplyWaterOmegaBrake
            pop esi
            add esp, 0x10
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
