/* Original assembly of PhysicsObjectApplyTorque. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c2c30
void C2_NAKED C2_HOOK_FASTCALL PhysicsObjectApplyTorque(tPhysics_object* pObject, const br_vector3* pTorque) {
    __asm {
            sub esp, 0xc
            fld dword ptr [edx + 4]
            fld dword ptr [edx + 8]
            fld dword ptr [edx]
            fmul dword ptr [gFLOAT_0058a8b0]
            fxch st(2)
            fmul dword ptr [gFLOAT_0058a8b0]
            fxch st(1)
            fmul dword ptr [gFLOAT_0058a8b0]
            fld dword ptr [ecx + 8]
            fld dword ptr [ecx + 0xc]
            fld dword ptr [ecx + 0x10]
            fxch st(4)
            fstp dword ptr [esp + 4]
            fdivr dword ptr [esp + 4]
            fxch st(3)
            fdivr st(0), st(2)
            fxch st(1)
            fdivp st(4), st(0)
            fxch st(2)
            fadd dword ptr [ecx + 0x78]
            fxch st(2)
            fadd dword ptr [ecx + 0x7c]
            fxch st(3)
            fadd dword ptr [ecx + 0x74]
            fxch st(2)
            fstp dword ptr [ecx + 0x78]
            fxch st(2)
            fstp dword ptr [ecx + 0x7c]
            fstp dword ptr [ecx + 0x74]
            fstp st(0)
            add esp, 0xc
            ret
            nop
            nop
    }
}
