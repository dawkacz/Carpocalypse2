/* Original assembly of DRPixelmapRectangleMaskedCopy. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047ba80
void C2_NAKED C2_HOOK_FASTCALL DRPixelmapRectangleMaskedCopy(br_pixelmap* pDest, br_int_16 pDest_x, br_int_16 pDest_y, const br_pixelmap* pSource, br_int_16 pSource_x, br_int_16 pSource_y, br_int_16 pWidth, br_int_16 pHeight) {
    __asm {
            sub esp, 8
            movsx eax, word ptr [esp + 0x18]
            push ebx
            push ebp
            push esi
            push edi
            mov edi, dword ptr [esp + 0x20]
            mov si, dx
            mov word ptr [esp + 0x10], si
            movsx ebp, word ptr [edi + 0x28]
            imul eax, ebp
            cdq
            sub eax, edx
            movsx edx, word ptr [esp + 0x24]
            sar eax, 1
            add eax, edx
            mov edx, dword ptr [edi + 8]
            lea edi, [edx + eax*2]
            movsx eax, word ptr [esp + 0x1c]
            movsx edx, word ptr [ecx + 0x28]
            mov dword ptr [esp + 0x20], eax
            imul eax, edx
            cdq
            sub eax, edx
            xor edx, edx
            mov dx, word ptr [ecx + 0x30]
            mov ebx, eax
            movsx eax, si
            shr edx, 1
            sar ebx, 1
            add edx, eax
            mov dword ptr [esp + 0x14], eax
            mov eax, dword ptr [ecx + 8]
            add edx, ebx
            lea esi, [eax + edx*2]
            mov eax, ebp
            movsx edx, word ptr [esp + 0x2c]
            mov dword ptr [esp + 0x24], edx
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x24]
            sar eax, 1
            sub eax, edx
            mov dword ptr [esp + 0x28], eax
            movsx eax, word ptr [ecx + 0x28]
            cdq
            sub eax, edx
            mov edx, eax
            mov eax, dword ptr [esp + 0x24]
            sar edx, 1
            sub edx, eax
            mov eax, dword ptr [esp + 0x1c]
            test ax, ax
            mov dword ptr [esp + 0x24], edx
            jge L0047bb52
            mov edx, dword ptr [esp + 0x30]
            add edx, eax
            test dx, dx
            mov dword ptr [esp + 0x30], edx
            jle L0047bc32
            mov eax, dword ptr [esp + 0x20]
            mov dword ptr [esp + 0x1c], 0
            imul eax, ebp
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x24]
            sar eax, 1
            neg eax
            neg ebx
            lea edi, [edi + eax*2]
            mov eax, dword ptr [esp + 0x1c]
            lea esi, [esi + ebx*2]
    L0047bb52:
            mov bx, word ptr [ecx + 0x36]
            movsx ebp, ax
            mov dword ptr [esp + 0x1c], ebx
            and ebx, 0xffff
            cmp ebp, ebx
            mov dword ptr [esp + 0x24], ebx
            jge L0047bc32
            movsx ebx, word ptr [esp + 0x30]
            add ebx, ebp
            mov ebp, dword ptr [esp + 0x24]
            cmp ebx, ebp
            jle L0047bb88
            mov ebx, dword ptr [esp + 0x1c]
            sub ebx, eax
            mov dword ptr [esp + 0x30], ebx
    L0047bb88:
            cmp word ptr [esp + 0x10], 0
            mov ebp, dword ptr [esp + 0x2c]
            jge L0047bbc4
            add ebp, dword ptr [esp + 0x10]
            test bp, bp
            mov dword ptr [esp + 0x2c], ebp
            jle L0047bc32
            mov ebx, dword ptr [esp + 0x14]
            mov dword ptr [esp + 0x10], 0
            lea eax, [ebx + ebx]
            sub edi, eax
            sub esi, eax
            mov eax, dword ptr [esp + 0x28]
            sub eax, ebx
            sub edx, ebx
            mov dword ptr [esp + 0x28], eax
    L0047bbc4:
            xor ebx, ebx
            mov bx, word ptr [ecx + 0x34]
            movsx ecx, word ptr [esp + 0x10]
            cmp ecx, ebx
            jge L0047bc32
            movsx eax, bp
            lea ebp, [eax + ecx]
            cmp ebp, ebx
            jle L0047bbf5
            mov ebp, dword ptr [esp + 0x2c]
            add eax, ecx
            sub eax, ebx
            sub ebp, eax
            mov dword ptr [esp + 0x2c], ebp
            mov ebp, dword ptr [esp + 0x28]
            add ebp, eax
            add edx, eax
            jmp L0047bbf9
    L0047bbf5:
            mov ebp, dword ptr [esp + 0x28]
    L0047bbf9:
            movsx eax, word ptr [esp + 0x30]
            test eax, eax
            jle L0047bc32
            movsx ecx, word ptr [esp + 0x2c]
            mov dword ptr [esp + 0x24], ecx
            mov ebx, eax
    L0047bc0d:
            test ecx, ecx
            jle L0047bc29
    L0047bc11:
            mov ax, word ptr [edi]
            add edi, 2
            test ax, ax
            je L0047bc1f
            mov word ptr [esi], ax
    L0047bc1f:
            add esi, 2
            dec ecx
            jne L0047bc11
            mov ecx, dword ptr [esp + 0x24]
    L0047bc29:
            dec ebx
            lea esi, [esi + edx*2]
            lea edi, [edi + ebp*2]
            jne L0047bc0d
    L0047bc32:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x18
            nop
            nop
            nop
            nop
    }
}
