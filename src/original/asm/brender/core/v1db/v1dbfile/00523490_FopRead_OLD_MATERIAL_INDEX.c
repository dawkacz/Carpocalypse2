/* Original assembly of FopRead_OLD_MATERIAL_INDEX. v1dbfile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00523490
int C2_NAKED C2_HOOK_STDCALL FopRead_OLD_MATERIAL_INDEX(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    __asm {
            push ebx
            push ebp
            push esi
            mov esi, dword ptr [esp + 0x18]
            push edi
            push esi
            call BrScratchAllocate
            mov edi, eax
            mov eax, dword ptr [esp + 0x18]
            add esp, 4
            mov dword ptr [esp + 0x1c], edi
            mov ecx, dword ptr [eax]
            push ecx
            push esi
            push 1
            push edi
            call BrFileRead
            add esp, 0x10
            cmp eax, esi
            je L005234cb
            push offset gMatchFloat_0066412c
            call BrFailure
            add esp, 4
    L005234cb:
            xor ebp, ebp
            mov eax, edi
            test esi, esi
            jle L005234de
    L005234d3:
            mov dl, byte ptr [eax]
            inc eax
            test dl, dl
            jne L005234db
            inc ebp
    L005234db:
            dec esi
            jne L005234d3
    L005234de:
            mov ecx, dword ptr [v1db+0x4b4]
            lea eax, [ebp*4]
            push 9
            push eax
            push ecx
            call BrResAllocate
            add esp, 0xc
            mov dword ptr [esp + 0x14], eax
            test ebp, ebp
            mov esi, edi
            jle L00523528
            mov edi, eax
            mov ebx, ebp
    L00523505:
            push esi
            call BrMaterialFind
            mov dword ptr [edi], eax
            mov dl, byte ptr [esi]
            add esp, 4
            inc esi
            test dl, dl
            je L0052351e
    L00523517:
            mov al, byte ptr [esi]
            inc esi
            test al, al
            jne L00523517
    L0052351e:
            add edi, 4
            dec ebx
            jne L00523505
            mov edi, dword ptr [esp + 0x1c]
    L00523528:
            push edi
            call BrScratchFree
            mov ecx, dword ptr [esp + 0x18]
            add esp, 4
            push ebp
            push ecx
            push 5
            call DfPush
            pop edi
            pop esi
            pop ebp
            xor eax, eax
            pop ebx
            ret 0x10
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
