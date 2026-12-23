/* Original assembly of RegenerateFaceNormals. prepmesh.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051f6a0
void C2_NAKED C2_HOOK_STDCALL RegenerateFaceNormals(v11model* v11m) {
    __asm {
            push ecx
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x10]
            xor ebx, ebx
            mov dword ptr [esp + 8], ebx
            cmp word ptr [ebp + 8], bx
            jbe L0051f722
            push edi
            push esi
    L0051f6b5:
            mov eax, dword ptr [ebp + 0x18]
            xor edi, edi
            add eax, ebx
            cmp word ptr [eax + 0x1c], di
            mov esi, dword ptr [eax + 4]
            jbe L0051f70a
    L0051f6c5:
            mov eax, dword ptr [eax + 0x10]
            xor ecx, ecx
            mov cx, word ptr [esi + 4]
            xor edx, edx
            mov dx, word ptr [esi + 2]
            shl ecx, 5
            add ecx, eax
            push ecx
            xor ecx, ecx
            mov cx, word ptr [esi]
            shl edx, 5
            add edx, eax
            shl ecx, 5
            push edx
            add ecx, eax
            lea edx, [esi + 0xc]
            push ecx
            push edx
            call BrPlaneEquation
            mov eax, dword ptr [ebp + 0x18]
            xor ecx, ecx
            add eax, ebx
            add esp, 0x10
            inc edi
            add esi, 0x1c
            mov cx, word ptr [eax + 0x1c]
            cmp edi, ecx
            jl L0051f6c5
    L0051f70a:
            mov eax, dword ptr [esp + 0x10]
            xor edx, edx
            mov dx, word ptr [ebp + 8]
            inc eax
            add ebx, 0x24
            cmp eax, edx
            mov dword ptr [esp + 0x10], eax
            jl L0051f6b5
            pop esi
            pop edi
    L0051f722:
            pop ebp
            pop ebx
            pop ecx
            ret 4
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
