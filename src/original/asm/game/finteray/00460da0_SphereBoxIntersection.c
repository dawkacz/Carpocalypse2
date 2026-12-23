/* Original assembly of SphereBoxIntersection. finteray.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW  0x00460da0
int C2_NAKED C2_HOOK_FASTCALL SphereBoxIntersection(br_bounds* pBounds, br_vector3* pPoint, br_scalar pRadius_squared, br_vector3* pClosest) {
    __asm {
            fld dword ptr [gUNK_00589fac]
            push esi
            mov esi, dword ptr [esp + 0xc]
            push edi
            sub esi, ecx
            sub edx, ecx
            mov edi, 3
    L00460db5:
            fld dword ptr [edx + ecx]
            fcomp dword ptr [ecx]
            fnstsw ax
            test ah, 0x41
            je L00460dc5
            fld dword ptr [ecx]
            jmp L00460dda
    L00460dc5:
            fld dword ptr [edx + ecx]
            fcomp dword ptr [ecx + 0xc]
            fnstsw ax
            test ah, 1
            jne L00460dd7
            fld dword ptr [ecx + 0xc]
            jmp L00460dda
    L00460dd7:
            fld dword ptr [edx + ecx]
    L00460dda:
            fst dword ptr [esi + ecx]
            fsubr dword ptr [edx + ecx]
            fld st(0)
            fmul st(0), st(1)
            add ecx, 4
            dec edi
            faddp st(2), st(0)
            fstp st(0)
            jne L00460db5
            fcomp dword ptr [esp + 0xc]
            fnstsw ax
            test ah, 0x41
            je L00460e03
            mov eax, 1
            pop edi
            pop esi
            ret 8
    L00460e03:
            pop edi
            xor eax, eax
            pop esi
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
