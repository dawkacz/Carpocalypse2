/* Original assembly of GetPolyFontMaterial. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00465250
C2_NAKED br_material* C2_HOOK_FASTCALL GetPolyFontMaterial(int pFont_index, char pChar) {
    __asm {
            push ecx
            lea eax, [ecx + ecx*4]
            mov byte ptr [esp], dl
            mov edx, dword ptr [esp]
            push ebx
            lea eax, [eax + eax*4]
            and edx, 0xff
            push esi
            push edi
            lea eax, [ecx + eax*4]
            shl ecx, 8
            lea ebx, [eax + eax*8]
            lea eax, [edx*8]
            shl ebx, 3
            sub eax, edx
            add ecx, edx
            lea edi, [ebx + eax*4]
            mov eax, dword ptr [edi + gPoly_fonts+0x68]
            test eax, eax
            je L004652b8
            mov edx, dword ptr [eax + 0x94]
            and edx, 0xffff
            cmp edx, ecx
            jne L004652b8
            mov edx, dword ptr [polyFontMaterialCounter]
            and edx, 0xffff
            shl edx, 0x10
            add edx, ecx
            mov dword ptr [eax + 0x94], edx
            pop edi
            pop esi
            pop ebx
            pop ecx
            ret
    L004652b8:
            mov eax, dword ptr [currentPolyFontMaterialIdx]
    L004652bd:
            inc eax
            inc word ptr [polyFontMaterialCounter]
            cmp eax, 0x50
            mov dword ptr [currentPolyFontMaterialIdx], eax
            jl L004652d6
            xor eax, eax
            mov dword ptr [currentPolyFontMaterialIdx], eax
    L004652d6:
            mov edx, dword ptr [eax*4 + gPoly_font_materials]
            mov esi, dword ptr [polyFontMaterialCounter]
            mov edx, dword ptr [edx + 0x94]
            shr edx, 0x10
            sub esi, edx
            cmp si, 0x50
            jb L004652bd
            mov esi, dword ptr [eax*4 + gPoly_font_materials]
            mov dword ptr [edi + gPoly_fonts+0x68], esi
            mov eax, dword ptr [edi + gPoly_fonts+0x70]
            mov edx, dword ptr [eax*4 + gTexture_maps]
            mov dword ptr [esi + 0x40], edx
            mov eax, dword ptr [polyFontMaterialCounter]
            and eax, 0xffff
            shl eax, 0x10
            add eax, ecx
            lea ecx, [esi + 0x24]
            mov dword ptr [esi + 0x94], eax
            fild dword ptr [ebx + gPoly_fonts+0x58]
            fmul dword ptr [gMatchFloat_0058a040]
            fstp dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 0xc]
            push eax
            push eax
            push ecx
            call BrMatrix23Scale
            mov edx, dword ptr [edi + gPoly_fonts+0x78]
            add esp, 0xc
            mov dword ptr [esi + 0x34], edx
            mov eax, dword ptr [edi + gPoly_fonts+0x7c]
            push 0x7fff
            push esi
            mov dword ptr [esi + 0x38], eax
            mov dword ptr [esi + 0x58], 0
            call BrMaterialUpdate
            add esp, 8
            mov eax, esi
            pop edi
            pop esi
            pop ebx
            pop ecx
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
    }
}
