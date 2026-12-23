/* Original assembly of TransparentPolyFontTextInABox. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00463ad0
void C2_NAKED C2_HOOK_FASTCALL TransparentPolyFontTextInABox(int pFont, const char* pText, int pLeft, int pTop, int pRight, int pBottom, tJustification pJust, undefined4 pUnknown, double pBlend) {
    __asm {
            sub esp, 0x118
            push ebx
            push ebp
            mov ebp, ecx
            mov eax, edx
            mov ecx, dword ptr [esp + 0x128]
            xor ebx, ebx
            push esi
            cmp eax, ebx
            push edi
            mov dword ptr [esp + 0x18], eax
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 0x10], ecx
            je L00463d24
            mov ecx, dword ptr [esp + 0x134]
            mov esi, dword ptr [esp + 0x12c]
            sub ecx, esi
            xor edi, edi
            mov dword ptr [esp + 0x24], ecx
            mov cl, byte ptr [eax]
            xor edx, edx
            mov byte ptr [esp + 0x28], bl
            test cl, cl
            mov dword ptr [esp + 0x20], ebx
            je L00463cca
            jmp L00463b2b
    L00463b27:
            mov eax, dword ptr [esp + 0x18]
    L00463b2b:
            mov al, byte ptr [edi + eax]
            xor esi, esi
            cmp al, 0xd
            mov byte ptr [esp + edx + 0x28], al
            jne L00463b42
            mov byte ptr [esp + edx + 0x28], 0x20
            mov esi, 1
    L00463b42:
            test esi, esi
            mov byte ptr [esp + edx + 0x29], 0
            jne L00463ba7
            cmp al, 0x61
            mov byte ptr [esp + 0x1c], al
            jb L00463b5d
            cmp al, 0x7a
            ja L00463b5d
            add al, 0xe0
            mov byte ptr [esp + 0x1c], al
    L00463b5d:
            lea eax, [ebp + ebp*4]
            lea eax, [eax + eax*4]
            lea eax, [ebp + eax*4]
            lea ecx, [eax + eax*8]
            mov eax, dword ptr [esp + 0x1c]
            and eax, 0xff
            mov ebx, eax
            shl ebx, 3
            shl ecx, 3
            sub ebx, eax
            lea eax, [ecx + ebx*4]
            mov ebx, dword ptr [eax + gPoly_fonts+0x6c]
            test ebx, ebx
            je L00463b93
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L00463b99
    L00463b93:
            mov eax, dword ptr [ecx + gPoly_fonts+0x54]
    L00463b99:
            mov ecx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x20]
            add ecx, eax
            mov dword ptr [esp + 0x14], ecx
    L00463ba7:
            mov ecx, dword ptr [esp + 0x24]
            mov eax, dword ptr [esp + 0x14]
            cmp eax, ecx
            jg L00463bbe
            test esi, esi
            jne L00463bbe
            inc edx
            inc edi
            jmp L00463cb5
    L00463bbe:
            cmp edi, ebx
            mov eax, edi
            jle L00463bd5
    L00463bc4:
            mov esi, dword ptr [esp + 0x18]
            cmp byte ptr [eax + esi], 0x20
            je L00463bd9
            dec eax
            cmp eax, ebx
            jg L00463bc4
            jmp L00463bd9
    L00463bd5:
            mov esi, dword ptr [esp + 0x18]
    L00463bd9:
            cmp eax, ebx
            jne L00463bdf
            mov eax, edi
    L00463bdf:
            mov dl, byte ptr [eax + esi]
            mov ecx, eax
            sub ecx, ebx
            cmp dl, 0x20
            mov edi, eax
            mov byte ptr [esp + ecx + 0x29], 0
            jne L00463bf5
            lea edi, [eax + 1]
    L00463bf5:
            mov eax, dword ptr [esp + 0x13c]
            mov edx, dword ptr [esp + 0x148]
            cmp eax, 2
            mov byte ptr [esp + ecx + 0x28], 0
            push edx
            jne L00463c3e
            mov eax, dword ptr [esp + 0x148]
            mov ecx, dword ptr [gRender_poly_text]
            mov edx, dword ptr [esp + 0x14]
            push eax
            mov eax, dword ptr [esp + 0x13c]
            push ecx
            mov ecx, dword ptr [esp + 0x138]
            push 2
            push ebp
            add eax, ecx
            push edx
            cdq
            sub eax, edx
            mov edx, eax
            sar edx, 1
            jmp L00463c5b
    L00463c3e:
            mov ecx, dword ptr [esp + 0x148]
            mov edx, dword ptr [gRender_poly_text]
            push ecx
            push edx
            mov edx, dword ptr [esp + 0x138]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ebp
            push eax
    L00463c5b:
            lea ecx, [esp + 0x40]
            call TransparentPolyFontText
    L00463c64:
            mov al, byte ptr [edi + esi]
            cmp al, 0xd
            je L00463c6f
            cmp al, 0x20
            jne L00463c72
    L00463c6f:
            inc edi
            jmp L00463c64
    L00463c72:
            lea eax, [ebp + ebp*4]
            lea ecx, [eax + eax*4]
            lea eax, [ebp + ecx*4]
            lea esi, [eax + eax*8]
            shl esi, 3
            mov eax, dword ptr [esi + gPoly_fonts+0x60]
            test eax, eax
            jne L00463c92
            call LoadInterfaceFonts
    L00463c92:
            mov eax, dword ptr [esi + gPoly_fonts+0x50]
            mov ecx, dword ptr [esp + 0x10]
            shl eax, 1
            cdq
            sub eax, edx
            mov ebx, edi
            sar eax, 1
            add ecx, eax
            xor edx, edx
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x20], ebx
            mov dword ptr [esp + 0x14], edx
    L00463cb5:
            mov eax, dword ptr [esp + 0x18]
            cmp byte ptr [edi + eax], 0
            jne L00463b27
            mov esi, dword ptr [esp + 0x12c]
    L00463cca:
            test edx, edx
            je L00463d24
            mov eax, dword ptr [esp + 0x13c]
            mov ecx, dword ptr [esp + 0x148]
            mov edx, dword ptr [esp + 0x144]
            cmp eax, 2
            push ecx
            push edx
            jne L00463d0b
            mov eax, dword ptr [gRender_poly_text]
            mov edx, dword ptr [esp + 0x13c]
            push eax
            mov ecx, dword ptr [esp + 0x1c]
            lea eax, [edx + esi]
            push 2
            cdq
            sub eax, edx
            push ebp
            mov edx, eax
            push ecx
            sar edx, 1
            jmp L00463d1b
    L00463d0b:
            mov ecx, dword ptr [gRender_poly_text]
            mov edx, dword ptr [esp + 0x18]
            push ecx
            push eax
            push ebp
            push edx
            mov edx, esi
    L00463d1b:
            lea ecx, [esp + 0x40]
            call TransparentPolyFontText
    L00463d24:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x118
            ret 0x20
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
