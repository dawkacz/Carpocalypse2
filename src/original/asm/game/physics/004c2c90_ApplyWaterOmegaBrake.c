/* Original assembly of ApplyWaterOmegaBrake. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c2c90
void C2_NAKED C2_HOOK_FASTCALL ApplyWaterOmegaBrake(tPhysics_object* pObject, const br_vector3* pV) {
    __asm {
            sub esp, 0x1c
            fld dword ptr [edx]
            fmul dword ptr [gFLOAT_0058a8b0]
            fld dword ptr [ecx + 8]
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fxch st(2)
            fdivp st(3), st(0)
            lea edx, [ecx + 0x74]
            push esi
            mov eax, edx
            mov esi, dword ptr [eax]
            mov dword ptr [esp + 8], esi
            mov esi, dword ptr [eax + 4]
            mov dword ptr [esp + 0xc], esi
            mov esi, 0
            mov eax, dword ptr [eax + 8]
            mov dword ptr [esp + 0x10], eax
            fmul dword ptr [gFLOAT_0058a8b0]
            fld dword ptr [ecx + 0xc]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a8b0]
            fld dword ptr [ecx + 0x10]
            fxch st(2)
            fstp dword ptr [esp + 0x18]
            fxch st(2)
            fdivr dword ptr [esp + 0x18]
            fxch st(1)
            fdivr st(0), st(2)
            fxch st(3)
            fsubr dword ptr [edx]
            fld dword ptr [esp + 8]
            fxch st(2)
            fsubr dword ptr [ecx + 0x78]
            fxch st(1)
            fstp dword ptr [edx]
            fxch st(1)
            fmul dword ptr [edx]
            fxch st(3)
            fsubr dword ptr [ecx + 0x7c]
            fxch st(3)
            fcomp dword ptr [gFLOAT_0058a768]
            fstp st(1)
            fld st(0)
            fxch st(2)
            fst dword ptr [esp + 4]
            fxch st(2)
            fstp dword ptr [ecx + 0x78]
            fnstsw ax
            fxch st(1)
            fstp dword ptr [ecx + 0x7c]
            test ah, 0x41
            je L004c2d2a
            mov dword ptr [edx], esi
    L004c2d2a:
            fld dword ptr [esp + 0xc]
            fmul st(0), st(1)
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x41
            fstp st(0)
            je L004c2d42
            mov dword ptr [ecx + 0x78], esi
    L004c2d42:
            fld dword ptr [esp + 0x10]
            fmul dword ptr [esp + 4]
            fcomp dword ptr [gFLOAT_0058a768]
            fnstsw ax
            test ah, 0x41
            je L004c2d5a
            mov dword ptr [ecx + 0x7c], esi
    L004c2d5a:
            pop esi
            add esp, 0x1c
            ret
            nop
    }
}
