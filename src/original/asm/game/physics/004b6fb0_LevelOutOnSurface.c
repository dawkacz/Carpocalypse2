/* Original assembly of LevelOutOnSurface. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b6fb0
void C2_NAKED C2_HOOK_FASTCALL LevelOutOnSurface(tPhysics_object *pObject) {
    __asm {
            sub esp, 0x28
            push esi
            mov esi, ecx
            fld dword ptr [esi + 8]
            fcomp dword ptr [esi + 0xc]
            fnstsw ax
            test ah, 0x41
            jne L004b6fdd
            fld dword ptr [esi + 8]
            fcomp dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004b6fdd
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x2c]
            fld dword ptr [ecx + 0x30]
            fld dword ptr [ecx + 0x34]
            jmp L004b700f
    L004b6fdd:
            fld dword ptr [esi + 0xc]
            fcomp dword ptr [esi + 0x10]
            fnstsw ax
            test ah, 0x41
            jne L004b7004
            fld dword ptr [esi + 0xc]
            fcomp dword ptr [esi + 8]
            fnstsw ax
            test ah, 0x41
            jne L004b7004
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x38]
            fld dword ptr [ecx + 0x3c]
            fld dword ptr [ecx + 0x40]
            jmp L004b700f
    L004b7004:
            mov ecx, dword ptr [esi]
            fld dword ptr [ecx + 0x44]
            fld dword ptr [ecx + 0x48]
            fld dword ptr [ecx + 0x4c]
    L004b700f:
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a758]
            fxch st(1)
            fmul dword ptr [gMatchFloat_0058a758]
            fxch st(2)
            fmul dword ptr [gMatchFloat_0058a758]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            fxch st(1)
            fstp dword ptr [esp + 0x18]
            fstp dword ptr [esp + 0x1c]
            fld dword ptr [esi + 0x24c]
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x248]
            fxch st(2)
            fmul dword ptr [esp + 0x1c]
            fxch st(1)
            fmul dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fxch st(2)
            faddp st(1), st(0)
            fxch st(1)
            faddp st(1), st(0)
            fst dword ptr [esp + 0xc]
            fcomp qword ptr [gMatchDouble_0058a760]
            fnstsw ax
            test ah, 0x41
            jne L004b71a2
            fld dword ptr [esi + 0x244]
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x248]
            fld dword ptr [esi + 0x24c]
            fld dword ptr [esi + 0x24c]
            fld dword ptr [esi + 0x244]
            fxch st(3)
            fmul dword ptr [esp + 0x1c]
            fxch st(2)
            fmul dword ptr [esp + 0x18]
            fsubp st(2), st(0)
            fmul dword ptr [esp + 0x14]
            fld st(1)
            fmul st(0), st(2)
            fld st(2)
            fxch st(4)
            fmul dword ptr [esp + 0x1c]
            fsubp st(2), st(0)
            fxch st(5)
            fmul dword ptr [esp + 0x18]
            fxch st(1)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            fld dword ptr [esp + 0x24]
            fxch st(5)
            fmul dword ptr [esp + 0x14]
            fsubp st(2), st(0)
            fld dword ptr [esp + 0xc]
            fxch st(2)
            fst dword ptr [esp + 0x28]
            fxch st(2)
            fsub dword ptr [gMatchFloat_0058a758]
            fst dword ptr [esp + 4]
            fxch st(1)
            fstp dword ptr [esp + 0xc]
            fxch st(1)
            fmul dword ptr [esp + 0x28]
            fld dword ptr [esp + 4]
            fxch st(1)
            fstp dword ptr [esp + 8]
            fxch st(5)
            fadd dword ptr [esp + 8]
            fld dword ptr [esp + 8]
            fxch st(1)
            fadd dword ptr [esp + 0xc]
            fsqrt
            fst dword ptr [esp + 0x10]
            fdivp st(2), st(0)
            fxch st(3)
            fmulp st(1), st(0)
            fxch st(2)
            fadd dword ptr [esp + 0xc]
            fld dword ptr [esp + 4]
            fxch st(3)
            fst dword ptr [esp + 0x20]
            fmul dword ptr [esp + 0x20]
            fstp dword ptr [esp + 0xc]
            fadd dword ptr [esp + 0xc]
            fsqrt
            fst dword ptr [esp + 0x10]
            fdivp st(4), st(0)
            fxch st(2)
            fmulp st(3), st(0)
            fxch st(2)
            fst dword ptr [esp + 0x24]
            fmul dword ptr [esp + 0x24]
            add ecx, 0x2c
            lea eax, [esp + 0x20]
            push ecx
            lea ecx, [esp + 0x18]
            fadd dword ptr [esp + 0xc]
            push eax
            push ecx
            fadd dword ptr [esp + 0x18]
            fsqrt
            fst dword ptr [esp + 0x1c]
            fdivp st(2), st(0)
            fxch st(1)
            fmul dword ptr [esp + 0x34]
            fstp dword ptr [esp + 0x34]
            fstp st(0)
            call BrMatrix34TApplyV
            fld dword ptr [esp + 0x20]
            fadd dword ptr [esi + 0x74]
            add esp, 0xc
            fstp dword ptr [esi + 0x74]
            fld dword ptr [esp + 0x18]
            fadd dword ptr [esi + 0x78]
            fstp dword ptr [esi + 0x78]
            fld dword ptr [esp + 0x1c]
            fadd dword ptr [esi + 0x7c]
            fstp dword ptr [esi + 0x7c]
    L004b71a2:
            pop esi
            add esp, 0x28
            ret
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
