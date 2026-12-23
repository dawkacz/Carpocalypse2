/* Original assembly of LoadShadeTablesFromListFile. world3.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x005019c0
int C2_NAKED C2_HOOK_FASTCALL LoadShadeTablesFromListFile(tBrender_storage* pStorage_space, FILE* pFile, int pCount) {
    __asm {
            sub esp, 0x2e4
            mov eax, dword ptr [esp + 0x2e8]
            push edi
            mov edi, ecx
            mov dword ptr [esp + 0x1c], edx
            xor ecx, ecx
            mov dword ptr [esp + 0x10], edi
            test eax, eax
            mov dword ptr [esp + 0xc], ecx
            jle L00501ba0
            push esi
            push ebp
            push ebx
            mov dword ptr [esp + 0x24], eax
    L005019ed:
            call PossibleService
            mov ecx, dword ptr [esp + 0x28]
            lea edx, [esp + 0x1f4]
            call GetALineAndDontArgue
            lea eax, [esp + 0x1f4]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x2c]
            mov esi, eax
            push 0x59126c
            call PathCat
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x2c]
            push esi
            call PathCat
            lea ecx, [esp + 0x12c]
            lea edx, [esp + 0x2c]
            push 0x32
            push ecx
            push edx
            mov dword ptr [esp + 0x20], 0
            call BrPixelmapLoadMany
            mov esi, eax
            add esp, 0xc
            test esi, esi
            jne L00501a70
            lea eax, [esp + 0x2c]
            push eax
            push 0x50
            call FatalError
            add esp, 8
            test esi, esi
    L00501a70:
            jle L00501b80
            lea ebx, [esp + 0x12c]
            mov dword ptr [esp + 0x20], esi
            mov dword ptr [esp + 0x10], ebx
    L00501a85:
            cmp dword ptr [ebx], 0
            je L00501b6a
            mov ebp, dword ptr [edi + 0xc]
            mov eax, dword ptr [edi + 0x1c]
            cmp ebp, eax
            jge L00501b15
            xor edx, edx
            test ebp, ebp
            jle L00501af0
            mov edi, dword ptr [edi + 0x34]
    L00501aa1:
            mov ecx, dword ptr [edi]
            mov eax, dword ptr [ecx + 4]
            test eax, eax
            je L00501ae4
            mov ecx, dword ptr [ebx]
            mov esi, dword ptr [ecx + 4]
            test esi, esi
            je L00501ae4
    L00501ab3:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L00501ad7
            test cl, cl
            je L00501ad3
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00501ad7
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00501ab3
    L00501ad3:
            xor eax, eax
            jmp L00501adc
    L00501ad7:
            sbb eax, eax
            sbb eax, -1
    L00501adc:
            test eax, eax
            je L00501b06
            mov ebx, dword ptr [esp + 0x10]
    L00501ae4:
            inc edx
            add edi, 4
            cmp edx, ebp
            jl L00501aa1
            mov edi, dword ptr [esp + 0x1c]
    L00501af0:
            mov edx, dword ptr [edi + 0x34]
            mov eax, dword ptr [ebx]
            mov dword ptr [edx + ebp*4], eax
            mov eax, dword ptr [edi + 0xc]
            inc eax
            mov dword ptr [edi + 0xc], eax
            mov eax, 2
            jmp L00501b17
    L00501b06:
            mov ebx, dword ptr [esp + 0x10]
            mov edi, dword ptr [esp + 0x1c]
            mov eax, 1
            jmp L00501b17
    L00501b15:
            xor eax, eax
    L00501b17:
            sub eax, 0
            je L00501b60
            dec eax
            je L00501b38
            dec eax
            jne L00501b6a
            mov eax, dword ptr [ebx]
            push eax
            call BrTableAdd
            mov eax, dword ptr [esp + 0x18]
            add esp, 4
            inc eax
            mov dword ptr [esp + 0x14], eax
            jmp L00501b6a
    L00501b38:
            mov eax, dword ptr [gDisallow_duplicates]
            test eax, eax
            je L00501b56
            mov ecx, dword ptr [ebx]
            mov edx, dword ptr [ecx + 4]
            push edx
            push 0xb5
            call FatalError
            add esp, 8
            jmp L00501b6a
    L00501b56:
            mov eax, dword ptr [ebx]
            push eax
            call BrPixelmapFree
            jmp L00501b67
    L00501b60:
            push 0x44
            call FatalError
    L00501b67:
            add esp, 4
    L00501b6a:
            mov eax, dword ptr [esp + 0x20]
            add ebx, 4
            dec eax
            mov dword ptr [esp + 0x10], ebx
            mov dword ptr [esp + 0x20], eax
            jne L00501a85
    L00501b80:
            mov ecx, dword ptr [esp + 0x18]
            mov edx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x24]
            add ecx, edx
            dec eax
            mov dword ptr [esp + 0x18], ecx
            mov dword ptr [esp + 0x24], eax
            jne L005019ed
            pop ebx
            pop ebp
            pop esi
    L00501ba0:
            mov eax, ecx
            pop edi
            add esp, 0x2e4
            ret 4
            nop
            nop
            nop
            nop
            sub esp, 0x9ec
            mov eax, dword ptr [esp + 0x9f0]
            push ebx
            mov ebx, ecx
            mov dword ptr [esp + 0x1c], edx
            test eax, eax
            mov dword ptr [esp + 0x14], ebx
            mov dword ptr [esp + 8], 0
            jle L00501dbd
            push edi
            push esi
            push ebp
            mov dword ptr [esp + 0x18], eax
    L00501bdf:
            call PossibleService
            mov ecx, dword ptr [esp + 0x28]
            lea edx, [esp + 0x12c]
            call GetALineAndDontArgue
            lea eax, [esp + 0x12c]
            push 0x58f41c
            push eax
            call strtok
            add esp, 8
            mov edx, offset gApplication_path
            lea ecx, [esp + 0x2c]
            mov edi, eax
            push 0x657a0c
            call PathCat
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x2c]
            push edi
            call PathCat
            lea ecx, [esp + 0x22c]
            lea edx, [esp + 0x2c]
            push 0x1f4
            push ecx
            push edx
            call BrMaterialLoadMany
            mov esi, eax
            add esp, 0xc
            test esi, esi
            jne L00501c57
            push edi
            push 0x51
            call FatalError
            add esp, 8
    L00501c57:
            mov eax, dword ptr [esp + 0xa04]
            mov edx, esi
            push eax
            lea ecx, [esp + 0x230]
            call GlorifyMaterial
            test esi, esi
            jle L00501dab
            lea ecx, [esp + 0x22c]
            mov dword ptr [esp + 0x1c], esi
            mov dword ptr [esp + 0x10], ecx
    L00501c84:
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [edx]
            test ecx, ecx
            mov dword ptr [esp + 0x24], ecx
            je L00501d91
            mov dword ptr [gDuplicate_material], 0
            mov ebp, dword ptr [ebx + 8]
            cmp ebp, dword ptr [ebx + 0x20]
            jge L00501d36
            xor edi, edi
            test ebp, ebp
            jle L00501d02
            mov edx, dword ptr [ebx + 0x38]
    L00501cb5:
            mov eax, dword ptr [edx]
            mov eax, dword ptr [eax + 4]
            test eax, eax
            je L00501cfa
            mov esi, dword ptr [ecx + 4]
            test esi, esi
            je L00501cfa
    L00501cc5:
            mov bl, byte ptr [eax]
            mov cl, bl
            cmp bl, byte ptr [esi]
            jne L00501ce9
            test cl, cl
            je L00501ce5
            mov bl, byte ptr [eax + 1]
            mov cl, bl
            cmp bl, byte ptr [esi + 1]
            jne L00501ce9
            add eax, 2
            add esi, 2
            test cl, cl
            jne L00501cc5
    L00501ce5:
            xor eax, eax
            jmp L00501cee
    L00501ce9:
            sbb eax, eax
            sbb eax, -1
    L00501cee:
            mov ebx, dword ptr [esp + 0x20]
            test eax, eax
            je L00501d23
            mov ecx, dword ptr [esp + 0x24]
    L00501cfa:
            inc edi
            add edx, 4
            cmp edi, ebp
            jl L00501cb5
    L00501d02:
            mov edx, dword ptr [ebx + 0x40]
            mov dword ptr [edx + ebp*4], 0
            mov eax, dword ptr [ebx + 8]
            mov edx, dword ptr [ebx + 0x38]
            mov dword ptr [edx + eax*4], ecx
            mov eax, dword ptr [ebx + 8]
            inc eax
            mov dword ptr [ebx + 8], eax
            mov eax, 2
            jmp L00501d38
    L00501d23:
            mov eax, dword ptr [ebx + 0x38]
            mov ecx, dword ptr [eax + edi*4]
            mov eax, 1
            mov dword ptr [gDuplicate_material], ecx
            jmp L00501d38
    L00501d36:
            xor eax, eax
    L00501d38:
            sub eax, 0
            je L00501d87
            dec eax
            je L00501d5d
            dec eax
            jne L00501d91
            mov eax, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax]
            push ecx
            call BrMaterialAdd
            mov eax, dword ptr [esp + 0x18]
            add esp, 4
            inc eax
            mov dword ptr [esp + 0x14], eax
            jmp L00501d91
    L00501d5d:
            mov eax, dword ptr [gDisallow_duplicates]
            mov edx, dword ptr [esp + 0x10]
            test eax, eax
            mov eax, dword ptr [edx]
            je L00501d7f
            mov ecx, dword ptr [eax + 4]
            push ecx
            push 0xb4
            call FatalError
            add esp, 8
            jmp L00501d91
    L00501d7f:
            push eax
            call BrMaterialFree
            jmp L00501d8e
    L00501d87:
            push 0x45
            call FatalError
    L00501d8e:
            add esp, 4
    L00501d91:
            mov ecx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x1c]
            add ecx, 4
            dec eax
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x1c], eax
            jne L00501c84
    L00501dab:
            mov eax, dword ptr [esp + 0x18]
            dec eax
            mov dword ptr [esp + 0x18], eax
            jne L00501bdf
            pop ebp
            pop esi
            pop edi
    L00501dbd:
            mov eax, dword ptr [esp + 8]
            pop ebx
            add esp, 0x9ec
            ret 8
            nop
            nop
            nop
            nop
            nop
    }
}
