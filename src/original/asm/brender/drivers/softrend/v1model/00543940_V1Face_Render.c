/* Original assembly of V1Face_Render. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543940
void C2_NAKED C2_HOOK_CDECL V1Face_Render(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov eax, dword ptr [esp + 8]
            push ebx
            push ebp
            push esi
            movsx ecx, byte ptr [eax + 0x71d]
            movsx edx, byte ptr [eax + 0x71c]
            mov ebp, dword ptr [eax + ecx*8 + 0x6e8]
            mov esi, dword ptr [rend+0x24]
            mov ecx, dword ptr [eax + edx*8 + 0x6b0]
            mov eax, dword ptr [rend+0x34]
            xor ebx, ebx
            push edi
            mov edi, dword ptr [rend+0x4]
            mov dword ptr [esp + 0x18], ecx
            test eax, eax
            jle L00543a0a
            jmp L00543989
    L00543985:
            mov ecx, dword ptr [esp + 0x18]
    L00543989:
            mov al, byte ptr [edi + 2]
            test al, 4
            je L005439f6
            test al, 2
            push edi
            push esi
            je L005439c5
            xor eax, eax
            mov ax, word ptr [esi + 4]
            mov edx, eax
            mov eax, dword ptr [rend+0xc]
            shl edx, 6
            add edx, eax
            push edx
            xor edx, edx
            mov dx, word ptr [esi + 2]
            shl edx, 6
            add edx, eax
            push edx
            xor edx, edx
            mov dx, word ptr [esi]
            shl edx, 6
            add edx, eax
            push edx
            push ecx
            call dword ptr [ecx]
            jmp L005439f3
    L005439c5:
            xor eax, eax
            xor edx, edx
            mov ax, word ptr [esi + 4]
            mov dx, word ptr [esi + 2]
            mov ecx, eax
            mov eax, dword ptr [rend+0xc]
            shl ecx, 6
            add ecx, eax
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi]
            shl edx, 6
            shl ecx, 6
            add edx, eax
            add ecx, eax
            push edx
            push ecx
            push ebp
            call dword ptr [ebp]
    L005439f3:
            add esp, 0x18
    L005439f6:
            mov eax, dword ptr [rend+0x34]
            inc ebx
            add esi, 0x1c
            add edi, 4
            cmp ebx, eax
            jl L00543985
    L00543a0a:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    }
}
