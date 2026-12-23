/* Original assembly of DRScaleModel. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516240
void C2_NAKED C2_HOOK_FASTCALL DRScaleModel(br_model* pModel, float pScale) {
    __asm {
            push esi
            mov si, word ptr [ecx + 0x10]
            test si, si
            je L00516296
            mov eax, dword ptr [ecx + 8]
            xor edx, edx
            test si, si
            jbe L00516288
    L00516254:
            fld dword ptr [eax]
            fld dword ptr [eax + 4]
            fld dword ptr [eax + 8]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fmul dword ptr [esp + 8]
            fxch st(2)
            fmul dword ptr [esp + 8]
            fxch st(1)
            fstp dword ptr [eax]
            fxch st(1)
            fstp dword ptr [eax + 4]
            fstp dword ptr [eax + 8]
            xor esi, esi
            inc edx
            mov si, word ptr [ecx + 0x10]
            add eax, 0x28
            cmp edx, esi
            jl L00516254
    L00516288:
            push 0x7fff
            push ecx
            call BrModelUpdate
            add esp, 8
    L00516296:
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
