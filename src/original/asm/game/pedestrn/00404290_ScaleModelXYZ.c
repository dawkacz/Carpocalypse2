/* Original assembly of ScaleModelXYZ. pedestrn.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00404290
void C2_NAKED C2_HOOK_FAKE_THISCALL ScaleModelXYZ(br_model* pModel, int pArg2, float pX, float pY, float pZ) {
    __asm {
            mov eax, dword ptr [ecx + 8]
            push esi
            xor esi, esi
            cmp word ptr [ecx + 0x10], si
            jbe L004042d4
            push edi
    L0040429d:
            fld dword ptr [esp + 0xc]
            fld dword ptr [esp + 0x10]
            fld dword ptr [esp + 0x14]
            fxch st(2)
            fmul dword ptr [eax]
            fxch st(1)
            fmul dword ptr [eax + 4]
            fxch st(2)
            fmul dword ptr [eax + 8]
            fxch st(1)
            fstp dword ptr [eax]
            lea edx, [eax + 8]
            xor edi, edi
            fxch st(1)
            fstp dword ptr [eax + 4]
            inc esi
            add eax, 0x28
            fstp dword ptr [edx]
            mov di, word ptr [ecx + 0x10]
            cmp esi, edi
            jl L0040429d
            pop edi
    L004042d4:
            push 1
            push ecx
            call BrModelUpdate
            add esp, 8
            pop esi
            ret 0xc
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
