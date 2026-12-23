/* Original assembly of GetSimpleMaterial. loading.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00488dd0
C2_NAKED br_material* C2_HOOK_FASTCALL GetSimpleMaterial(char* pName, tRendererShadingType pShading_type) {
    __asm {
            sub esp, 0xc
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov ebp, edx
            cmp byte ptr [esi], 0x4d
            jne L00488e46
            push 0x58f41c
            push esi
            call strtok
            movsx eax, byte ptr [esi + 1]
            movsx ecx, byte ptr [esi + 2]
            lea edx, [eax + eax*4]
            mov eax, dword ptr [gSimple_material_colours]
            add esp, 8
            xor esi, esi
            test eax, eax
            lea edx, [ecx + edx*2 - 0x210]
            je L00488e22
            mov ecx, offset gSimple_material_colours
    L00488e10:
            shr eax, 0x18
            cmp eax, edx
            je L00488e22
            mov eax, dword ptr [ecx + 4]
            add ecx, 4
            inc esi
            test eax, eax
            jne L00488e10
    L00488e22:
            mov eax, dword ptr [esi*4 + gSimple_material_colours]
            test eax, eax
            jne L00488e37
            mov ecx, offset gMatchFloat_00657bd4
            call PDFatalError
    L00488e37:
            mov ebx, dword ptr [esi*4 + gSimple_material_colours]
            and ebx, 0xffffff
            jmp L00488e79
    L00488e46:
            lea eax, [esp + 0x18]
            lea ecx, [esp + 0x14]
            push eax
            lea edx, [esp + 0x14]
            push ecx
            push edx
            push offset gMatchString_00657bc8
            push esi
            call sscanf
            mov ebx, dword ptr [esp + 0x24]
            mov edx, dword ptr [esp + 0x28]
            mov eax, dword ptr [esp + 0x2c]
            add esp, 0x14
            shl ebx, 8
            or ebx, edx
            shl ebx, 8
            or ebx, eax
    L00488e79:
            mov eax, dword ptr [gSimple_materials]
            xor edi, edi
            test eax, eax
            je L00488e99
            mov ecx, offset gSimple_materials
    L00488e89:
            cmp dword ptr [eax + 8], ebx
            je L00488ee4
            mov eax, dword ptr [ecx + 4]
            add ecx, 4
            inc edi
            test eax, eax
            jne L00488e89
    L00488e99:
            cmp edi, 0x20
            jge L00488ee4
            push offset gMatchString_00657bc0
            call BrMaterialAllocate
            lea esi, [edi*4 + gSimple_materials]
            add esp, 4
            mov dword ptr [esi], eax
            mov dword ptr [eax + 8], ebx
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [eax + 8]
            call FindBestColourMatch
            mov ecx, dword ptr [esi]
            push ebp
            mov byte ptr [ecx + 0x3c], al
            mov edx, dword ptr [esi]
            mov ecx, esi
            mov byte ptr [edx + 0x3d], 0
            mov edx, 1
            call GlorifyMaterial
            mov eax, dword ptr [esi]
            push eax
            call BrMaterialAdd
            add esp, 4
    L00488ee4:
            mov eax, dword ptr [edi*4 + gSimple_materials]
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0xc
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
            nop
            nop
            nop
            nop
    }
}
