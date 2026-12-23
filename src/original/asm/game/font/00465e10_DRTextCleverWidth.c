/* Original assembly of DRTextCleverWidth. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00465e10
int C2_NAKED C2_HOOK_FASTCALL DRTextCleverWidth(const tDR_font* pFont, const char* pText) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [ecx + 0x1c]
            push ebx
            push esi
            push edi
            mov esi, dword ptr [eax*4 + gDRFont_to_polyfont_mapping]
            mov edi, edx
            or ecx, 0xffffffff
            xor eax, eax
            repne scasb
            not ecx
            dec ecx
            xor ebx, ebx
            test ecx, ecx
            mov dword ptr [esp + 0xc], 0
            mov dword ptr [esp + 0x14], edx
            jle L00465ef6
            push ebp
    L00465e43:
            mov dl, byte ptr [edx]
            test dl, dl
            jge L00465e6b
            movsx eax, dl
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea eax, [eax + edx*4]
            mov edx, offset gFonts+0x1c
            shl eax, 5
            sub edx, eax
            mov eax, dword ptr [edx]
            mov esi, dword ptr [eax*4 + gDRFont_to_polyfont_mapping]
            jmp L00465ee3
    L00465e6b:
            lea eax, [ecx - 1]
            cmp ebx, eax
            jge L00465e87
            lea eax, [esi + esi*4]
            lea eax, [eax + eax*4]
            lea eax, [esi + eax*4]
            lea eax, [eax + eax*8]
            mov edi, dword ptr [eax*8 + gPoly_fonts+0x48]
            jmp L00465e89
    L00465e87:
            xor edi, edi
    L00465e89:
            mov al, dl
            cmp al, 0x61
            mov byte ptr [esp + 0x14], al
            jb L00465e9d
            cmp al, 0x7a
            ja L00465e9d
            add al, 0xe0
            mov byte ptr [esp + 0x14], al
    L00465e9d:
            lea eax, [esi + esi*4]
            lea edx, [eax + eax*4]
            lea eax, [esi + edx*4]
            lea edx, [eax + eax*8]
            mov eax, dword ptr [esp + 0x14]
            and eax, 0xff
            mov ebp, eax
            shl ebp, 3
            shl edx, 3
            sub ebp, eax
            lea eax, [edx + ebp*4]
            mov ebp, dword ptr [eax + gPoly_fonts+0x6c]
            test ebp, ebp
            je L00465ed1
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L00465ed7
    L00465ed1:
            mov eax, dword ptr [edx + gPoly_fonts+0x54]
    L00465ed7:
            mov edx, dword ptr [esp + 0x10]
            add eax, edi
            add edx, eax
            mov dword ptr [esp + 0x10], edx
    L00465ee3:
            mov edx, dword ptr [esp + 0x18]
            inc ebx
            inc edx
            cmp ebx, ecx
            mov dword ptr [esp + 0x18], edx
            jl L00465e43
            pop ebp
    L00465ef6:
            mov eax, dword ptr [esp + 0xc]
            pop edi
            pop esi
            pop ebx
            add esp, 0xc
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
