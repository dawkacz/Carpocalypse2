/* Original assembly of FUN_0047d700. graphics2.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047d700
void C2_NAKED C2_HOOK_FASTCALL FUN_0047d700(br_pixelmap* pDest, const br_pixelmap* pSource, unsigned int pArg3, unsigned int pDest_y, unsigned int pWidth, unsigned int pHeight) {
    __asm {
            sub esp, 0xc
            mov eax, dword ptr [esp + 0x1c]
            push ebp
            push esi
            xor ebp, ebp
            mov esi, edx
            and eax, 0xffff
            mov dword ptr [esp + 8], esi
            mov dword ptr [esp + 0xc], ecx
            mov dword ptr [esp + 0x10], eax
            jle L0047d7a6
            mov edx, dword ptr [esp + 0x1c]
            push edi
            push ebx
            mov ebx, dword ptr [esp + 0x28]
            and ebx, 0xffff
            and edx, 0xffff
            mov dword ptr [esp + 0x2c], edx
            jmp L0047d748
    L0047d740:
            mov esi, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
    L0047d748:
            movsx edi, word ptr [esi + 0x28]
            mov eax, ebp
            imul eax, edi
            mov edi, dword ptr [esi + 8]
            movsx esi, word ptr [ecx + 0x28]
            add eax, edi
            mov edi, edx
            imul edi, esi
            add edi, dword ptr [ecx + 8]
            test ebx, ebx
            jle L0047d780
            mov ecx, offset gMatchData_0068b920
            mov esi, ebx
            sub eax, ecx
    L0047d76f:
            mov dx, word ptr [eax + ecx]
            mov word ptr [ecx], dx
            add ecx, 2
            dec esi
            jne L0047d76f
            mov edx, dword ptr [esp + 0x2c]
    L0047d780:
            lea ecx, [ebx + ebx]
            mov esi, offset gMatchData_0068b920
            mov eax, ecx
            shr ecx, 2
            rep movsd
            mov ecx, eax
            mov eax, dword ptr [esp + 0x18]
            and ecx, 3
            inc ebp
            inc edx
            cmp ebp, eax
            rep movsb
            mov dword ptr [esp + 0x2c], edx
            jl L0047d740
            pop ebx
            pop edi
    L0047d7a6:
            pop esi
            pop ebp
            add esp, 0xc
            ret 0x10
            nop
            nop
    }
}
