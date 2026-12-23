/* Original assembly of BrMaterialSaveMany. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00524670
br_uint_32 C2_NAKED C2_HOOK_CDECL BrMaterialSaveMany(char* filename, br_material** materials, br_uint_16 num) {
    __asm {
            mov eax, dword ptr [esp + 4]
            push esi
            push 0xc
            push 1
            push eax
            call DfOpen
            mov esi, eax
            test esi, esi
            jne L00524687
            pop esi
            ret
    L00524687:
            push edi
            push 5
            push esi
            call FopWrite_FILE_INFO
            mov eax, dword ptr [esp + 0x10]
            test eax, eax
            je L005247c2
            mov edi, dword ptr [esp + 0x14]
            and edi, 0xffff
            mov dword ptr [esp + 0x14], edi
            jle L005247de
            push ebp
            push ebx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], edi
    L005246ba:
            mov edi, dword ptr [eax]
            mov ebx, dword ptr [esi + 4]
            push edi
            push offset br_material_F
            push esi
            call dword ptr [ebx + 0x24]
            push eax
            push 0x3c
            push esi
            call dword ptr [ebx + 8]
            mov ecx, dword ptr [esi + 4]
            push edi
            push offset br_material_F
            push esi
            call dword ptr [ecx + 0x1c]
            mov ebx, dword ptr [edi + 0x40]
            test ebx, ebx
            je L00524701
            mov edx, dword ptr [ebx + 4]
            mov ebp, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ebp + 0x3c]
            push eax
            push 0x1c
            push esi
            call dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [esi + 4]
            push ecx
            push esi
            call dword ptr [eax + 0x34]
    L00524701:
            mov ebx, dword ptr [edi + 0x48]
            test ebx, ebx
            je L00524725
            mov edx, dword ptr [ebx + 4]
            mov ebp, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ebp + 0x3c]
            push eax
            push 0x1f
            push esi
            call dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [esi + 4]
            push ecx
            push esi
            call dword ptr [eax + 0x34]
    L00524725:
            mov ebx, dword ptr [edi + 0x4c]
            test ebx, ebx
            je L00524749
            mov edx, dword ptr [ebx + 4]
            mov ebp, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ebp + 0x3c]
            push eax
            push 0x1e
            push esi
            call dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [esi + 4]
            push ecx
            push esi
            call dword ptr [eax + 0x34]
    L00524749:
            mov ebx, dword ptr [edi + 0x44]
            test ebx, ebx
            je L0052476d
            mov edx, dword ptr [ebx + 4]
            mov ebp, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ebp + 0x3c]
            push eax
            push 0x20
            push esi
            call dword ptr [ebp + 8]
            mov ecx, dword ptr [ebx + 4]
            mov eax, dword ptr [esi + 4]
            push ecx
            push esi
            call dword ptr [eax + 0x34]
    L0052476d:
            mov edi, dword ptr [edi + 0x50]
            test edi, edi
            je L00524791
            mov edx, dword ptr [edi + 4]
            mov ebx, dword ptr [esi + 4]
            push edx
            push esi
            call dword ptr [ebx + 0x3c]
            push eax
            push 0x3b
            push esi
            call dword ptr [ebx + 8]
            mov ecx, dword ptr [edi + 4]
            mov eax, dword ptr [esi + 4]
            push ecx
            push esi
            call dword ptr [eax + 0x34]
    L00524791:
            push esi
            call FopWrite_END
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x18]
            add eax, 4
            dec ecx
            mov dword ptr [esp + 0x14], eax
            mov dword ptr [esp + 0x18], ecx
            jne L005246ba
            mov edi, dword ptr [esp + 0x1c]
            pop ebx
            pop ebp
            push esi
            call DfClose
            mov eax, edi
            pop edi
            pop esi
            ret
    L005247c2:
            push esi
            push offset WriteMaterial
            push 0
            call BrMaterialEnum
            add esp, 0xc
            push 0
            call BrMaterialCount
            add esp, 4
            mov edi, eax
    L005247de:
            push esi
            call DfClose
            mov eax, edi
            pop edi
            pop esi
            ret
    }
}
