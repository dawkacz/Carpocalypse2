/* Original assembly of DRVector3Diminish. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00516390
void C2_NAKED C2_HOOK_FASTCALL DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2) {
    __asm {
            sub esp, 0xc
            fld dword ptr [ecx]
            fsub dword ptr [edx]
            mov eax, ecx
            push esi
            mov esi, dword ptr [eax]
            mov dword ptr [esp + 4], esi
            mov esi, dword ptr [eax + 4]
            mov dword ptr [esp + 8], esi
            mov eax, dword ptr [eax + 8]
            fstp dword ptr [ecx]
            fld dword ptr [ecx + 4]
            fsub dword ptr [edx + 4]
            mov dword ptr [esp + 0xc], eax
            fstp dword ptr [ecx + 4]
            fld dword ptr [ecx + 8]
            fsub dword ptr [edx + 8]
            xor edx, edx
            fstp dword ptr [ecx + 8]
            fld dword ptr [esp + 4]
            fmul dword ptr [ecx]
            fcomp dword ptr [gFloatZero_0058b280]
            fnstsw ax
            test ah, 0x41
            je L005163d9
            mov dword ptr [ecx], edx
    L005163d9:
            fld dword ptr [esp + 8]
            fmul dword ptr [ecx + 4]
            fcomp dword ptr [gFloatZero_0058b280]
            fnstsw ax
            test ah, 0x41
            je L005163f0
            mov dword ptr [ecx + 4], edx
    L005163f0:
            fld dword ptr [esp + 0xc]
            fmul dword ptr [ecx + 8]
            fcomp dword ptr [gFloatZero_0058b280]
            fnstsw ax
            test ah, 0x41
            je L00516407
            mov dword ptr [ecx + 8], edx
    L00516407:
            pop esi
            add esp, 0xc
            ret
            nop
            nop
            nop
            nop
    }
}
