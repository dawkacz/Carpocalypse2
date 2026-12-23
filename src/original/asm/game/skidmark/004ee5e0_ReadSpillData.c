/* Original assembly of ReadSpillData. skidmark.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004ee5e0
void C2_NAKED C2_HOOK_FASTCALL ReadSpillData(FILE* pF, tSlick_spec* pSlick_spec) {
    __asm {
            sub esp, 0x10c
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            mov ebp, ecx
            lea edx, [esp + 0x1c]
            call GetAString
            mov esi, offset gMatchString_00657d10
            lea eax, [esp + 0x1c]
    L004ee600:
            mov dl, byte ptr [eax]
            mov bl, byte ptr [esi]
            mov cl, dl
            cmp dl, bl
            jne L004ee628
            test cl, cl
            je L004ee624
            mov dl, byte ptr [eax + 1]
            mov bl, byte ptr [esi + 1]
            mov cl, dl
            cmp dl, bl
            jne L004ee628
            add eax, 2
            add esi, 2
            test cl, cl
            jne L004ee600
    L004ee624:
            xor eax, eax
            jmp L004ee62d
    L004ee628:
            sbb eax, eax
            sbb eax, -1
    L004ee62d:
            test eax, eax
            je L004ee76e
            lea eax, [esp + 0x1c]
            push eax
            call BrMaterialFind
            add esp, 4
            mov dword ptr [edi + 0x28], eax
            test eax, eax
            jne L004ee658
            lea ecx, [esp + 0x1c]
            push ecx
            push 0x78
            call FatalError
            add esp, 8
    L004ee658:
            mov eax, dword ptr [gMaterials_to_adapt_count]
            mov ecx, dword ptr [edi + 0x28]
            cmp eax, 0xc8
            jge L004ee674
            mov dword ptr [eax*4 + gMaterials_to_adapt], ecx
            inc eax
            mov dword ptr [gMaterials_to_adapt_count], eax
    L004ee674:
            lea edx, [esp + 0x10]
            lea eax, [esp + 0x18]
            push edx
            push eax
            lea edx, [esp + 0x1c]
            mov ecx, ebp
            call GetThreeFloats
            fld dword ptr [esp + 0x14]
            call _ftol
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x10]
            mov dword ptr [edi], eax
            mov dword ptr [edi + 0xc], ecx
            lea eax, [esp + 0x14]
            lea ecx, [esp + 0x18]
            push eax
            mov dword ptr [edi + 0x10], edx
            push ecx
            lea edx, [esp + 0x18]
            mov ecx, ebp
            call GetThreeFloats
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x18]
            mov dword ptr [edi + 0x14], edx
            lea edx, [esp + 0x14]
            mov dword ptr [edi + 8], ecx
            push edx
            lea edx, [esp + 0x14]
            mov ecx, ebp
            mov dword ptr [edi + 4], eax
            call GetPairOfFloats
            fld dword ptr [esp + 0x14]
            fcomp dword ptr [gFloat_0058aec0]
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [esp + 0x14]
            mov dword ptr [edi + 0x20], eax
            mov dword ptr [edi + 0x24], ecx
            fnstsw ax
            test ah, 0x40
            jne L004ee775
            lea edx, [esp + 0x18]
            mov ecx, ebp
            push edx
            lea edx, [esp + 0x14]
            call GetPairOfFloats
            lea edx, [esp + 0x1c]
            mov ecx, dword ptr [esp + 0x18]
            mov eax, dword ptr [esp + 0x10]
            mov dword ptr [edi + 0x1c], ecx
            mov ecx, ebp
            mov dword ptr [edi + 0x18], eax
            call GetAString
            lea edx, [esp + 0x1c]
            push edx
            call BrMaterialFind
            add esp, 4
            mov dword ptr [edi + 0x2c], eax
            test eax, eax
            jne L004ee747
            lea eax, [esp + 0x1c]
            push eax
            push 0x78
            call FatalError
            add esp, 8
    L004ee747:
            mov eax, dword ptr [gMaterials_to_adapt_count]
            mov edi, dword ptr [edi + 0x2c]
            cmp eax, 0xc8
            jge L004ee775
            mov dword ptr [eax*4 + gMaterials_to_adapt], edi
            inc eax
            mov dword ptr [gMaterials_to_adapt_count], eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10c
            ret
    L004ee76e:
            mov dword ptr [edi + 0x28], 0
    L004ee775:
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x10c
            ret
    }
}
