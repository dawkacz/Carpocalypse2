/* Original assembly of FUN_0047c670. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047c670
void C2_NAKED C2_HOOK_FASTCALL FUN_0047c670(br_pixelmap* pDest, br_pixelmap* pSrc, int pWidth, int pHeight, int pArg5, int pDest_y) {
    __asm {
            sub esp, 8
            push ebx
            push ebp
            movsx ebp, word ptr [ecx + 0x28]
            push esi
            mov esi, edx
            mov edx, dword ptr [esp + 0x18]
            push edi
            movsx edi, word ptr [esi + 0x28]
            mov eax, edi
            mov dword ptr [esp + 0x10], ebp
            sub eax, edx
            sub ebp, edx
            cdq
            sub eax, edx
            mov ebx, eax
            mov eax, dword ptr [esp + 0x20]
            imul eax, edi
            cdq
            sub eax, edx
            mov edx, dword ptr [esi + 8]
            sar ebx, 1
            sar eax, 1
            sub eax, ebx
            mov dword ptr [esp + 0x14], ebx
            shl ebp, 1
            lea edi, [edx + eax*2]
            mov eax, dword ptr [esp + 0x28]
            mov edx, dword ptr [esp + 0x20]
            lea eax, [eax + edx*2 - 1]
            mov edx, dword ptr [ecx + 8]
            imul eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x1c]
            add eax, edx
            lea esi, [eax + ecx*2]
            mov eax, dword ptr [esp + 0x10]
            mov ecx, esi
            sub ecx, eax
            mov eax, dword ptr [esp + 0x1c]
            cdq
            sub eax, edx
            mov edx, dword ptr [esp + 0x20]
            sar eax, 1
            test edx, edx
            mov dword ptr [esp + 0x28], eax
            jle L0047c736
            mov dword ptr [esp + 0x1c], edx
    L0047c6ee:
            test eax, eax
            jle L0047c720
    L0047c6f2:
            mov dx, word ptr [edi - 2]
            sub edi, 2
            xor ebx, ebx
            dec esi
            mov bl, dh
            dec ecx
            mov byte ptr [esi], bl
            dec esi
            mov byte ptr [ecx], bl
            dec ecx
            mov byte ptr [esi], bl
            dec esi
            mov byte ptr [ecx], bl
            dec ecx
            mov byte ptr [esi], dl
            dec esi
            mov byte ptr [ecx], dl
            dec ecx
            mov byte ptr [esi], dl
            dec eax
            mov byte ptr [ecx], dl
            jne L0047c6f2
            mov ebx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x28]
    L0047c720:
            mov edx, ebx
            sub esi, ebp
            neg edx
            sub ecx, ebp
            lea edi, [edi + edx*2]
            mov edx, dword ptr [esp + 0x1c]
            dec edx
            mov dword ptr [esp + 0x1c], edx
            jne L0047c6ee
    L0047c736:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 8
            ret 0x10
    }
}
