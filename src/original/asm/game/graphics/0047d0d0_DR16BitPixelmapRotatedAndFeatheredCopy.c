/* Original assembly of DR16BitPixelmapRotatedAndFeatheredCopy. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047d0d0
void C2_NAKED C2_HOOK_FASTCALL DR16BitPixelmapRotatedAndFeatheredCopy(br_matrix23* pMat, br_pixelmap* pDest, tS16 pDest_x, tS16 pDest_y, br_pixelmap* pSrc, tS16 pSrc_x, tS16 pSrc_y, tS16 pSrc_width, tS16 pSrc_height) {
    __asm {
            sub esp, 0x1c
            movsx eax, word ptr [esp + 0x34]
            mov dword ptr [esp], edx
            push ebx
            cdq
            sub eax, edx
            push edi
            mov ebx, eax
            mov edi, ecx
            movsx eax, word ptr [esp + 0x40]
            movsx ecx, word ptr [esp + 0x34]
            mov dword ptr [esp + 0x40], eax
            mov dword ptr [esp + 0x3c], ecx
            fild dword ptr [esp + 0x3c]
            cdq
            fstp dword ptr [esp + 0x10]
            sub eax, edx
            movsx edx, word ptr [esp + 0x38]
            mov dword ptr [esp + 0x3c], edx
            fild dword ptr [esp + 0x3c]
            sar ebx, 1
            mov dword ptr [esp + 0xc], ebx
            fstp dword ptr [esp + 0x1c]
            fild dword ptr [esp + 0x40]
            sar eax, 1
            mov ecx, eax
            mov dword ptr [esp + 0x20], eax
            fmul qword ptr [gMatchDouble_0058a1e8]
            neg ecx
            cmp ecx, eax
            mov dword ptr [esp + 0x3c], ecx
            fstp dword ptr [esp + 0x18]
            fild dword ptr [esp + 0xc]
            _emit 0xd9
        _emit 0x07
            fmul st(0), st(1)
            fchs
            fstp dword ptr [esp + 0xc]
            fmul dword ptr [edi + 8]
            fchs
            fstp dword ptr [esp + 0x14]
            jge L0047d24e
            movsx edx, word ptr [esp + 0x28]
            shl edx, 1
            add ecx, eax
            mov dword ptr [esp + 0x38], edx
            movsx eax, word ptr [esp + 0x2c]
            mov edx, ebx
            push esi
            neg edx
            add ecx, eax
            push ebp
            mov ebp, dword ptr [esp + 0x38]
            mov dword ptr [esp + 0x30], edx
            mov dword ptr [esp + 0x3c], ecx
    L0047d17a:
            mov edx, dword ptr [esp + 0x10]
            mov eax, ecx
            fild dword ptr [esp + 0x44]
            movsx edx, word ptr [edx + 0x28]
            fst dword ptr [esp + 0x48]
            imul eax, edx
            fmul dword ptr [edi + 4]
            fsubr dword ptr [esp + 0x14]
            fadd dword ptr [esp + 0x18]
            fld dword ptr [esp + 0x48]
            fmul dword ptr [edi + 0xc]
            shl eax, 1
            cdq
            fsub dword ptr [esp + 0x1c]
            sub eax, edx
            mov esi, eax
            mov eax, dword ptr [esp + 0x40]
            sar esi, 1
            fadd dword ptr [esp + 0x20]
            add esi, eax
            mov eax, dword ptr [esp + 0x10]
            mov edx, dword ptr [eax + 8]
            fadd dword ptr [esp + 0x24]
            add esi, edx
            mov edx, dword ptr [esp + 0x30]
            cmp edx, ebx
            jge L0047d256
            mov eax, ebx
            sub eax, edx
            mov dword ptr [esp + 0x48], eax
    L0047d1d9:
            fld st(0)
            call _ftol
            movsx ecx, word ptr [ebp + 0x28]
            fld st(1)
            imul eax, ecx
            cdq
            sub eax, edx
            mov ebp, eax
            sar ebp, 1
            add ebp, ebx
            call _ftol
            add ebp, eax
            add esi, 2
            mov dword ptr [esp + 0x34], ebp
            mov ebp, dword ptr [esp + 0x38]
            mov eax, dword ptr [esp + 0x34]
            mov edx, dword ptr [ebp + 8]
            fxch st(1)
            _emit 0xd8
        _emit 0x07
            fxch st(1)
            fsub dword ptr [edi + 8]
            mov cx, word ptr [edx + eax*2]
            lea eax, [edx + eax*2]
            mov eax, dword ptr [esp + 0x48]
            mov word ptr [esi - 2], cx
            dec eax
            mov dword ptr [esp + 0x48], eax
            jne L0047d1d9
            mov ecx, dword ptr [esp + 0x3c]
            fstp st(0)
            fstp st(0)
    L0047d232:
            mov eax, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x28]
            inc eax
            inc ecx
            cmp eax, edx
            mov dword ptr [esp + 0x44], eax
            mov dword ptr [esp + 0x3c], ecx
            jl L0047d17a
            pop ebp
            pop esi
    L0047d24e:
            pop edi
            pop ebx
            add esp, 0x1c
            ret 0x20
    L0047d256:
            fstp st(0)
            fstp st(0)
            jmp L0047d232
            nop
            nop
            nop
            nop
    }
}
