/* Original assembly of BuildDronePathNodeMesh. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00401aa0
void C2_NAKED C2_HOOK_FASTCALL BuildDronePathNodeMesh(br_model* pModel, int pVert_index, int pFace_index, const br_vector3* pPosition, br_material* pMaterial1, br_material* pMaterial2, br_material* pMaterial3) {
    __asm {
            sub esp, 0x20
            mov eax, dword ptr [esp + 0x28]
            push ebx
            push ebp
            push esi
            fld dword ptr [eax]
            fld dword ptr [eax + 8]
            mov esi, ecx
            push edi
            fst dword ptr [esp + 0x2c]
            fld dword ptr [eax + 4]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + edx*4]
            fsub dword ptr [gFLOAT_00589318]
            shl eax, 3
            fst dword ptr [esp + 0x28]
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_0058931c]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_0058931c]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_0058931c]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + 1]
            mov dword ptr [esp + 0x20], eax
            lea eax, [eax + eax*4]
            shl eax, 3
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_0058931c]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_00589320]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_0058931c]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + 2]
            mov dword ptr [esp + 0x10], eax
            lea eax, [eax + eax*4]
            shl eax, 3
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_00589320]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_00589320]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_0058931c]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + 3]
            mov dword ptr [esp + 0x1c], eax
            lea eax, [eax + eax*4]
            shl eax, 3
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_00589320]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_0058931c]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_0058931c]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + 4]
            mov dword ptr [esp + 0x18], eax
            lea eax, [eax + eax*4]
            shl eax, 3
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_0058931c]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_0058931c]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_00589320]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + 5]
            mov dword ptr [esp + 0x38], eax
            lea eax, [eax + eax*4]
            shl eax, 3
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fst dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld st(1)
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_0058931c]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            lea ebx, [edx + 6]
            mov edi, dword ptr [esp + 0x34]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_00589320]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_00589320]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [ebx + ebx*4]
            shl eax, 3
            fld st(2)
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_00589320]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_00589320]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_00589320]
            lea eax, [eax + ecx + 8]
            fstp dword ptr [eax]
            mov ecx, dword ptr [esi + 8]
            lea eax, [edx + 7]
            mov dword ptr [esp + 0x14], eax
            lea eax, [eax + eax*4]
            shl eax, 3
            fstp dword ptr [eax + ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [esp + 0x28]
            fstp dword ptr [eax + ecx + 4]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [esp + 0x2c]
            fstp dword ptr [eax + ecx + 8]
            mov ecx, dword ptr [esi + 8]
            add ecx, eax
            fld dword ptr [ecx]
            fsub dword ptr [gFLOAT_00589320]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 4]
            fsub dword ptr [gFLOAT_0058931c]
            lea ecx, [eax + ecx + 4]
            fstp dword ptr [ecx]
            mov ecx, dword ptr [esi + 8]
            fld dword ptr [eax + ecx + 8]
            fsub dword ptr [gFLOAT_00589320]
            lea eax, [eax + ecx + 8]
            lea ecx, [edx + 3]
            fstp dword ptr [eax]
            mov ebp, dword ptr [esi + 0xc]
            lea eax, [edi + edi*4]
            shl eax, 3
            mov word ptr [eax + ebp], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 2]
            mov word ptr [eax + ebp + 2], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 1]
            mov word ptr [eax + ebp + 4], cx
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x3c]
            mov word ptr [eax + ecx + 6], 0xffff
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax + ecx + 8], ebp
            lea eax, [edi + 1]
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [eax + ecx], dx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 3]
            mov word ptr [eax + ebp + 2], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 1]
            mov word ptr [eax + ebp + 4], cx
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x3c]
            mov word ptr [eax + ecx + 6], 0xffff
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax + ecx + 8], ebp
            mov ebp, dword ptr [esi + 0xc]
            lea eax, [edi + 2]
            lea ecx, [edx + 1]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [eax + ebp], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 5]
            mov word ptr [eax + ebp + 2], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 4]
            mov word ptr [eax + ebp + 4], cx
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x40]
            mov word ptr [eax + ecx + 6], 0xffff
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax + ecx + 8], ebp
            mov ebp, dword ptr [esi + 0xc]
            lea eax, [edi + 3]
            lea ecx, [edx + 1]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [eax + ebp], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 4]
            mov word ptr [eax + ebp + 2], cx
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x40]
            mov word ptr [eax + ecx + 4], dx
            mov ecx, dword ptr [esi + 0xc]
            mov word ptr [eax + ecx + 6], 0xffff
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax + ecx + 8], ebp
            mov ecx, dword ptr [esi + 0xc]
            lea eax, [edi + 4]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [eax + ecx], dx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 4]
            mov word ptr [eax + ebp + 2], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 3]
            mov word ptr [eax + ebp + 4], cx
            mov ecx, dword ptr [esi + 0xc]
            mov ebp, dword ptr [esp + 0x44]
            mov word ptr [eax + ecx + 6], 0xffff
            mov ecx, dword ptr [esi + 0xc]
            mov dword ptr [eax + ecx + 8], ebp
            mov ebp, dword ptr [esi + 0xc]
            lea eax, [edi + 5]
            lea ecx, [edx + 3]
            lea eax, [eax + eax*4]
            shl eax, 3
            mov word ptr [eax + ebp], cx
            mov ebp, dword ptr [esi + 0xc]
            lea ecx, [edx + 4]
            add edx, 7
            mov word ptr [eax + ebp + 2], cx
            mov ecx, dword ptr [esi + 0xc]
            mov word ptr [eax + ecx + 4], dx
            mov edx, dword ptr [esi + 0xc]
            mov word ptr [eax + edx + 6], 0xffff
            mov ecx, dword ptr [esi + 0xc]
            mov edx, dword ptr [esp + 0x44]
            mov dword ptr [eax + ecx + 8], edx
            mov eax, dword ptr [esp + 0x3c]
            mov ebp, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x38]
            mov edx, dword ptr [esp + 0x18]
            push eax
            push ebp
            push ecx
            push edx
            lea edx, [edi + 6]
            mov ecx, esi
            call MakeFaceAndTextureIt
            lea edx, [edi + 7]
            mov eax, dword ptr [esp + 0x3c]
            mov ecx, dword ptr [esp + 0x38]
            push eax
            push ebp
            push ebx
            push ecx
            mov ecx, esi
            call MakeFaceAndTextureIt
            mov ecx, esi
            mov edx, dword ptr [esp + 0x40]
            mov eax, dword ptr [esp + 0x10]
            push edx
            push ebx
            push ebp
            push eax
            lea edx, [edi + 8]
            call MakeFaceAndTextureIt
            mov ecx, dword ptr [esp + 0x40]
            mov edx, dword ptr [esp + 0x1c]
            push ecx
            push ebp
            mov ebp, dword ptr [esp + 0x18]
            push edx
            push ebp
            lea edx, [edi + 9]
            mov ecx, esi
            call MakeFaceAndTextureIt
            lea edx, [edi + 0xa]
            mov ecx, esi
            mov eax, dword ptr [esp + 0x44]
            push eax
            push ebx
            push ebp
            mov ebp, dword ptr [esp + 0x2c]
            push ebp
            call MakeFaceAndTextureIt
            mov ecx, dword ptr [esp + 0x44]
            mov edx, dword ptr [esp + 0x38]
            push ecx
            push edx
            push ebx
            push ebp
            lea edx, [edi + 0xb]
            mov ecx, esi
            call MakeFaceAndTextureIt
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x20
            ret 0x14
    }
}
