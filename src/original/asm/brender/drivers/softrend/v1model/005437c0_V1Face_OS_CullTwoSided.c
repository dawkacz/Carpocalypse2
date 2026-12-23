/* Original assembly of V1Face_OS_CullTwoSided. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005437c0
void C2_NAKED C2_HOOK_CDECL V1Face_OS_CullTwoSided(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            push edi
            mov eax, dword ptr [ecx + 0x550]
            sub eax, 0xf1
            je L00543836
            dec eax
            je L00543826
            mov edx, dword ptr [rend+0x34]
            mov ecx, dword ptr [rend+0x4]
            xor eax, eax
            test edx, edx
            jle L005437fb
            add ecx, 2
    L005437ea:
            mov byte ptr [ecx], 4
            mov edx, dword ptr [rend+0x34]
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L005437ea
    L005437fb:
            mov ecx, dword ptr [rend+0x38]
            mov edi, dword ptr [rend+0x8]
            mov edx, ecx
            mov eax, 0x1010101
            shr ecx, 2
            rep stosd
            mov ecx, edx
            and ecx, 3
            rep stosb
            mov eax, dword ptr [rend+0x34]
            mov dword ptr [rend+0x1c], eax
            pop edi
            ret
    L00543826:
            push ecx
            mov ecx, dword ptr [esp + 0xc]
            push ecx
            call V1Face_CullTwoSidedParallel
            add esp, 8
            pop edi
            ret
    L00543836:
            mov edx, dword ptr [esp + 8]
            push ecx
            push edx
            call V1Face_CullTwoSidedPerspective
            add esp, 8
            pop edi
            ret
    }
}
