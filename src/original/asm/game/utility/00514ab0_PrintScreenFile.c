/* Original assembly of PrintScreenFile. utility.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00514ab0
void C2_NAKED C2_HOOK_FASTCALL PrintScreenFile(FILE* pF) {
    __asm {
            mov eax, dword ptr [gBack_screen]
            push ebx
            xor ebx, ebx
            push ebp
            mov bx, word ptr [eax + 0x36]
            push esi
            movsx eax, word ptr [eax + 0x28]
            push edi
            mov esi, ecx
            mov dl, 0x42
            imul ebx, eax
            call WriteU8L
            mov dl, 0x4d
            mov ecx, esi
            call WriteU8L
            lea edx, [ebx + 0x436]
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU16L
            xor edx, edx
            mov ecx, esi
            call WriteU16L
            mov edx, 0x436
            mov ecx, esi
            call WriteU32L
            mov edx, 0x28
            mov ecx, esi
            call WriteU32L
            mov ecx, dword ptr [gBack_screen]
            movsx edx, word ptr [ecx + 0x28]
            mov ecx, esi
            call WriteU32L
            mov eax, dword ptr [gBack_screen]
            xor edx, edx
            mov ecx, esi
            mov dx, word ptr [eax + 0x36]
            call WriteU32L
            mov edx, 1
            mov ecx, esi
            call WriteU16L
            mov edx, 8
            mov ecx, esi
            call WriteU16L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            xor edx, edx
            mov ecx, esi
            call WriteU32L
            mov edx, 0x100
            mov ecx, esi
            call WriteU32L
            xor edi, edi
    L00514b85:
            mov ecx, dword ptr [gCurrent_palette]
            mov edx, dword ptr [ecx + 8]
            mov ecx, esi
            mov dl, byte ptr [edx + edi]
            call WriteU8L
            mov eax, dword ptr [gCurrent_palette]
            mov ecx, dword ptr [eax + 8]
            mov dl, byte ptr [ecx + edi + 1]
            mov ecx, esi
            call WriteU8L
            mov edx, dword ptr [gCurrent_palette]
            mov ecx, esi
            mov eax, dword ptr [edx + 8]
            mov dl, byte ptr [eax + edi + 2]
            call WriteU8L
            xor dl, dl
            mov ecx, esi
            call WriteU8L
            add edi, 4
            cmp edi, 0x400
            jl L00514b85
            mov eax, dword ptr [gBack_screen]
            xor ebp, ebp
            movsx ecx, word ptr [eax + 0x28]
            mov edi, dword ptr [eax + 8]
            add edi, ebx
            sub edi, ecx
            cmp word ptr [eax + 0x36], bp
            jbe L00514c1f
    L00514beb:
            xor ebx, ebx
            test ecx, ecx
            jle L00514c09
    L00514bf1:
            mov dl, byte ptr [edi]
            mov ecx, esi
            inc edi
            call WriteU8L
            mov eax, dword ptr [gBack_screen]
            inc ebx
            movsx ecx, word ptr [eax + 0x28]
            cmp ebx, ecx
            jl L00514bf1
    L00514c09:
            movsx ecx, word ptr [eax + 0x28]
            mov edx, ecx
            neg edx
            inc ebp
            lea edi, [edi + edx*2]
            xor edx, edx
            mov dx, word ptr [eax + 0x36]
            cmp ebp, edx
            jl L00514beb
    L00514c1f:
            xor edx, edx
            mov ecx, esi
            call WriteU16L
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            nop
            nop
            nop
    }
}
