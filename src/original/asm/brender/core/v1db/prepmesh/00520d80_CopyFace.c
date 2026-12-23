/* Original assembly of CopyFace. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00520d80
void C2_NAKED C2_HOOK_STDCALL CopyFace(v11group* group, int f, br_face* src, br_model* model) {
    __asm {
            mov eax, dword ptr [esp + 0xc]
            push ebp
            mov ebp, dword ptr [esp + 0xc]
            push esi
            mov dx, word ptr [eax]
            mov esi, ebp
            push edi
            mov edi, dword ptr [esp + 0x10]
            shl esi, 3
            mov ecx, dword ptr [edi + 4]
            sub esi, ebp
            shl esi, 2
            mov word ptr [ecx + esi], dx
            mov ecx, dword ptr [edi + 4]
            mov dx, word ptr [eax + 2]
            mov word ptr [ecx + esi + 2], dx
            mov ecx, dword ptr [edi + 4]
            mov dx, word ptr [eax + 4]
            mov word ptr [ecx + esi + 4], dx
            xor ecx, ecx
            mov ch, byte ptr [eax + 0xc]
            xor edx, edx
            mov cl, byte ptr [eax + 0xd]
            mov dl, byte ptr [eax + 0xe]
            shl ecx, 8
            or ecx, edx
            xor edx, edx
            mov dl, byte ptr [eax + 0xf]
            shl ecx, 8
            or ecx, edx
            mov edx, dword ptr [edi + 8]
            mov dword ptr [edx + ebp*4], ecx
            mov ecx, dword ptr [edi + 4]
            fld dword ptr [eax + 0x18]
            fstp dword ptr [ecx + esi + 0xc]
            fld dword ptr [eax + 0x1c]
            mov edx, dword ptr [edi + 4]
            fstp dword ptr [edx + esi + 0x10]
            fld dword ptr [eax + 0x20]
            mov ecx, dword ptr [edi + 4]
            fstp dword ptr [ecx + esi + 0x14]
            mov edx, dword ptr [edi + 4]
            mov ecx, dword ptr [eax + 0x24]
            mov dword ptr [edx + esi + 0x18], ecx
            mov edx, dword ptr [esp + 0x1c]
            sub eax, dword ptr [edx + 0xc]
            mov ecx, eax
            mov eax, 0x66666667
            imul ecx
            mov ecx, dword ptr [edi + 0xc]
            pop edi
            sar edx, 4
            mov eax, edx
            pop esi
            shr eax, 0x1f
            add edx, eax
            mov word ptr [ecx + ebp*2], dx
            pop ebp
            ret 0x10
    }
}
