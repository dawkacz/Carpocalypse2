/* Original assembly of SetFadedPalette. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b5390
void C2_NAKED C2_HOOK_FASTCALL SetFadedPalette(tU32 pDegree) {
    __asm {
            mov eax, dword ptr [gCurrent_palette]
            push esi
            mov edx, ecx
            push edi
            mov esi, dword ptr [eax + 8]
            mov edi, dword ptr [gScratch_pixels]
            mov ecx, 0x100
            xor eax, eax
            rep movsd
    L004b53ab:
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov cl, byte ptr [esi + eax]
            add eax, 4
            imul ecx, edx
            shr ecx, 8
            mov byte ptr [esi + eax - 4], cl
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov cl, byte ptr [esi + eax - 3]
            imul ecx, edx
            shr ecx, 8
            mov byte ptr [esi + eax - 3], cl
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov cl, byte ptr [esi + eax - 2]
            imul ecx, edx
            shr ecx, 8
            mov byte ptr [esi + eax - 2], cl
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov cl, byte ptr [esi + eax - 1]
            imul ecx, edx
            shr ecx, 8
            mov byte ptr [esi + eax - 1], cl
            cmp eax, 0x400
            jl L004b53ab
            mov eax, dword ptr [gScratch_palette]
            mov esi, eax
            mov edx, dword ptr [eax + 8]
            mov dword ptr [edx], 0
            mov eax, dword ptr [gFaded_palette]
            test eax, eax
            mov dword ptr [gPalette_changed], 0
            jne L004b5436
            mov ecx, esi
            call PDSetPalette
    L004b5436:
            mov edx, dword ptr [gRender_palette]
            mov ecx, dword ptr [gPalette_munged]
            xor eax, eax
            cmp esi, edx
            setne al
            or ecx, eax
            pop edi
            mov dword ptr [gPalette_munged], ecx
            pop esi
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
    }
}
