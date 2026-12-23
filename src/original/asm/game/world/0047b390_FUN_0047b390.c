/* Original assembly of FUN_0047b390. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047b390
void C2_NAKED C2_HOOK_FASTCALL FUN_0047b390(br_device_pixelmap* pPixelmap, int pWidth, int pHeight, int pMask) {
    __asm {
            movsx eax, word ptr [ecx + 0x28]
            push ebx
            mov ebx, edx
            cdq
            push esi
            mov esi, dword ptr [ecx + 8]
            mov ecx, dword ptr [esp + 0xc]
            sub eax, edx
            sar eax, 1
            test ecx, ecx
            jle L0047b3d4
            mov edx, dword ptr [esp + 0x10]
            push edi
            push ebp
            mov ebp, ecx
    L0047b3b0:
            test ebx, ebx
            jle L0047b3cc
            mov edi, ebx
    L0047b3b6:
            mov cx, word ptr [esi]
            add esi, 2
            test cx, cx
            je L0047b3c6
            or ecx, edx
            mov word ptr [esi], cx
    L0047b3c6:
            add esi, 2
            dec edi
            jne L0047b3b6
    L0047b3cc:
            dec ebp
            lea esi, [esi + eax*2]
            jne L0047b3b0
            pop ebp
            pop edi
    L0047b3d4:
            pop esi
            pop ebx
            ret 8
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
