/* Original assembly of DisposeInterfaceFonts. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004640f0
void C2_NAKED C2_HOOK_FASTCALL DisposeInterfaceFonts(void) {
    __asm {
            mov eax, dword ptr [gInterface_fonts_loaded]
            push ebx
            xor ebx, ebx
            cmp eax, ebx
            je L00464289
            push edi
            push esi
            mov eax, offset gPoly_fonts+0x6c
    L00464107:
            cmp dword ptr [eax], ebx
            je L00464113
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L00464113:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x1c6c
            jl L00464107
            mov dword ptr [gPoly_fonts+0x60], ebx
            mov eax, offset gPoly_fonts+0x1cd4
    L00464128:
            cmp dword ptr [eax], ebx
            je L00464134
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L00464134:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x38d4
            jl L00464128
            mov dword ptr [gPoly_fonts+0x1cc8], ebx
            mov eax, offset gPoly_fonts+0x393c
    L00464149:
            cmp dword ptr [eax], ebx
            je L00464155
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L00464155:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x553c
            jl L00464149
            mov dword ptr [gPoly_fonts+0x3930], ebx
            mov eax, offset gPoly_fonts+0x55a4
    L0046416a:
            cmp dword ptr [eax], ebx
            je L00464176
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L00464176:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x71a4
            jl L0046416a
            mov dword ptr [gPoly_fonts+0x5598], ebx
            mov eax, offset gPoly_fonts+0x11c7c
    L0046418b:
            cmp dword ptr [eax], ebx
            je L00464197
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L00464197:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x1387c
            jl L0046418b
            mov dword ptr [gPoly_fonts+0x11c70], ebx
            mov eax, offset gPoly_fonts+0x138e4
    L004641ac:
            cmp dword ptr [eax], ebx
            je L004641b8
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L004641b8:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x154e4
            jl L004641ac
            mov dword ptr [gPoly_fonts+0x138d8], ebx
            mov eax, offset gPoly_fonts+0x720c
    L004641cd:
            cmp dword ptr [eax], ebx
            je L004641d9
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L004641d9:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x8e0c
            jl L004641cd
            mov dword ptr [gPoly_fonts+0x7200], ebx
            mov eax, offset gPoly_fonts+0x8e74
    L004641ee:
            cmp dword ptr [eax], ebx
            je L004641fa
            mov dword ptr [eax - 4], ebx
            mov dword ptr [eax - 8], ebx
            mov dword ptr [eax], ebx
    L004641fa:
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0xaa74
            jl L004641ee
            mov ecx, 6
            mov dword ptr [gPoly_fonts+0x8e68], ebx
            call RemovePolyFont
            mov ecx, 7
            call RemovePolyFont
            mov ecx, 8
            call RemovePolyFont
            mov ecx, 9
            call RemovePolyFont
            mov ecx, 0x1a
            call RemovePolyFont
            mov ecx, dword ptr [gInterface_polyfont_texture_pages]
            xor edi, edi
            cmp ecx, ebx
            jle L00464281
    L00464248:
            lea esi, [edi + ecx]
            mov eax, dword ptr [esi*4 + gTexture_maps]
            cmp eax, ebx
            je L0046427c
            push eax
            call BrMapRemove
            mov eax, dword ptr [esi*4 + gTexture_maps]
            add esp, 4
            push eax
            call BrPixelmapFree
            mov ecx, dword ptr [gInterface_polyfont_texture_pages]
            add esp, 4
            mov dword ptr [esi*4 + gTexture_maps], ebx
    L0046427c:
            inc edi
            cmp edi, ecx
            jl L00464248
    L00464281:
            pop esi
            mov dword ptr [gInterface_fonts_loaded], ebx
            pop edi
    L00464289:
            pop ebx
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
