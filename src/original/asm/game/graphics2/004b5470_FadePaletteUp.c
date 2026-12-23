/* Original assembly of FadePaletteUp. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b5470
void C2_NAKED C2_HOOK_FASTCALL FadePaletteUp(void) {
    __asm {
            mov eax, dword ptr [gFaded_palette]
            test eax, eax
            je L004b55e6
            push edi
            push esi
            push ebp
            push ebx
            mov dword ptr [gFaded_palette], 0
            call PDGetTotalTime
            mov ebp, eax
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x1f4
            jge L004b5590
    L004b54a4:
            shl eax, 8
            mov ecx, eax
            mov eax, 0x10624dd3
            imul ecx
            sar edx, 5
            mov eax, edx
            mov edi, dword ptr [gScratch_pixels]
            shr eax, 0x1f
            add edx, eax
            mov eax, dword ptr [gCurrent_palette]
            mov ecx, 0x100
            mov esi, dword ptr [eax + 8]
            xor eax, eax
            rep movsd
    L004b54d1:
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov ebx, edx
            mov cl, byte ptr [esi + eax]
            add eax, 4
            imul ebx, ecx
            shr ebx, 8
            mov byte ptr [esi + eax - 4], bl
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov ebx, edx
            mov cl, byte ptr [esi + eax - 3]
            imul ebx, ecx
            shr ebx, 8
            mov byte ptr [esi + eax - 3], bl
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov ebx, edx
            mov cl, byte ptr [esi + eax - 2]
            imul ebx, ecx
            shr ebx, 8
            mov byte ptr [esi + eax - 2], bl
            mov esi, dword ptr [gScratch_pixels]
            xor ecx, ecx
            mov ebx, edx
            mov cl, byte ptr [esi + eax - 1]
            imul ebx, ecx
            shr ebx, 8
            mov byte ptr [esi + eax - 1], bl
            cmp eax, 0x400
            jl L004b54d1
            mov esi, dword ptr [gScratch_palette]
            mov edx, dword ptr [esi + 8]
            mov dword ptr [edx], 0
            mov eax, dword ptr [gFaded_palette]
            test eax, eax
            mov dword ptr [gPalette_changed], 0
            jne L004b5563
            mov ecx, esi
            call PDSetPalette
    L004b5563:
            mov edi, dword ptr [gRender_palette]
            xor eax, eax
            cmp esi, edi
            mov esi, dword ptr [gPalette_munged]
            setne al
            or esi, eax
            mov dword ptr [gPalette_munged], esi
            call PDGetTotalTime
            sub eax, ebp
            cmp eax, 0x1f4
            jl L004b54a4
    L004b5590:
            mov ebx, dword ptr [gCurrent_palette]
            mov ecx, dword ptr [ebx + 8]
            mov dword ptr [ecx], 0
            mov esi, dword ptr [ebx + 8]
            mov edi, dword ptr [gCurrent_palette_pixels]
            mov ecx, 0x100
            rep movsd
            mov eax, dword ptr [gFaded_palette]
            mov dword ptr [gPalette_changed], 0
            test eax, eax
            jne L004b55c9
            mov ecx, ebx
            call PDSetPalette
    L004b55c9:
            mov ecx, dword ptr [gRender_palette]
            mov eax, dword ptr [gPalette_munged]
            xor edx, edx
            cmp ebx, ecx
            setne dl
            pop ebx
            or eax, edx
            pop ebp
            pop esi
            mov dword ptr [gPalette_munged], eax
            pop edi
    L004b55e6:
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
    }
}
