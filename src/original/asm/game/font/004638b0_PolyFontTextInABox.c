/* Original assembly of PolyFontTextInABox. font.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004638b0
void C2_NAKED C2_HOOK_FASTCALL PolyFontTextInABox(int pFont, const char* pText, int pLeft, int pTop, int pRight, int pBottom, tJustification pJust, int pRender) {
    __asm {
            sub esp, 0x11c
            mov eax, dword ptr [esp + 0x124]
            push ebx
            mov ebx, ecx
            mov dword ptr [esp + 4], eax
            push ebp
            push esi
            lea eax, [ebx + ebx*4]
            push edi
            xor edi, edi
            mov ebp, edx
            lea ecx, [eax + eax*4]
            mov dword ptr [esp + 0x18], ebx
            mov dword ptr [esp + 0x14], edi
            lea eax, [ebx + ecx*4]
            lea eax, [eax + eax*8]
            shl eax, 3
            mov dword ptr [esp + 0x20], eax
            cmp dword ptr [eax + gPoly_fonts+0x60], edi
            jne L004638f3
            call LoadInterfaceFonts
    L004638f3:
            mov eax, dword ptr [esp + 0x138]
            mov edx, dword ptr [esp + 0x130]
            sub eax, edx
            xor esi, esi
            mov dword ptr [esp + 0x28], eax
            mov al, byte ptr [ebp]
            xor ecx, ecx
            mov byte ptr [esp + 0x2c], 0
            test al, al
            je L00463a7e
    L0046391b:
            mov al, byte ptr [esi + ebp]
            xor edx, edx
            cmp al, 0xd
            mov byte ptr [esp + ecx + 0x2c], al
            jne L00463932
            mov byte ptr [esp + ecx + 0x2c], 0x20
            mov edx, 1
    L00463932:
            test edx, edx
            mov byte ptr [esp + ecx + 0x2d], 0
            jne L00463987
            cmp al, 0x61
            mov byte ptr [esp + 0x1c], al
            jb L0046394d
            cmp al, 0x7a
            ja L0046394d
            add al, 0xe0
            mov byte ptr [esp + 0x1c], al
    L0046394d:
            mov eax, dword ptr [esp + 0x1c]
            and eax, 0xff
            mov ebx, eax
            shl ebx, 3
            sub ebx, eax
            mov dword ptr [esp + 0x24], ebx
            mov ebx, dword ptr [esp + 0x20]
            mov eax, dword ptr [esp + 0x24]
            lea eax, [ebx + eax*4]
            cmp dword ptr [eax + gPoly_fonts+0x6c], 0
            je L0046397d
            mov eax, dword ptr [eax + gPoly_fonts+0x74]
            jmp L00463983
    L0046397d:
            mov eax, dword ptr [ebx + gPoly_fonts+0x54]
    L00463983:
            add dword ptr [esp + 0x14], eax
    L00463987:
            mov eax, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x28]
            cmp eax, ebx
            jg L004639a2
            test edx, edx
            jne L004639a2
            mov ebx, dword ptr [esp + 0x18]
            inc ecx
            inc esi
            jmp L00463a6d
    L004639a2:
            cmp esi, edi
            mov eax, esi
            jle L004639b3
    L004639a8:
            cmp byte ptr [eax + ebp], 0x20
            je L004639b3
            dec eax
            cmp eax, edi
            jg L004639a8
    L004639b3:
            cmp eax, edi
            jne L004639b9
            mov eax, esi
    L004639b9:
            mov dl, byte ptr [eax + ebp]
            mov ecx, eax
            sub ecx, edi
            cmp dl, 0x20
            mov esi, eax
            mov byte ptr [esp + ecx + 0x2d], 0
            jne L004639cf
            lea esi, [eax + 1]
    L004639cf:
            mov eax, dword ptr [esp + 0x140]
            mov byte ptr [esp + ecx + 0x2c], 0
            cmp eax, 2
            jne L00463a0b
            mov ecx, dword ptr [gRender_poly_text]
            mov ebx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x10]
            push ecx
            mov ecx, dword ptr [esp + 0x134]
            push eax
            mov eax, dword ptr [esp + 0x140]
            push ebx
            add eax, ecx
            push edx
            cdq
            sub eax, edx
            mov edx, eax
            sar edx, 1
            jmp L00463a24
    L00463a0b:
            mov edx, dword ptr [gRender_poly_text]
            mov ebx, dword ptr [esp + 0x18]
            push edx
            mov edx, dword ptr [esp + 0x134]
            push eax
            mov eax, dword ptr [esp + 0x18]
            push ebx
            push eax
    L00463a24:
            lea ecx, [esp + 0x3c]
            call PolyFontText
    L00463a2d:
            mov al, byte ptr [esi + ebp]
            cmp al, 0xd
            je L00463a38
            cmp al, 0x20
            jne L00463a3b
    L00463a38:
            inc esi
            jmp L00463a2d
    L00463a3b:
            mov edi, dword ptr [esp + 0x20]
            mov eax, dword ptr [edi + gPoly_fonts+0x60]
            test eax, eax
            jne L00463a4e
            call LoadInterfaceFonts
    L00463a4e:
            mov eax, dword ptr [edi + gPoly_fonts+0x50]
            mov ecx, dword ptr [esp + 0x10]
            shl eax, 1
            cdq
            sub eax, edx
            mov edi, esi
            sar eax, 1
            add ecx, eax
            mov dword ptr [esp + 0x10], ecx
            xor ecx, ecx
            mov dword ptr [esp + 0x14], ecx
    L00463a6d:
            cmp byte ptr [esi + ebp], 0
            jne L0046391b
            mov edx, dword ptr [esp + 0x130]
    L00463a7e:
            test ecx, ecx
            je L00463ac0
            mov eax, dword ptr [esp + 0x140]
            mov ecx, dword ptr [gRender_poly_text]
            cmp eax, 2
            push ecx
            jne L00463ab0
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x13c]
            push 2
            push ebx
            push eax
            lea eax, [ecx + edx]
            cdq
            sub eax, edx
            mov edx, eax
            sar edx, 1
            jmp L00463ab7
    L00463ab0:
            push eax
            mov eax, dword ptr [esp + 0x18]
            push ebx
            push eax
    L00463ab7:
            lea ecx, [esp + 0x3c]
            call PolyFontText
    L00463ac0:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x11c
            ret 0x18
            nop
            nop
            nop
    }
}
