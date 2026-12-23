/* Original assembly of RepositionObjectGroup. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004c2830
void C2_NAKED C2_HOOK_FAKE_THISCALL RepositionObjectGroup(tPhysics_object* pObject, float pDt) {
    __asm {
    L004c2830:
            push esi
            mov esi, ecx
            push edi
            mov edi, dword ptr [esp + 0xc]
            fld dword ptr [esi + 0x68]
            mov eax, dword ptr [esi]
            push edi
            fmul dword ptr [esp + 0x10]
            fld dword ptr [esi + 0x6c]
            fxch st(1)
            fadd dword ptr [eax + 0x50]
            fld dword ptr [esi + 0x70]
            fxch st(2)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [eax + 0x50]
            mov eax, dword ptr [esi]
            fxch st(1)
            fxch st(1)
            fadd dword ptr [eax + 0x54]
            fxch st(1)
            fmul dword ptr [esp + 0x10]
            fxch st(1)
            fstp dword ptr [eax + 0x54]
            mov eax, dword ptr [esi]
            fadd dword ptr [eax + 0x58]
            fstp dword ptr [eax + 0x58]
            call InterpolateSingleObject
            mov esi, dword ptr [esi + 0x224]
            test esi, esi
            je L004c2895
    L004c2883:
            push edi
            mov ecx, esi
            call L004c2830
            mov esi, dword ptr [esi + 0x220]
            test esi, esi
            jne L004c2883
    L004c2895:
            pop edi
            pop esi
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
