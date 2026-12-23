/* Original assembly of DRPixelmapCopyMapBlack. graphics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047d5b0
void C2_NAKED C2_HOOK_FASTCALL DRPixelmapCopyMapBlack(br_pixelmap* pDest, br_pixelmap* pSrc) {
    __asm {
            mov al, byte ptr [ecx + 0x2c]
            sub esp, 0x14
            cmp al, 3
            push ebx
            push ebp
            push esi
            push edi
            mov ebp, edx
            jne L0047d682
            movsx ebx, word ptr [ecx + 0x28]
            movsx edx, word ptr [ebp + 0x28]
            mov esi, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x14], ebx
            xor ebx, ebx
            xor edi, edi
            mov bx, word ptr [ecx + 0x34]
            mov di, word ptr [ebp + 0x34]
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [ebp + 8]
            sub edx, edi
            sub ecx, ebx
            shr edi, 2
            mov dword ptr [esp + 0x20], ecx
            mov ecx, edi
            xor edi, edi
            mov dword ptr [esp + 0x18], edx
            cmp word ptr [ebp + 0x36], di
            mov dword ptr [esp + 0x1c], ecx
            jbe L0047d68c
    L0047d607:
            test ecx, ecx
            jle L0047d667
            mov dword ptr [esp + 0x14], ecx
    L0047d60f:
            mov cl, byte ptr [eax]
            mov dl, byte ptr [eax + 1]
            inc eax
            inc eax
            mov bl, byte ptr [eax]
            inc eax
            mov byte ptr [esp + 0x13], bl
            mov bl, byte ptr [eax]
            inc eax
            test cl, cl
            je L0047d628
            mov byte ptr [esi], cl
            jmp L0047d62b
    L0047d628:
            mov byte ptr [esi], 0xf0
    L0047d62b:
            inc esi
            test dl, dl
            je L0047d634
            mov byte ptr [esi], dl
            jmp L0047d637
    L0047d634:
            mov byte ptr [esi], 0xf0
    L0047d637:
            mov cl, byte ptr [esp + 0x13]
            inc esi
            test cl, cl
            je L0047d644
            mov byte ptr [esi], cl
            jmp L0047d647
    L0047d644:
            mov byte ptr [esi], 0xf0
    L0047d647:
            inc esi
            test bl, bl
            je L0047d650
            mov byte ptr [esi], bl
            jmp L0047d653
    L0047d650:
            mov byte ptr [esi], 0xf0
    L0047d653:
            mov ecx, dword ptr [esp + 0x14]
            inc esi
            dec ecx
            mov dword ptr [esp + 0x14], ecx
            jne L0047d60f
            mov edx, dword ptr [esp + 0x18]
            mov ecx, dword ptr [esp + 0x1c]
    L0047d667:
            mov ebx, dword ptr [esp + 0x20]
            add eax, edx
            add esi, ebx
            xor ebx, ebx
            mov bx, word ptr [ebp + 0x36]
            inc edi
            cmp edi, ebx
            jl L0047d607
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L0047d682:
            push ebp
            push ecx
            call BrPixelmapCopy
            add esp, 8
    L0047d68c:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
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
    }
}
