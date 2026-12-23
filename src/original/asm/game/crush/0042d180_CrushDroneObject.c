/* Original assembly of CrushDroneObject. crush.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0042d180
void C2_NAKED C2_HOOK_FASTCALL CrushDroneObject(tPhysics_object* pObject, int pCount, br_vector3* pPoints, br_vector3* pForce) {
    __asm {
            sub esp, 0xc
            push esi
            mov esi, edx
            call GetDroneCrushData
            test eax, eax
            je L0042d1d8
            cmp esi, 1
            jl L0042d1d8
            mov ecx, dword ptr [esp + 0x18]
            lea edx, [eax + 8]
            push edx
            mov edx, dword ptr [esp + 0x18]
            fld dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 4]
            fxch st(2)
            fmul dword ptr [ecx]
            fxch st(1)
            fmulp st(4), st(0)
            fxch st(1)
            mov ecx, dword ptr [eax]
            lea eax, [esp + 8]
            fmulp st(2), st(0)
            push eax
            push edx
            fstp dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [esp + 0x14]
            mov edx, esi
            fstp dword ptr [esp + 0x18]
            call SimpleCrushModel
    L0042d1d8:
            pop esi
            add esp, 0xc
            ret 8
            nop
    }
}
