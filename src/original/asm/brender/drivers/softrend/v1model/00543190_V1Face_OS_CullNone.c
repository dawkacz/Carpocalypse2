/* Original assembly of V1Face_OS_CullNone. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543190
void C2_NAKED C2_HOOK_CDECL V1Face_OS_CullNone(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov edx, dword ptr [rend+0x34]
            mov ecx, dword ptr [rend+0x4]
            xor eax, eax
            push edi
            test edx, edx
            jle L005431b7
            add ecx, 2
    L005431a6:
            mov byte ptr [ecx], 4
            mov edx, dword ptr [rend+0x34]
            inc eax
            add ecx, 4
            cmp eax, edx
            jl L005431a6
    L005431b7:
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
            pop edi
            mov dword ptr [rend+0x1c], eax
            ret
    }
}
