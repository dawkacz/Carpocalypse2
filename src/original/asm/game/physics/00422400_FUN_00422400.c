/* Original assembly of FUN_00422400. physics.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00422400
tPhysicsError C2_NAKED C2_HOOK_FASTCALL FUN_00422400(tCollision_shape_polyhedron_data* pPolyhedron, int* pVertex_indices, br_model* pModel, int pCount_vertices) {
    __asm {
            push ebx
            mov ebx, dword ptr [esp + 0xc]
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x10]
            xor eax, eax
            push edi
            mov ebp, edx
            mov ax, word ptr [esi + 0x10]
            mov edi, ecx
            cmp eax, ebx
            jle L00422497
            push ebp
            mov edx, ebx
            mov ecx, esi
            call FUN_00422030
            test eax, eax
            jne L004224f8
            test ebx, ebx
            mov dword ptr [edi], ebx
            jle L004224f1
            xor ecx, ecx
            mov eax, ebp
            mov dword ptr [esp + 0x14], ebx
    L0042243e:
            mov edx, dword ptr [eax]
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 0xc]
            add eax, 4
            lea edx, [edx + edx*4]
            add ecx, 0xc
            mov edx, dword ptr [ebx + edx*8]
            mov dword ptr [ebp + ecx - 0xc], edx
            mov edx, dword ptr [eax - 4]
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 0xc]
            lea edx, [edx + edx*4]
            mov edx, dword ptr [ebx + edx*8 + 4]
            mov dword ptr [ebp + ecx - 8], edx
            mov edx, dword ptr [eax - 4]
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 0xc]
            lea edx, [edx + edx*4]
            mov edx, dword ptr [ebx + edx*8 + 8]
            mov dword ptr [ebp + ecx - 4], edx
            mov edx, dword ptr [esp + 0x14]
            dec edx
            mov dword ptr [esp + 0x14], edx
            jne L0042243e
            mov ecx, edi
            call ConvexHull3D
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
    L00422497:
            xor edx, edx
            mov dword ptr [edi], eax
            cmp word ptr [esi + 0x10], dx
            jbe L004224f1
            xor ecx, ecx
            xor eax, eax
            mov dword ptr [esp + 0x14], ebp
    L004224a9:
            mov dword ptr [ebp], edx
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 0xc]
            inc edx
            mov ebx, dword ptr [ebx + eax]
            add eax, 0x28
            mov dword ptr [ebp + ecx], ebx
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 0xc]
            add ecx, 0xc
            mov ebx, dword ptr [ebx + eax - 0x24]
            mov dword ptr [ebp + ecx - 8], ebx
            mov ebx, dword ptr [esi + 8]
            mov ebp, dword ptr [edi + 0xc]
            mov ebx, dword ptr [ebx + eax - 0x20]
            mov dword ptr [ebp + ecx - 4], ebx
            mov ebp, dword ptr [esp + 0x14]
            xor ebx, ebx
            add ebp, 4
            mov bx, word ptr [esi + 0x10]
            mov dword ptr [esp + 0x14], ebp
            cmp edx, ebx
            jl L004224a9
    L004224f1:
            mov ecx, edi
            call ConvexHull3D
    L004224f8:
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret 8
            nop
    }
}
