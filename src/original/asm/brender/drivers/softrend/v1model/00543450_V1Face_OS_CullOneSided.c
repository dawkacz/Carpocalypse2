/* Original assembly of V1Face_OS_CullOneSided. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543450
void C2_NAKED C2_HOOK_CDECL V1Face_OS_CullOneSided(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov ecx, dword ptr [esp + 8]
            push edi
            mov eax, dword ptr [ecx + 0x550]
            sub eax, 0xf1
            je L005434c6
            dec eax
            je L005434b6
            mov edx, dword ptr [rend+0x34]
            mov ecx, dword ptr [rend+0x4]
            xor eax, eax
            test edx, edx
            jle L0054348b
            add ecx, 2
    L0054347a:
            mov byte ptr [ecx], 4
            mov edx, dword ptr [rend+0x34]
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L0054347a
    L0054348b:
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
    L005434b6:
            push ecx
            mov ecx, dword ptr [esp + 0xc]
            push ecx
            call V1Face_CullOneSidedParallel
            add esp, 8
            pop edi
            ret
    L005434c6:
            mov edx, dword ptr [esp + 8]
            push ecx
            push edx
            call V1Face_CullOneSidedPerspective
            add esp, 8
            pop edi
            ret
    }
}
