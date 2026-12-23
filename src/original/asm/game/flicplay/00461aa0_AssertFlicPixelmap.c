/* Original assembly of AssertFlicPixelmap. flicplay.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00461aa0
void C2_NAKED C2_HOOK_FASTCALL AssertFlicPixelmap(tFlic_descriptor_ptr pFlic_info, br_pixelmap* pDest_pixelmap) {
    __asm {
            test edx, edx
            je L00461abd
            movsx eax, word ptr [edx + 0x28]
            push esi
            mov esi, dword ptr [ecx + 0x40]
            imul esi, eax
            mov eax, dword ptr [ecx + 0x3c]
            add esi, eax
            mov eax, dword ptr [edx + 8]
            add esi, eax
            mov dword ptr [ecx + 0x28], esi
            pop esi
    L00461abd:
            mov dword ptr [ecx + 0x38], edx
            ret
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
            nop
            nop
    }
}
