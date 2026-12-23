/* Original assembly of InitPolyFonts. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00463d40
void C2_NAKED C2_HOOK_FASTCALL InitPolyFonts(void) {
    __asm {
            sub esp, 0x10c
            mov edx, offset gMatchFloat_0059afd4
            xor ecx, ecx
            push ebx
            push ebp
            push esi
            push edi
            call PrintMemoryDump
            mov edi, offset gPoly_font_materials
            xor ebx, ebx
            mov ebp, 0x2806
    L00463d62:
            push 0x59afc0
            call BrMaterialAllocate
            mov esi, eax
            add esp, 4
            cmp esi, ebx
            jne L00463d82
            push 0x59afa0
            call BrFailure
            add esp, 4
    L00463d82:
            mov dword ptr [esi + 0x20], ebp
            mov eax, dword ptr [gTexture_maps]
            push esi
            mov dword ptr [esi + 0x40], eax
            call BrMaterialAdd
            mov dword ptr [edi], esi
            add edi, 4
            add esp, 4
            cmp edi, offset currentPolyFontMaterialIdx
            jl L00463d62
            mov ecx, 0xbfbe
            xor eax, eax
            mov edi, offset gPoly_fonts
            push ebx
            rep stosd
            push ebx
            call BrActorAllocate
            add esp, 8
            cmp eax, ebx
            mov dword ptr [gString_root_actor], eax
            jne L00463dd3
            push 0x5e
            call FatalError
            mov eax, dword ptr [gString_root_actor]
            add esp, 4
    L00463dd3:
            mov dword ptr [eax + 0x14], 0x59af8c
            mov ecx, dword ptr [gString_root_actor]
            mov edi, 5
            mov esi, offset gPolyfont_glyph_actors
            mov word ptr [ecx + 0x28], di
            mov edx, dword ptr [gString_root_actor]
            mov ebp, offset gMatchString_0059af7c
            mov dword ptr [edx + 0x50], ebx
            mov eax, dword ptr [gString_root_actor]
            mov dword ptr [eax + 0x54], ebx
            mov ecx, dword ptr [gString_root_actor]
            mov dword ptr [ecx + 0x58], ebx
    L00463e0d:
            push ebx
            push 1
            call BrActorAllocate
            add esp, 8
            cmp eax, ebx
            mov dword ptr [esi], eax
            jne L00463e28
            push 0x5e
            call FatalError
            add esp, 4
    L00463e28:
            mov edx, dword ptr [esi]
            add esi, 4
            cmp esi, offset gPower_model
            mov word ptr [edx + 0x28], di
            mov eax, dword ptr [esi - 4]
            mov dword ptr [eax + 0x50], ebx
            mov ecx, dword ptr [esi - 4]
            mov dword ptr [ecx + 0x54], ebx
            mov edx, dword ptr [esi - 4]
            mov dword ptr [edx + 0x58], ebx
            mov eax, dword ptr [esi - 4]
            mov dword ptr [eax + 0x14], ebp
            jl L00463e0d
            push offset gMatchString_0059af70
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x20]
            call PathCat
            mov edx, offset gFile_mode_rb
            lea ecx, [esp + 0x1c]
            call DRfopen
            mov edi, eax
            cmp edi, ebx
            je L00463f3f
            mov esi, offset gPoly_font_border_colours+0x4
    L00463e81:
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x10]
            push ecx
            push edx
            lea edx, [esp + 0x20]
            mov ecx, edi
            call GetThreeInts
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [esi - 4], eax
            mov dword ptr [esi], ecx
            lea eax, [esp + 0x14]
            lea ecx, [esp + 0x10]
            push eax
            mov dword ptr [esi + 4], edx
            push ecx
            lea edx, [esp + 0x20]
            mov ecx, edi
            call GetThreeInts
            mov edx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [esi + 8], edx
            mov dword ptr [esi + 0xc], eax
            lea edx, [esp + 0x14]
            lea eax, [esp + 0x10]
            mov dword ptr [esi + 0x10], ecx
            push edx
            push eax
            lea edx, [esp + 0x20]
            mov ecx, edi
            call GetThreeInts
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x14]
            mov dword ptr [esi + 0x14], ecx
            mov dword ptr [esi + 0x18], edx
            lea ecx, [esp + 0x14]
            lea edx, [esp + 0x10]
            push ecx
            push edx
            lea edx, [esp + 0x20]
            mov ecx, edi
            mov dword ptr [esi + 0x1c], eax
            call GetThreeInts
            add esi, 0x30
            mov eax, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x14]
            mov dword ptr [esi - 0x10], eax
            mov dword ptr [esi - 0xc], ecx
            mov dword ptr [esi - 8], edx
            cmp esi, offset gMatchData_007663d4
            jl L00463e81
            push edi
            call fclose
            jmp L00463f49
    L00463f3f:
            push offset gMatchData_0059af54
            call BrFailure
    L00463f49:
            mov ecx, dword ptr [gIcons_pix]
            add esp, 4
            call ConvertCarIcons
            mov edx, 8
            mov ecx, offset gMatchString_0059af48
            push 0xc
            call CreatePolyFont
            mov edx, 8
            mov ecx, offset gMatchString_0059af48
            push 0xd
            call CreatePolyFont
            mov edx, 8
            mov ecx, offset gMatchString_0059af48
            push 0xe
            call CreatePolyFont
            mov edx, 8
            mov ecx, offset gMatchString_0059af48
            push 0xf
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059af38
            push 0x10
            call CreatePolyFont
            mov eax, offset gPoly_fonts+0x1c6f4
    L00463fb1:
            mov dword ptr [eax], 0x1b
            add eax, 0x1c
            cmp eax, offset gPoly_fonts+0x1e2f4
            jl L00463fb1
            push 0x11
            mov edx, 0x10
            mov ecx, offset gMatchString_0059af28
            mov dword ptr [gPoly_fonts+0x1cd4c], 0xb
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059af28
            push 0x12
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059af28
            push 0x13
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059af28
            push 0x14
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059af1c
            push 0x15
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059af1c
            push 0x16
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059af1c
            push 0x17
            call CreatePolyFont
            mov edx, 0x20
            mov ecx, offset gMatchString_0059af1c
            push 0x18
            call CreatePolyFont
            mov edx, 0x10
            mov ecx, offset gMatchString_0059af10
            push 0x19
            call CreatePolyFont
            mov eax, dword ptr [gSize_font_texture_pages]
            mov edx, offset gMatchFloat_0059aef8
            xor ecx, ecx
            mov dword ptr [gInitial_count_font_texture_pages], eax
            call PrintMemoryDump
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10c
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
    }
}
