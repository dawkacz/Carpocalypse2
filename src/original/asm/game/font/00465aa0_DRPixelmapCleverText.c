/* Original assembly of DRPixelmapCleverText. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00465aa0
void C2_NAKED C2_HOOK_FASTCALL DRPixelmapCleverText(br_pixelmap* pPixelmap, int pX, int pY, tDR_font* pFont, const char* pText, int pRight_edge) {
    __asm {
            sub esp, 0x214
            push ebx
            push ebp
            mov dword ptr [esp + 8], edx
            mov dword ptr [esp + 0xc], edx
            mov edx, dword ptr [esp + 0x228]
            push esi
            push edi
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            or ebx, 0xffffffff
            mov ebp, edx
            repne scasb
            not ecx
            dec ecx
            mov dword ptr [esp + 0x20], ebp
            test ecx, ecx
            jle L00465c59
            mov edi, dword ptr [esp + 0x22c]
            mov dword ptr [esp + 0x1c], ecx
    L00465ae1:
            mov al, byte ptr [ebp]
            test al, al
            jge L00465bc2
            test ebx, ebx
            jl L00465b28
            mov eax, dword ptr [gRender_poly_text]
            mov byte ptr [esp + ebx + 0x25], 0
            mov ecx, dword ptr [edi + 0x1c]
            push eax
            mov eax, dword ptr [esp + 0x22c]
            push 0
            mov edx, dword ptr [ecx*4 + gDRFont_to_polyfont_mapping]
            lea ecx, [esp + 0x2c]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            call PolyFontText
            or ebx, 0xffffffff
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x14], ecx
    L00465b28:
            movsx eax, byte ptr [ebp]
            mov edx, eax
            mov ebp, offset gFonts
            shl edx, 3
            sub edx, eax
            lea eax, [eax + edx*4]
            shl eax, 5
            sub ebp, eax
            mov ecx, dword ptr [ebp + 0x1c]
            mov eax, dword ptr [ecx*4 + gDRFont_to_polyfont_mapping]
            lea ecx, [eax + eax*4]
            lea edx, [ecx + ecx*4]
            lea eax, [eax + edx*4]
            lea esi, [eax + eax*8]
            shl esi, 3
            mov eax, dword ptr [esi + gPoly_fonts+0x60]
            test eax, eax
            jne L00465b68
            call LoadInterfaceFonts
    L00465b68:
            mov eax, dword ptr [edi + 0x1c]
            mov esi, dword ptr [esi + gPoly_fonts+0x50]
            mov eax, dword ptr [eax*4 + gDRFont_to_polyfont_mapping]
            lea ecx, [eax + eax*4]
            lea ecx, [ecx + ecx*4]
            lea eax, [eax + ecx*4]
            lea edi, [eax + eax*8]
            shl edi, 3
            mov eax, dword ptr [edi + gPoly_fonts+0x60]
            test eax, eax
            jne L00465b96
            call LoadInterfaceFonts
    L00465b96:
            mov ecx, dword ptr [edi + gPoly_fonts+0x50]
            mov eax, esi
            sub eax, ecx
            mov ecx, dword ptr [esp + 0x228]
            cdq
            sub eax, edx
            mov edi, ebp
            mov ebp, dword ptr [esp + 0x20]
            sar eax, 1
            neg eax
            add ecx, eax
            mov dword ptr [esp + 0x228], ecx
            jmp L00465c43
    L00465bc2:
            movsx ecx, al
            inc ebx
            cmp cl, 0x61
            mov byte ptr [esp + 0x18], cl
            mov byte ptr [esp + ebx + 0x24], cl
            mov edx, dword ptr [edi + 0x1c]
            mov eax, dword ptr [edx*4 + gDRFont_to_polyfont_mapping]
            jb L00465be9
            cmp cl, 0x7a
            ja L00465be9
            sub cl, 0x20
            mov byte ptr [esp + 0x18], cl
    L00465be9:
            lea ecx, [eax + eax*4]
            lea ecx, [ecx + ecx*4]
            lea ecx, [eax + ecx*4]
            lea edx, [ecx + ecx*8]
            mov ecx, dword ptr [esp + 0x18]
            and ecx, 0xff
            mov esi, ecx
            shl esi, 3
            shl edx, 3
            sub esi, ecx
            lea ecx, [edx + esi*4]
            mov esi, dword ptr [ecx + gPoly_fonts+0x6c]
            test esi, esi
            je L00465c1e
            mov ecx, dword ptr [ecx + gPoly_fonts+0x74]
            jmp L00465c24
    L00465c1e:
            mov ecx, dword ptr [edx + gPoly_fonts+0x54]
    L00465c24:
            lea esi, [eax + eax*4]
            lea edx, [esi + esi*4]
            lea eax, [eax + edx*4]
            lea eax, [eax + eax*8]
            mov edx, dword ptr [eax*8 + gPoly_fonts+0x48]
            mov eax, dword ptr [esp + 0x10]
            add edx, ecx
            add eax, edx
            mov dword ptr [esp + 0x10], eax
    L00465c43:
            mov eax, dword ptr [esp + 0x1c]
            inc ebp
            dec eax
            mov dword ptr [esp + 0x20], ebp
            mov dword ptr [esp + 0x1c], eax
            jne L00465ae1
            jmp L00465c60
    L00465c59:
            mov edi, dword ptr [esp + 0x22c]
    L00465c60:
            test ebx, ebx
            jl L00465c91
            mov eax, dword ptr [gRender_poly_text]
            mov byte ptr [esp + ebx + 0x25], 0
            mov ecx, dword ptr [edi + 0x1c]
            push eax
            mov eax, dword ptr [esp + 0x22c]
            push 0
            mov edx, dword ptr [ecx*4 + gDRFont_to_polyfont_mapping]
            lea ecx, [esp + 0x2c]
            push edx
            mov edx, dword ptr [esp + 0x20]
            push eax
            call PolyFontText
    L00465c91:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x214
            ret 0x10
            nop
            nop
    }
}
