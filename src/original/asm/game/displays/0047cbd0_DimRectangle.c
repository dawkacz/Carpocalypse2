/* Original assembly of DimRectangle. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0047cbd0
void C2_NAKED C2_HOOK_CDECL DimRectangle(br_pixelmap* pPixelmap, int pLeft, int pTop, int pRight, int pBottom, int pKnock_out_corners) {
    __asm {
            mov eax, dword ptr [gDevious_2d]
            push ebx
            push ebp
            push esi
            test eax, eax
            push edi
            je L0047cc03
            mov eax, dword ptr [esp + 0x28]
            mov ecx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x20]
            push eax
            mov eax, dword ptr [esp + 0x20]
            push ecx
            mov ecx, dword ptr [esp + 0x1c]
            push edx
            mov edx, dword ptr [esp + 0x24]
            push eax
            call DeviouslyDimRectangle
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0047cc03:
            mov edx, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x1c]
            mov eax, ebp
            mov ebx, dword ptr [gDepth_shade_table]
            movsx ecx, word ptr [edx + 0x28]
            imul eax, ecx
            mov esi, dword ptr [edx + 8]
            mov edx, dword ptr [esp + 0x20]
            add eax, esi
            mov esi, dword ptr [esp + 0x18]
            mov edi, esi
            add eax, esi
            sub edi, edx
            sub edx, esi
            add edi, ecx
            mov esi, dword ptr [esp + 0x28]
            movsx ecx, word ptr [ebx + 0x28]
            imul ecx, dword ptr [gMatchData_0079ec14]
            add ecx, dword ptr [ebx + 8]
            test esi, esi
            je L0047ccab
            inc eax
            lea esi, [edx + eax - 2]
            cmp eax, esi
            jae L0047cc5f
    L0047cc50:
            xor ebx, ebx
            mov bl, byte ptr [eax]
            inc eax
            cmp eax, esi
            mov bl, byte ptr [ebx + ecx]
            mov byte ptr [eax - 1], bl
            jb L0047cc50
    L0047cc5f:
            mov esi, dword ptr [esp + 0x24]
            lea ebx, [ebp + 1]
            dec esi
            lea eax, [eax + edi + 1]
            cmp ebx, esi
            jge L0047cc8e
            sub esi, ebx
            mov ebp, esi
    L0047cc73:
            lea esi, [edx + eax]
            cmp eax, esi
            jae L0047cc89
    L0047cc7a:
            xor ebx, ebx
            mov bl, byte ptr [eax]
            inc eax
            cmp eax, esi
            mov bl, byte ptr [ebx + ecx]
            mov byte ptr [eax - 1], bl
            jb L0047cc7a
    L0047cc89:
            add eax, edi
            dec ebp
            jne L0047cc73
    L0047cc8e:
            inc eax
            lea esi, [edx + eax - 2]
            cmp eax, esi
            jae L0047ccd2
    L0047cc97:
            xor edx, edx
            mov dl, byte ptr [eax]
            inc eax
            cmp eax, esi
            mov dl, byte ptr [edx + ecx]
            mov byte ptr [eax - 1], dl
            jb L0047cc97
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L0047ccab:
            mov esi, dword ptr [esp + 0x24]
            cmp ebp, esi
            jge L0047ccd2
            sub esi, ebp
            mov ebp, esi
    L0047ccb7:
            lea esi, [edx + eax]
            cmp eax, esi
            jae L0047cccd
    L0047ccbe:
            xor ebx, ebx
            mov bl, byte ptr [eax]
            inc eax
            cmp eax, esi
            mov bl, byte ptr [ebx + ecx]
            mov byte ptr [eax - 1], bl
            jb L0047ccbe
    L0047cccd:
            add eax, edi
            dec ebp
            jne L0047ccb7
    L0047ccd2:
            pop edi
            pop esi
            pop ebp
            pop ebx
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
    }
}
