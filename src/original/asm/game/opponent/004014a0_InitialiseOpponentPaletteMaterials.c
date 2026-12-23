/* Original assembly of InitialiseOpponentPaletteMaterials. opponent.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004014a0
void C2_NAKED C2_HOOK_FASTCALL InitialiseOpponentPaletteMaterials(void) {
    __asm {
            mov eax, dword ptr [gPalette_materials_initialized]
            push esi
            xor esi, esi
            cmp eax, esi
            jne L00401754
            push edi
            push ebp
            push ebx
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ebx, 1
            mov ecx, dword ptr [eax + 8]
            mov ebp, 0x1000
            push edi
            mov edx, dword ptr [ecx + 0xc8]
            mov byte ptr [edi + 0x3c], 0x32
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_dk_yel], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            push edi
            mov edx, dword ptr [ecx + 0xcc]
            mov byte ptr [edi + 0x3c], 0x33
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_md_yel], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            push edi
            mov edx, dword ptr [ecx + 0xd0]
            mov byte ptr [edi + 0x3c], 0x34
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_lt_yel], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            push edi
            mov edx, dword ptr [ecx + 8]
            mov byte ptr [edi + 0x3c], 2
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_dk_red], edi
            push esi
            call BrMaterialAllocate
            add esp, 4
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            push edi
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0xc]
            mov byte ptr [edi + 0x3c], 3
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_md_red], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            push edi
            mov edx, dword ptr [ecx + 0x10]
            mov byte ptr [edi + 0x3c], 4
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_lt_red], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            push edi
            mov edx, dword ptr [ecx + 0x108]
            mov byte ptr [edi + 0x3c], 0x42
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_dk_grn], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            push edi
            mov edx, dword ptr [ecx + 0x10c]
            mov byte ptr [edi + 0x3c], 0x43
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov dword ptr [gMat_md_grn], edi
            push esi
            call BrMaterialAllocate
            mov edi, eax
            mov eax, dword ptr [gRender_palette]
            add esp, 4
            mov ecx, dword ptr [eax + 8]
            mov edx, dword ptr [ecx + 0x110]
            mov byte ptr [edi + 0x3c], 0x44
            mov dword ptr [edi + 8], edx
            mov byte ptr [edi + 0x3d], bl
            mov dword ptr [edi + 0x20], ebp
            mov dword ptr [edi + 0x48], esi
            mov dword ptr [edi + 0x40], esi
            push edi
            mov dword ptr [edi + 4], esi
            call BrMaterialAdd
            add esp, 4
            mov ecx, 0xa2
            mov dword ptr [gMat_lt_grn], edi
            call CreateSimpleMaterial
            mov ecx, 0xa4
            mov dword ptr [gMat_dk_blu], eax
            call CreateSimpleMaterial
            mov ecx, 0x82
            mov dword ptr [gMat_lt_blu], eax
            call CreateSimpleMaterial
            mov ecx, 0x84
            mov dword ptr [gMat_dk_turq], eax
            call CreateSimpleMaterial
            mov ecx, 0xfd
            mov dword ptr [gMat_lt_turq], eax
            call CreateSimpleMaterial
            mov ecx, 0xfe
            mov dword ptr [gMat_dk_gry], eax
            call CreateSimpleMaterial
            mov ecx, 0xff
            mov dword ptr [gMat_md_gry], eax
            call CreateSimpleMaterial
            mov dword ptr [gPalette_materials_initialized], ebx
            mov dword ptr [gMat_lt_gry], eax
            pop ebx
            pop ebp
            pop edi
    L00401754:
            call FUN_004af490
            call ShowDronePaths
            pop esi
            ret
    }
}
