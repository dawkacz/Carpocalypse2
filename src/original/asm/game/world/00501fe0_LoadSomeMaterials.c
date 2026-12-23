/* Original assembly of LoadSomeMaterials. world.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00501fe0
void C2_NAKED C2_HOOK_FASTCALL LoadSomeMaterials(tBrender_storage *pStorage, FILE* pFile, tRendererShadingType pShading) {
    __asm {
            sub esp, 0x200
            push esi
            push edi
            mov esi, edx
            mov edi, ecx
            call PossibleService
            lea edx, [esp + 0x108]
            mov ecx, esi
            call GetALineAndDontArgue
            lea eax, [esp + 0x108]
            push offset gPed_flags_0058f2e4+0x138
            push eax
            call strtok
            add esp, 8
            mov edx, offset gApplication_path
            lea ecx, [esp + 8]
            mov esi, eax
            push offset gNet_avail_names+0x4b4
            call PathCat
            lea edx, [esp + 8]
            lea ecx, [esp + 8]
            push esi
            call PathCat
            lea edx, [esp + 8]
            mov ecx, dword ptr [esp + 0x20c]
            push ecx
            mov ecx, edi
            call AddMaterials
            pop edi
            pop esi
            add esp, 0x200
            ret 4
    }
}
