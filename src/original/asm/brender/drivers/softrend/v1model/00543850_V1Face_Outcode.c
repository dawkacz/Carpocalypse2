/* Original assembly of V1Face_Outcode. v1model.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00543850
void C2_NAKED C2_HOOK_CDECL V1Face_Outcode(br_geometry* self, br_soft_renderer* renderer) {
    __asm {
            mov ecx, dword ptr [rend+0x34]
            mov eax, dword ptr [rend+0x24]
            mov edx, dword ptr [rend+0x4]
            push ebx
            push edi
            xor ebx, ebx
            xor edi, edi
            cmp ecx, ebx
            mov dword ptr [rend+0x20], ebx
            jle L00543938
            push esi
            mov esi, dword ptr [rend+0xc]
            push ebp
    L0054387d:
            cmp byte ptr [edx + 2], bl
            je L00543921
            xor ecx, ecx
            xor ebp, ebp
            mov cx, word ptr [eax + 4]
            mov bp, word ptr [eax + 2]
            shl ecx, 6
            shl ebp, 6
            mov ecx, dword ptr [ecx + esi]
            or ecx, dword ptr [ebp + esi]
            xor ebp, ebp
            mov bp, word ptr [eax]
            shl ebp, 6
            or ecx, dword ptr [ebp + esi]
            mov ebp, ecx
            and ebp, 0xfff0000
            cmp ebp, 0xfff0000
            je L005438fc
            mov ebp, dword ptr [rend+0x1c]
            xor ecx, ecx
            dec ebp
            mov dword ptr [rend+0x1c], ebp
            mov byte ptr [edx + 2], bl
            mov cx, word ptr [eax]
            mov esi, dword ptr [rend+0x8]
            add ecx, esi
            dec byte ptr [ecx]
            mov esi, dword ptr [rend+0x8]
            xor ecx, ecx
            mov cx, word ptr [eax + 2]
            add ecx, esi
            dec byte ptr [ecx]
            mov esi, dword ptr [rend+0x8]
            xor ecx, ecx
            mov cx, word ptr [eax + 4]
            add ecx, esi
            dec byte ptr [ecx]
            jmp L0054391b
    L005438fc:
            test ecx, 0xfff
            je L00543921
            or byte ptr [edx + 2], 2
            and ecx, 0xfff
            mov word ptr [edx], cx
            mov dword ptr [rend+0x20], 1
    L0054391b:
            mov esi, dword ptr [rend+0xc]
    L00543921:
            mov ecx, dword ptr [rend+0x34]
            inc edi
            add eax, 0x1c
            add edx, 4
            cmp edi, ecx
            jl L0054387d
            pop ebp
            pop esi
    L00543938:
            pop edi
            pop ebx
            ret
            nop
            nop
            nop
            nop
            nop
    }
}
