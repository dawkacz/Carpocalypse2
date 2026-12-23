/* Original assembly of TransparentPolyFontText. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00465380
void C2_NAKED C2_HOOK_FASTCALL TransparentPolyFontText(const char *pText, int pX, int pY, int pFont, tJustification pJust, int pRender, double pOpacity_factor) {
    __asm {
            sub esp, 0x24
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            mov ecx, dword ptr [esp + 0x38]
            xor esi, esi
            push edi
            mov dword ptr [esp + 0x10], edx
            lea eax, [ecx + ecx*4]
            mov dword ptr [esp + 0x14], ebp
            lea eax, [eax + eax*4]
            lea eax, [ecx + eax*4]
            lea ebx, [eax + eax*8]
            shl ebx, 3
            cmp dword ptr [ebx + gPoly_fonts+0x60], esi
            jne L004653b3
            call LoadInterfaceFonts
    L004653b3:
            cmp dword ptr [esp + 0x44], esi
            je L004653be
            call CleanPolyFontDanglers
    L004653be:
            mov eax, dword ptr [esp + 0x40]
            dec eax
            je L00465477
            dec eax
            jne L00465504
            mov eax, dword ptr [ebx + gPoly_fonts+0x60]
            mov dword ptr [esp + 0x18], esi
            cmp eax, esi
            jne L004653e3
            call LoadInterfaceFonts
    L004653e3:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test ecx, ecx
            jle L0046543c
    L004653f5:
            mov al, byte ptr [edx + ebp]
            cmp al, 0x61
            mov byte ptr [esp + 0x40], al
            jb L0046540a
            cmp al, 0x7a
            ja L0046540a
            add al, 0xe0
            mov byte ptr [esp + 0x40], al
    L0046540a:
            mov eax, dword ptr [esp + 0x40]
            and eax, 0xff
            mov edi, eax
            shl edi, 3
            sub edi, eax
            lea eax, [ebx + edi*4]
            mov edi, dword ptr [eax + gPoly_fonts+0x6c]
            test edi, edi
            je L0046542f
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L00465435
    L0046542f:
            mov eax, dword ptr [ebx + gPoly_fonts+0x54]
    L00465435:
            add esi, eax
            inc edx
            cmp edx, ecx
            jl L004653f5
    L0046543c:
            cmp ecx, 1
            jle L0046545f
            mov eax, dword ptr [ebx + gPoly_fonts+0x48]
            dec ecx
            imul eax, ecx
            add eax, esi
            mov ecx, dword ptr [esp + 0x10]
            cdq
            sub eax, edx
            sar eax, 1
            neg eax
            add ecx, eax
            jmp L00465500
    L0046545f:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            add eax, esi
            cdq
            sub eax, edx
            sar eax, 1
            neg eax
            add ecx, eax
            jmp L00465500
    L00465477:
            mov eax, dword ptr [ebx + gPoly_fonts+0x60]
            mov dword ptr [esp + 0x18], esi
            cmp eax, esi
            jne L0046548a
            call LoadInterfaceFonts
    L0046548a:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test ecx, ecx
            jle L004654e3
    L0046549c:
            mov al, byte ptr [edx + ebp]
            cmp al, 0x61
            mov byte ptr [esp + 0x40], al
            jb L004654b1
            cmp al, 0x7a
            ja L004654b1
            add al, 0xe0
            mov byte ptr [esp + 0x40], al
    L004654b1:
            mov eax, dword ptr [esp + 0x40]
            and eax, 0xff
            mov edi, eax
            shl edi, 3
            sub edi, eax
            lea eax, [ebx + edi*4]
            mov edi, dword ptr [eax + gPoly_fonts+0x6c]
            test edi, edi
            je L004654d6
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L004654dc
    L004654d6:
            mov eax, dword ptr [ebx + gPoly_fonts+0x54]
    L004654dc:
            add esi, eax
            inc edx
            cmp edx, ecx
            jl L0046549c
    L004654e3:
            cmp ecx, 1
            jle L004654f4
            mov eax, dword ptr [ebx + gPoly_fonts+0x48]
            dec ecx
            imul eax, ecx
            jmp L004654f8
    L004654f4:
            mov eax, dword ptr [esp + 0x18]
    L004654f8:
            mov ecx, dword ptr [esp + 0x10]
            add eax, esi
            sub ecx, eax
    L00465500:
            mov dword ptr [esp + 0x10], ecx
    L00465504:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            mov esi, ecx
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            lea edx, [esi + ecx]
            cmp edx, 0x100
            jge L004657a0
            fld qword ptr [esp + 0x48]
            fmul qword ptr [gMatchDouble_0058a048]
            mov dword ptr [esp + 0x1c], 0x85
            mov dword ptr [esp + 0x20], 1
            mov dword ptr [esp + 0x24], 0xbe
            call _ftol
            fild dword ptr [esp + 0x10]
            shl eax, 0x10
            mov dword ptr [esp + 0x28], eax
            xor eax, eax
            fstp dword ptr [esp + 0x48]
            mov ecx, dword ptr [esp + 0x48]
            cmp esi, eax
            mov dword ptr [esp + 0x2c], eax
            mov dword ptr [esp + 0x30], eax
            mov dword ptr [esp + 0x40], ecx
            jle L004656e6
            mov edi, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x10], esi
            mov ebp, 0xbf8ccccd
    L00465584:
            mov eax, dword ptr [esp + 0x14]
            mov dl, byte ptr [eax]
            inc eax
            cmp dl, 0xd
            mov byte ptr [esp + 0x38], dl
            mov dword ptr [esp + 0x14], eax
            jne L004655ad
            mov edx, dword ptr [esp + 0x48]
            mov eax, dword ptr [ebx + gPoly_fonts+0x50]
            mov dword ptr [esp + 0x40], edx
            add edi, eax
            jmp L004656d7
    L004655ad:
            cmp dl, 0x61
            jb L004655be
            cmp dl, 0x7a
            ja L004655be
            add dl, 0xe0
            mov byte ptr [esp + 0x38], dl
    L004655be:
            mov eax, dword ptr [esp + 0x38]
            and eax, 0xff
            mov esi, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            mov eax, dword ptr [ebx + esi + gPoly_fonts+0x6c]
            test eax, eax
            je L004656c9
            mov eax, dword ptr [gCount_polyfont_glyph_actors]
            mov ecx, dword ptr [eax*4 + gPolyfont_glyph_actors]
            mov eax, dword ptr [esi + ebx + gPoly_fonts+0x64]
            mov dword ptr [ecx + 0x18], eax
            mov ecx, dword ptr [esp + 0x3c]
            call GetPolyFontMaterial
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            push 0x7fff
            mov edx, dword ptr [ecx*4 + gPolyfont_glyph_actors]
            mov dword ptr [edx + 0x1c], eax
            mov eax, dword ptr [gCount_polyfont_glyph_actors]
            mov ecx, dword ptr [eax*4 + gPolyfont_glyph_actors]
            lea eax, [esp + 0x20]
            mov edx, dword ptr [ecx + 0x1c]
            mov dword ptr [edx + 0x58], eax
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            mov edx, dword ptr [ecx*4 + gPolyfont_glyph_actors]
            mov eax, dword ptr [edx + 0x1c]
            push eax
            call BrMaterialUpdate
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            mov eax, dword ptr [gString_root_actor]
            add esp, 8
            mov edx, dword ptr [ecx*4 + gPolyfont_glyph_actors]
            push edx
            push eax
            call BrActorAdd
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            mov eax, dword ptr [esp + 0x48]
            add esp, 8
            mov edx, dword ptr [ecx*4 + gPolyfont_glyph_actors]
            mov ecx, edi
            neg ecx
            mov dword ptr [edx + 0x50], eax
            mov edx, dword ptr [gCount_polyfont_glyph_actors]
            mov dword ptr [esp + 0x18], ecx
            fild dword ptr [esp + 0x18]
            mov eax, dword ptr [edx*4 + gPolyfont_glyph_actors]
            fstp dword ptr [eax + 0x54]
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            mov edx, dword ptr [ecx*4 + gPolyfont_glyph_actors]
            mov dword ptr [edx + 0x58], ebp
            mov eax, dword ptr [ebx + gPoly_fonts+0x48]
            add eax, dword ptr [ebx + esi + gPoly_fonts+0x74]
            mov dword ptr [esp + 0x18], eax
            mov eax, dword ptr [gCount_polyfont_glyph_actors]
            fild dword ptr [esp + 0x18]
            inc eax
            mov dword ptr [gCount_polyfont_glyph_actors], eax
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x40]
            jmp L004656d7
    L004656c9:
            fild dword ptr [ebx + gPoly_fonts+0x54]
            fadd dword ptr [esp + 0x40]
            fstp dword ptr [esp + 0x40]
    L004656d7:
            mov eax, dword ptr [esp + 0x10]
            dec eax
            mov dword ptr [esp + 0x10], eax
            jne L00465584
    L004656e6:
            mov eax, dword ptr [esp + 0x44]
            test eax, eax
            je L004657a0
            mov ecx, dword ptr [gString_root_actor]
            mov edx, dword ptr [gHUD_root]
            push ecx
            push edx
            call BrActorAdd
            mov eax, dword ptr [gBack_screen]
            xor esi, esi
            xor edi, edi
            xor ecx, ecx
            movsx ebx, word ptr [eax + 0x38]
            movsx ebp, word ptr [eax + 0x3a]
            mov si, word ptr [eax + 0x30]
            mov di, word ptr [eax + 0x32]
            mov word ptr [eax + 0x38], cx
            mov eax, dword ptr [gBack_screen]
            add esp, 8
            mov word ptr [eax + 0x3a], cx
            mov edx, dword ptr [gBack_screen]
            mov word ptr [edx + 0x30], cx
            mov eax, dword ptr [gBack_screen]
            mov word ptr [eax + 0x32], cx
            mov ecx, dword ptr [gDepth_buffer]
            mov edx, dword ptr [gBack_screen]
            mov eax, dword ptr [gHUD_camera]
            push ecx
            mov ecx, dword ptr [gHUD_root]
            push edx
            push eax
            push ecx
            call BrZbSceneRender
            mov edx, dword ptr [gBack_screen]
            add esp, 0x10
            mov word ptr [edx + 0x38], bx
            mov eax, dword ptr [gBack_screen]
            mov word ptr [eax + 0x3a], bp
            mov ecx, dword ptr [gBack_screen]
            mov word ptr [ecx + 0x30], si
            mov edx, dword ptr [gBack_screen]
            mov word ptr [edx + 0x32], di
            mov eax, dword ptr [gString_root_actor]
            push eax
            call BrActorRemove
            add esp, 4
            call CleanPolyFontDanglers
    L004657a0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x24
            ret 0x18
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
