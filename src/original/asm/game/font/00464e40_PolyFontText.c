/* Original assembly of PolyFontText. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00464e40
void C2_NAKED C2_HOOK_FASTCALL PolyFontText(const char *pText, int pX, int pY, int pFont, tJustification pJust, int pRender) {
    __asm {
            sub esp, 0x10
            push ebx
            mov ebx, dword ptr [esp + 0x1c]
            push ebp
            push esi
            lea eax, [ebx + ebx*4]
            xor esi, esi
            mov ebp, ecx
            push edi
            lea eax, [eax + eax*4]
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x14], ebp
            lea ebx, [ebx + eax*4]
            lea ebx, [ebx + ebx*8]
            shl ebx, 3
            cmp dword ptr [ebx + gPoly_fonts+0x60], esi
            jne L00464e73
            call LoadInterfaceFonts
    L00464e73:
            cmp dword ptr [esp + 0x30], esi
            je L00464e7e
            call CleanPolyFontDanglers
    L00464e7e:
            mov eax, dword ptr [esp + 0x2c]
            dec eax
            je L00464f37
            dec eax
            jne L00464fc4
            mov eax, dword ptr [ebx + gPoly_fonts+0x60]
            mov dword ptr [esp + 0x18], esi
            cmp eax, esi
            jne L00464ea3
            call LoadInterfaceFonts
    L00464ea3:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test ecx, ecx
            jle L00464efc
    L00464eb5:
            mov al, byte ptr [edx + ebp]
            cmp al, 0x61
            mov byte ptr [esp + 0x2c], al
            jb L00464eca
            cmp al, 0x7a
            ja L00464eca
            add al, 0xe0
            mov byte ptr [esp + 0x2c], al
    L00464eca:
            mov eax, dword ptr [esp + 0x2c]
            and eax, 0xff
            mov edi, eax
            shl edi, 3
            sub edi, eax
            lea eax, [ebx + edi*4]
            mov edi, dword ptr [eax + gPoly_fonts+0x6c]
            test edi, edi
            je L00464eef
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L00464ef5
    L00464eef:
            mov eax, dword ptr [ebx + gPoly_fonts+0x54]
    L00464ef5:
            add esi, eax
            inc edx
            cmp edx, ecx
            jl L00464eb5
    L00464efc:
            cmp ecx, 1
            jle L00464f1f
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
            jmp L00464fc0
    L00464f1f:
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            add eax, esi
            cdq
            sub eax, edx
            sar eax, 1
            neg eax
            add ecx, eax
            jmp L00464fc0
    L00464f37:
            mov eax, dword ptr [ebx + gPoly_fonts+0x60]
            mov dword ptr [esp + 0x18], esi
            cmp eax, esi
            jne L00464f4a
            call LoadInterfaceFonts
    L00464f4a:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            xor edx, edx
            repne scasb
            not ecx
            dec ecx
            test ecx, ecx
            jle L00464fa3
    L00464f5c:
            mov al, byte ptr [edx + ebp]
            cmp al, 0x61
            mov byte ptr [esp + 0x2c], al
            jb L00464f71
            cmp al, 0x7a
            ja L00464f71
            add al, 0xe0
            mov byte ptr [esp + 0x2c], al
    L00464f71:
            mov eax, dword ptr [esp + 0x2c]
            and eax, 0xff
            mov edi, eax
            shl edi, 3
            sub edi, eax
            lea eax, [ebx + edi*4]
            mov edi, dword ptr [eax + gPoly_fonts+0x6c]
            test edi, edi
            je L00464f96
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L00464f9c
    L00464f96:
            mov eax, dword ptr [ebx + gPoly_fonts+0x54]
    L00464f9c:
            add esi, eax
            inc edx
            cmp edx, ecx
            jl L00464f5c
    L00464fa3:
            cmp ecx, 1
            jle L00464fb4
            mov eax, dword ptr [ebx + gPoly_fonts+0x48]
            dec ecx
            imul eax, ecx
            jmp L00464fb8
    L00464fb4:
            mov eax, dword ptr [esp + 0x18]
    L00464fb8:
            mov ecx, dword ptr [esp + 0x10]
            add eax, esi
            sub ecx, eax
    L00464fc0:
            mov dword ptr [esp + 0x10], ecx
    L00464fc4:
            mov edi, ebp
            or ecx, 0xffffffff
            xor eax, eax
            mov edx, dword ptr [gCount_polyfont_glyph_actors]
            repne scasb
            not ecx
            dec ecx
            lea eax, [ecx + edx]
            cmp eax, 0x100
            jge L0046523c
            fild dword ptr [esp + 0x10]
            test ecx, ecx
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x2c], edx
            jle L0046513a
            mov edi, dword ptr [esp + 0x24]
            mov dword ptr [esp + 0x18], ecx
            mov ebp, 0xbf8ccccd
    L00465009:
            mov eax, dword ptr [esp + 0x14]
            mov dl, byte ptr [eax]
            inc eax
            cmp dl, 0xd
            mov byte ptr [esp + 0x24], dl
            mov dword ptr [esp + 0x14], eax
            jne L00465032
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [esp + 0x2c], eax
            mov eax, dword ptr [ebx + gPoly_fonts+0x50]
            add edi, eax
            jmp L0046512b
    L00465032:
            cmp dl, 0x61
            jb L00465043
            cmp dl, 0x7a
            ja L00465043
            add dl, 0xe0
            mov byte ptr [esp + 0x24], dl
    L00465043:
            mov eax, dword ptr [esp + 0x24]
            and eax, 0xff
            mov esi, eax
            shl esi, 3
            sub esi, eax
            shl esi, 2
            mov eax, dword ptr [ebx + esi + gPoly_fonts+0x6c]
            test eax, eax
            je L0046511d
            mov ecx, dword ptr [gCount_polyfont_glyph_actors]
            mov eax, dword ptr [ecx*4 + gPolyfont_glyph_actors]
            mov ecx, dword ptr [esi + ebx + gPoly_fonts+0x64]
            mov dword ptr [eax + 0x18], ecx
            mov ecx, dword ptr [esp + 0x28]
            call GetPolyFontMaterial
            mov edx, dword ptr [gCount_polyfont_glyph_actors]
            mov ecx, dword ptr [edx*4 + gPolyfont_glyph_actors]
            mov dword ptr [ecx + 0x1c], eax
            mov edx, dword ptr [gCount_polyfont_glyph_actors]
            mov ecx, dword ptr [gString_root_actor]
            mov eax, dword ptr [edx*4 + gPolyfont_glyph_actors]
            push eax
            push ecx
            call BrActorAdd
            mov edx, dword ptr [gCount_polyfont_glyph_actors]
            mov ecx, dword ptr [esp + 0x34]
            add esp, 8
            mov eax, dword ptr [edx*4 + gPolyfont_glyph_actors]
            mov edx, edi
            neg edx
            mov dword ptr [eax + 0x50], ecx
            mov eax, dword ptr [gCount_polyfont_glyph_actors]
            mov dword ptr [esp + 0x1c], edx
            fild dword ptr [esp + 0x1c]
            mov ecx, dword ptr [eax*4 + gPolyfont_glyph_actors]
            fstp dword ptr [ecx + 0x54]
            mov edx, dword ptr [gCount_polyfont_glyph_actors]
            mov eax, dword ptr [edx*4 + gPolyfont_glyph_actors]
            mov dword ptr [eax + 0x58], ebp
            mov ecx, dword ptr [ebx + gPoly_fonts+0x48]
            mov edx, dword ptr [ebx + esi + gPoly_fonts+0x74]
            mov eax, dword ptr [gCount_polyfont_glyph_actors]
            add ecx, edx
            inc eax
            mov dword ptr [esp + 0x1c], ecx
            mov dword ptr [gCount_polyfont_glyph_actors], eax
            fild dword ptr [esp + 0x1c]
            fadd dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
            jmp L0046512b
    L0046511d:
            fild dword ptr [ebx + gPoly_fonts+0x54]
            fadd dword ptr [esp + 0x2c]
            fstp dword ptr [esp + 0x2c]
    L0046512b:
            mov eax, dword ptr [esp + 0x18]
            dec eax
            mov dword ptr [esp + 0x18], eax
            jne L00465009
    L0046513a:
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            je L0046523c
            mov edx, dword ptr [gString_root_actor]
            mov eax, dword ptr [gHUD_root]
            push edx
            push eax
            call BrActorAdd
            mov eax, dword ptr [gBack_screen]
            xor esi, esi
            xor edi, edi
            xor ebx, ebx
            movsx ecx, word ptr [eax + 0x38]
            mov si, word ptr [eax + 0x34]
            mov di, word ptr [eax + 0x36]
            movsx edx, word ptr [eax + 0x3a]
            mov bx, word ptr [eax + 0x30]
            mov dword ptr [esp + 0x30], ecx
            xor ebp, ebp
            xor ecx, ecx
            mov bp, word ptr [eax + 0x32]
            mov word ptr [eax + 0x38], cx
            mov eax, dword ptr [gBack_screen]
            mov dword ptr [esp + 0x38], edx
            add esp, 8
            mov word ptr [eax + 0x3a], cx
            mov edx, dword ptr [gBack_screen]
            mov word ptr [edx + 0x30], cx
            mov eax, dword ptr [gBack_screen]
            mov word ptr [eax + 0x32], cx
            mov ecx, dword ptr [gBack_screen]
            mov word ptr [ecx + 0x34], 0x280
            mov edx, dword ptr [gBack_screen]
            mov word ptr [edx + 0x36], 0x1e0
            mov eax, dword ptr [gDepth_buffer]
            mov ecx, dword ptr [gBack_screen]
            mov edx, dword ptr [gHUD_camera]
            push eax
            mov eax, dword ptr [gHUD_root]
            push ecx
            push edx
            push eax
            call BrZbSceneRender
            mov ecx, dword ptr [gBack_screen]
            add esp, 0x10
            mov word ptr [ecx + 0x34], si
            mov edx, dword ptr [gBack_screen]
            mov cx, word ptr [esp + 0x28]
            mov word ptr [edx + 0x36], di
            mov eax, dword ptr [gBack_screen]
            mov word ptr [eax + 0x38], cx
            mov edx, dword ptr [gBack_screen]
            mov ax, word ptr [esp + 0x30]
            mov word ptr [edx + 0x3a], ax
            mov ecx, dword ptr [gBack_screen]
            mov word ptr [ecx + 0x30], bx
            mov edx, dword ptr [gBack_screen]
            mov word ptr [edx + 0x32], bp
            mov eax, dword ptr [gString_root_actor]
            push eax
            call BrActorRemove
            add esp, 4
            call CleanPolyFontDanglers
    L0046523c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10
            ret 0x10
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
