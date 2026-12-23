/* Original assembly of DRPixelmapRotatedAndFeatheredCopy. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047cd40
void C2_NAKED C2_HOOK_FASTCALL DRPixelmapRotatedAndFeatheredCopy(br_matrix23* pMat, br_pixelmap* pDest, tS16 pDest_x, tS16 pDest_y, br_pixelmap* pSrc, tS16 pSrc_x, tS16 pSrc_y, tS16 pSrc_width, tS16 pSrc_height, int pTrans) {
    __asm {
            sub esp, 0x3c
            mov al, byte ptr [edx + 0x2c]
            push ebx
            push ebp
            mov ebp, ecx
            push esi
            cmp al, 3
            push edi
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x28], ebp
            jne L0047d087
            movsx esi, word ptr [esp + 0x64]
            movsx edi, word ptr [esp + 0x68]
            mov eax, esi
            mov dword ptr [esp + 0x2c], edi
            cdq
            sub eax, edx
            mov ecx, eax
            mov eax, edi
            cdq
            sub eax, edx
            mov ebx, eax
            mov eax, 0x2aaaaaab
            imul esi
            sar edx, 2
            mov eax, edx
            shr eax, 0x1f
            sar ecx, 1
            add edx, eax
            mov eax, ecx
            sub eax, edx
            mov dword ptr [esp + 0x64], ecx
            mov dword ptr [esp + 0x14], eax
            mov eax, 0x2aaaaaab
            imul esi
            sar edx, 1
            mov eax, edx
            lea esi, [esi + esi*2]
            shr eax, 0x1f
            add edx, eax
            mov eax, ecx
            sub eax, edx
            mov dword ptr [esp + 0x1c], eax
            mov eax, 0x2aaaaaab
            imul esi
            sar edx, 2
            mov eax, edx
            shr eax, 0x1f
            add edx, eax
            mov eax, 0x2aaaaaab
            sub ecx, edx
            imul edi
            sar edx, 2
            mov dword ptr [esp + 0x24], ecx
            mov ecx, edx
            sar ebx, 1
            shr ecx, 0x1f
            add edx, ecx
            mov eax, ebx
            sub eax, edx
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x18], eax
            mov eax, 0x2aaaaaab
            imul edi
            sar edx, 1
            mov eax, edx
            lea edi, [edi + edi*2]
            shr eax, 0x1f
            add edx, eax
            mov eax, ebx
            sub eax, edx
            mov dword ptr [esp + 0x20], eax
            mov eax, 0x2aaaaaab
            imul edi
            sar edx, 2
            mov ecx, edx
            mov eax, ebx
            shr ecx, 0x1f
            add edx, ecx
            sub eax, edx
            movsx edx, word ptr [esp + 0x5c]
            mov dword ptr [esp + 0x68], edx
            mov dword ptr [esp + 0x48], eax
            fild dword ptr [esp + 0x68]
            movsx eax, word ptr [esp + 0x60]
            fstp dword ptr [esp + 0x40]
            mov dword ptr [esp + 0x68], eax
            fild dword ptr [esp + 0x68]
            fstp dword ptr [esp + 0x44]
            fild dword ptr [esp + 0x2c]
            fmul qword ptr [gMatchDouble_0058a1e8]
            fstp dword ptr [esp + 0x3c]
            fild dword ptr [esp + 0x64]
            _emit 0xd9
        _emit 0x45
        _emit 0x00
            mov ecx, ebx
            fmul st(0), st(1)
            neg ecx
            cmp ecx, ebx
            mov dword ptr [esp + 0x68], ecx
            fchs
            fstp dword ptr [esp + 0x38]
            fmul dword ptr [ebp + 8]
            fchs
            fstp dword ptr [esp + 0x34]
            jge L0047d0b6
            movsx eax, word ptr [esp + 0x54]
            mov edx, dword ptr [esp + 0x64]
            lea edi, [ebx + ecx]
            neg edx
            add edi, eax
            mov dword ptr [esp + 0x2c], edx
            mov dword ptr [esp + 0x5c], edi
            jmp L0047ce96
    L0047ce8e:
            mov edi, dword ptr [esp + 0x5c]
            mov edx, dword ptr [esp + 0x2c]
    L0047ce96:
            mov esi, dword ptr [esp + 0x30]
            mov dword ptr [esp + 0x60], edx
            fild dword ptr [esp + 0x68]
            movsx eax, word ptr [esi + 0x28]
            fld st(0)
            fmul dword ptr [ebp + 0xc]
            imul edi, eax
            fxch st(1)
            fmul dword ptr [ebp + 4]
            fxch st(1)
            fsub dword ptr [esp + 0x34]
            fxch st(1)
            fsubr dword ptr [esp + 0x38]
            fxch st(1)
            fadd dword ptr [esp + 0x3c]
            fxch st(1)
            fadd dword ptr [esp + 0x40]
            fxch st(1)
            fadd dword ptr [esp + 0x44]
            movsx eax, word ptr [esp + 0x50]
            add edi, eax
            mov eax, dword ptr [esi + 8]
            add edi, eax
            mov eax, dword ptr [esp + 0x64]
            cmp edx, eax
            jge L0047d0c0
            jmp L0047ceef
    L0047ceeb:
            mov ebp, dword ptr [esp + 0x28]
    L0047ceef:
            fld st(0)
            call _ftol
            mov ebx, dword ptr [esp + 0x58]
            mov esi, eax
            mov eax, dword ptr [esp + 0x64]
            movsx ecx, word ptr [ebx + 0x28]
            fld st(1)
            imul esi, ecx
            add esi, eax
            call _ftol
            mov ecx, dword ptr [ebx + 8]
            add esi, eax
            mov eax, dword ptr [esp + 0x6c]
            add esi, ecx
            fxch st(1)
            _emit 0xd8
        _emit 0x45
        _emit 0x00
            fxch st(1)
            fsub dword ptr [ebp + 8]
            test eax, eax
            je L0047cf46
            mov eax, dword ptr [gPalette_0074a600]
            xor edx, edx
            mov dl, byte ptr [esi]
            mov ecx, dword ptr [eax + 8]
            shl edx, 8
            add edx, ecx
            xor ecx, ecx
            mov cl, byte ptr [edi]
            mov dl, byte ptr [edx + ecx]
            jmp L0047d03f
    L0047cf46:
            mov bl, byte ptr [esi]
            mov esi, dword ptr [esp + 0x60]
            mov edx, ebx
            xor eax, eax
            mov al, byte ptr [edi]
            and edx, 0xff
            mov ecx, edx
            mov ebp, eax
            and eax, 1
            and ecx, 1
            sub ecx, eax
            mov eax, edx
            add ecx, esi
            mov esi, ebp
            shr esi, 1
            shr eax, 1
            and esi, 1
            and eax, 1
            sub eax, esi
            mov esi, dword ptr [esp + 0x68]
            add eax, esi
            mov esi, dword ptr [esp + 0x64]
            neg esi
            cmp ecx, esi
            jl L0047d041
            cmp ecx, dword ptr [esp + 0x64]
            jg L0047d041
            mov esi, dword ptr [esp + 0x10]
            neg esi
            cmp eax, esi
            jl L0047d041
            cmp eax, dword ptr [esp + 0x10]
            jg L0047d041
            mov esi, dword ptr [esp + 0x14]
            neg esi
            cmp ecx, esi
            jl L0047d02f
            cmp ecx, dword ptr [esp + 0x14]
            jg L0047d02f
            mov esi, dword ptr [esp + 0x18]
            neg esi
            cmp eax, esi
            jl L0047d02f
            cmp eax, dword ptr [esp + 0x18]
            jg L0047d02f
            mov esi, dword ptr [esp + 0x1c]
            neg esi
            cmp ecx, esi
            jl L0047d025
            cmp ecx, dword ptr [esp + 0x1c]
            jg L0047d025
            mov esi, dword ptr [esp + 0x20]
            neg esi
            cmp eax, esi
            jl L0047d025
            cmp eax, dword ptr [esp + 0x20]
            jg L0047d025
            mov esi, dword ptr [esp + 0x24]
            neg esi
            cmp ecx, esi
            jl L0047d010
            cmp ecx, dword ptr [esp + 0x24]
            jg L0047d010
            mov ecx, dword ptr [esp + 0x48]
            mov esi, ecx
            neg esi
            cmp eax, esi
            jl L0047d010
            cmp eax, ecx
            jg L0047d010
            mov byte ptr [edi], bl
            jmp L0047d041
    L0047d010:
            mov ecx, dword ptr [gPalette_0074a5fc]
            shl edx, 8
            mov eax, dword ptr [ecx + 8]
            add eax, edx
            mov cl, byte ptr [eax + ebp]
            mov byte ptr [edi], cl
            jmp L0047d041
    L0047d025:
            mov eax, dword ptr [gPalette_0074a600]
            shl edx, 8
            jmp L0047d037
    L0047d02f:
            mov eax, dword ptr [gPalette_0074a604]
            shl edx, 8
    L0047d037:
            mov ecx, dword ptr [eax + 8]
            add ecx, edx
            mov dl, byte ptr [ecx + ebp]
    L0047d03f:
            mov byte ptr [edi], dl
    L0047d041:
            mov eax, dword ptr [esp + 0x60]
            mov ecx, dword ptr [esp + 0x64]
            inc eax
            inc edi
            cmp eax, ecx
            mov dword ptr [esp + 0x60], eax
            jl L0047ceeb
            mov ecx, dword ptr [esp + 0x68]
            mov ebx, dword ptr [esp + 0x10]
            mov ebp, dword ptr [esp + 0x28]
            fstp st(0)
            fstp st(0)
    L0047d067:
            mov edx, dword ptr [esp + 0x5c]
            inc ecx
            inc edx
            cmp ecx, ebx
            mov dword ptr [esp + 0x68], ecx
            mov dword ptr [esp + 0x5c], edx
            jl L0047ce8e
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 0x20
    L0047d087:
            mov eax, dword ptr [esp + 0x6c]
            mov ecx, dword ptr [esp + 0x68]
            push eax
            mov eax, dword ptr [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x68]
            push eax
            mov eax, dword ptr [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x68]
            push eax
            mov eax, dword ptr [esp + 0x68]
            push ecx
            mov ecx, dword ptr [esp + 0x68]
            push eax
            push ecx
            mov ecx, ebp
            call DR16BitPixelmapRotatedAndFeatheredCopy
    L0047d0b6:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x3c
            ret 0x20
    L0047d0c0:
            fstp st(0)
            fstp st(0)
            jmp L0047d067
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
