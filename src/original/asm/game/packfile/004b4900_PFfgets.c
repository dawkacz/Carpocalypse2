/* Original assembly of PFfgets. packfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b4900
C2_NAKED char* C2_HOOK_FASTCALL PFfgets(char* buffer, br_size_t size, FILE* pFile) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            cmp esi, 0x33
            push edi
            jb L004b491f
            push esi
            push edx
            push ecx
            call fgets
            add esp, 0xc
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L004b491f:
            shl esi, 4
            lea eax, [edx - 1]
            xor ebp, ebp
            test eax, eax
            mov ebx, ecx
            lea edi, [esi + gTwatVfsFiles]
            jle L004b4986
    L004b4933:
            mov esi, dword ptr [edi + 4]
            movsx edx, byte ptr [esi]
            inc esi
            cmp edx, -1
            mov dword ptr [edi + 4], esi
            je L004b4973
            mov byte ptr [ebx], dl
            inc ebx
            cmp dl, 0xa
            je L004b4986
            mov edx, dword ptr [edi + 4]
            mov esi, dword ptr [edi + 8]
            cmp edx, esi
            sbb edx, edx
            inc edx
            mov dword ptr [esp + 0x14], edx
            jne L004b4986
            inc ebp
            cmp ebp, eax
            jl L004b4933
            mov byte ptr [ebx], 0
            mov dword ptr [edi + 0xc], 0
            mov eax, ecx
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L004b4973:
            mov byte ptr [ebx], 0
            mov dword ptr [edi + 0xc], 0xffffffff
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 4
    L004b4986:
            mov byte ptr [ebx], 0
            mov dword ptr [edi + 0xc], 0
            pop edi
            pop esi
            pop ebp
            mov eax, ecx
            pop ebx
            ret 4
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
