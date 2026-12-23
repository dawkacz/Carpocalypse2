/* Original assembly of MakeAISimpleEditSectionHere. drone.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004020e0
void C2_NAKED C2_HOOK_FASTCALL MakeAISimpleEditSectionHere(br_model* pModel, int pVert_index, int pFace_index, tDrone_path_node* pNode, br_vector3* pPos, br_material* pMaterial1, br_material* pMaterial2) {
    __asm {
            sub esp, 0x18
            mov eax, dword ptr [esp + 0x20]
            push ebx
            push ebp
            push esi
            fld dword ptr [eax]
            fld dword ptr [eax + 8]
            mov esi, dword ptr [esp + 0x30]
            push edi
            fst dword ptr [esp + 0x24]
            fld dword ptr [eax + 4]
            fsub dword ptr [gFLOAT_00589318]
            mov edi, dword ptr [esi]
            lea eax, [edx + edx*4]
            mov dword ptr [esp + 0x10], edi
            mov edi, dword ptr [esi + 8]
            shl eax, 3
            fst dword ptr [esp + 0x20]
            fld dword ptr [esi + 4]
            fsub dword ptr [gFLOAT_00589318]
            mov esi, dword ptr [ecx + 8]
            mov dword ptr [esp + 0x18], edi
            fstp dword ptr [esp + 0x14]
            fld st(2)
            fstp dword ptr [eax + esi]
            mov esi, dword ptr [ecx + 8]
            fstp dword ptr [eax + esi + 4]
            mov esi, dword ptr [ecx + 8]
            fstp dword ptr [eax + esi + 8]
            mov esi, dword ptr [ecx + 8]
            add esi, eax
            mov edi, dword ptr [esi]
            mov dword ptr [esi], edi
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [eax + esi + 4]
            fsub dword ptr [gFLOAT_0058931c]
            lea esi, [eax + esi + 4]
            fstp dword ptr [esi]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x10]
            lea eax, [eax + esi + 8]
            mov esi, dword ptr [eax]
            mov dword ptr [eax], esi
            mov esi, dword ptr [ecx + 8]
            lea eax, [edx + 1]
            lea eax, [eax + eax*4]
            shl eax, 3
            fstp dword ptr [eax + esi]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x14]
            fstp dword ptr [eax + esi + 4]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x18]
            fstp dword ptr [eax + esi + 8]
            mov esi, dword ptr [ecx + 8]
            add esi, eax
            mov edi, dword ptr [esi]
            mov dword ptr [esi], edi
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [eax + esi + 4]
            fsub dword ptr [gFLOAT_0058931c]
            lea esi, [eax + esi + 4]
            fstp dword ptr [esi]
            mov esi, dword ptr [ecx + 8]
            lea eax, [eax + esi + 8]
            mov esi, dword ptr [eax]
            mov dword ptr [eax], esi
            mov esi, dword ptr [ecx + 8]
            lea eax, [edx + 2]
            lea eax, [eax + eax*4]
            shl eax, 3
            fstp dword ptr [eax + esi]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x20]
            fstp dword ptr [eax + esi + 4]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x24]
            fstp dword ptr [eax + esi + 8]
            mov esi, dword ptr [ecx + 8]
            add esi, eax
            mov edi, dword ptr [esi]
            mov dword ptr [esi], edi
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [eax + esi + 4]
            fsub dword ptr [gFLOAT_00589320]
            lea esi, [eax + esi + 4]
            fstp dword ptr [esi]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x10]
            lea eax, [eax + esi + 8]
            mov esi, dword ptr [eax]
            mov dword ptr [eax], esi
            mov esi, dword ptr [ecx + 8]
            lea eax, [edx + 3]
            lea eax, [eax + eax*4]
            shl eax, 3
            fstp dword ptr [eax + esi]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x14]
            fstp dword ptr [eax + esi + 4]
            mov esi, dword ptr [ecx + 8]
            fld dword ptr [esp + 0x18]
            fstp dword ptr [eax + esi + 8]
            mov esi, dword ptr [ecx + 8]
            add esi, eax
            mov edi, dword ptr [esi]
            mov dword ptr [esi], edi
            mov esi, dword ptr [ecx + 8]
            mov edi, dword ptr [esp + 0x2c]
            fld dword ptr [eax + esi + 4]
            fsub dword ptr [gFLOAT_00589320]
            lea esi, [eax + esi + 4]
            fstp dword ptr [esi]
            mov esi, dword ptr [ecx + 8]
            lea eax, [eax + esi + 8]
            mov esi, dword ptr [eax]
            mov dword ptr [eax], esi
            mov ebx, dword ptr [ecx + 0xc]
            lea eax, [edi + edi*4]
            lea esi, [edx + 1]
            shl eax, 3
            mov word ptr [eax + ebx], si
            mov ebp, dword ptr [ecx + 0xc]
            lea ebx, [edx + 3]
            mov word ptr [eax + ebp + 2], bx
            mov ebp, dword ptr [ecx + 0xc]
            lea ebx, [edx + 2]
            mov dword ptr [esp + 0x30], ebx
            mov word ptr [eax + ebp + 4], bx
            mov ebx, dword ptr [ecx + 0xc]
            mov ebp, dword ptr [esp + 0x38]
            mov word ptr [eax + ebx + 6], 0xffff
            mov ebx, dword ptr [ecx + 0xc]
            mov dword ptr [eax + ebx + 8], ebp
            lea eax, [edi + 1]
            mov edi, dword ptr [ecx + 0xc]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [eax + edi], dx
            mov edx, dword ptr [ecx + 0xc]
            pop edi
            mov word ptr [eax + edx + 2], si
            mov edx, dword ptr [ecx + 0xc]
            mov si, word ptr [esp + 0x2c]
            mov word ptr [eax + edx + 4], si
            mov edx, dword ptr [ecx + 0xc]
            pop esi
            pop ebp
            mov word ptr [eax + edx + 6], 0xffff
            mov ecx, dword ptr [ecx + 0xc]
            mov edx, dword ptr [esp + 0x30]
            pop ebx
            mov dword ptr [eax + ecx + 8], edx
            add esp, 0x18
            ret 0x14
            nop
            nop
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
