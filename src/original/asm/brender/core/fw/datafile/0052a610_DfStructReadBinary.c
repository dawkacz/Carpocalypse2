/* Original assembly of DfStructReadBinary. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052a610
br_uint_32 C2_NAKED C2_HOOK_STDCALL DfStructReadBinary(br_datafile* df, br_file_struct* str, void* base) {
    __asm {
    L0052a610:
            sub esp, 0x10c
            mov eax, dword ptr [esp + 0x114]
            push ebx
            mov dword ptr [esp + 0xc], 0
            mov ecx, dword ptr [eax + 4]
            mov ebx, dword ptr [eax + 8]
            test ecx, ecx
            jbe L0052a98a
            push edi
            push esi
            mov esi, dword ptr [esp + 0x11c]
            push ebp
    L0052a63e:
            mov edi, dword ptr [ebx + 4]
            mov edx, dword ptr [esp + 0x128]
            mov eax, dword ptr [esi + 8]
            mov bp, word ptr [ebx]
            add edi, edx
            sub eax, 0xb
            je L0052a9ed
            dec eax
            mov eax, ebp
            je L0052a999
            and eax, 0xffff
            cmp eax, 0xa
            je L0052a676
            cmp eax, 0x12
            jle L0052a683
            cmp eax, 0x15
            jg L0052a683
    L0052a676:
            push offset gMatchFloat_00667718
            call BrFailure
            add esp, 4
    L0052a683:
            mov eax, ebp
    L0052a685:
            and eax, 0xffff
            cmp eax, 0x1f
            ja L0052a969
            jmp dword ptr [eax*4 + 0x52aa44]
            mov edx, dword ptr [esi]
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 3], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 2], al
            mov ecx, dword ptr [esi]
            push ecx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 1], al
            mov edx, dword ptr [esi]
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi], al
            jmp L0052a969
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov ecx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x13], al
            push ecx
            call BrFileGetChar
            mov edx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x12], al
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [esp + 0x11], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov byte ptr [esp + 0x14], al
            add esp, 4
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b848]
            call _ftol
            jmp L0052a967
            mov ecx, dword ptr [esi]
            push ecx
            call BrFileGetChar
            mov edx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x13], al
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [esp + 0x12], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov ecx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x11], al
            push ecx
            call BrFileGetChar
            mov byte ptr [esp + 0x14], al
            add esp, 4
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b84c]
            call _ftol
            mov word ptr [edi], ax
            jmp L0052a969
            mov edx, dword ptr [esi]
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [esp + 0x13], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov ecx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x12], al
            push ecx
            call BrFileGetChar
            mov edx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x11], al
            push edx
            call BrFileGetChar
            mov byte ptr [esp + 0x14], al
            add esp, 4
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b848]
            call _ftol
            mov word ptr [edi], ax
            jmp L0052a969
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 7], al
            mov ecx, dword ptr [esi]
            push ecx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 6], al
            mov edx, dword ptr [esi]
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 5], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 4], al
            mov ecx, dword ptr [esi]
            push ecx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 3], al
            mov edx, dword ptr [esi]
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 2], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi + 1], al
            mov ecx, dword ptr [esi]
            push ecx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [edi], al
            jmp L0052a969
            mov ebp, 2
            jmp L0052a853
            mov ebp, 3
            jmp L0052a853
            mov ebp, 4
    L0052a853:
            test ebp, ebp
            jle L0052a969
    L0052a85b:
            mov edx, dword ptr [esi]
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [esp + 0x13], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov ecx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x12], al
            push ecx
            call BrFileGetChar
            mov edx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x11], al
            push edx
            call BrFileGetChar
            mov byte ptr [esp + 0x14], al
            add esp, 4
            fld dword ptr [esp + 0x10]
            fmul dword ptr [gMatchFloat_0058b848]
            call _ftol
            mov dword ptr [edi], eax
            add edi, 4
            dec ebp
            jne L0052a85b
            jmp L0052a969
            mov ebp, 2
            jmp L0052a8c6
            mov ebp, 3
            jmp L0052a8c6
            mov ebp, 4
    L0052a8c6:
            test ebp, ebp
            jle L0052a969
    L0052a8ce:
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov ecx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x13], al
            push ecx
            call BrFileGetChar
            mov edx, dword ptr [esi]
            add esp, 4
            mov byte ptr [esp + 0x12], al
            push edx
            call BrFileGetChar
            add esp, 4
            mov byte ptr [esp + 0x11], al
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            mov byte ptr [esp + 0x14], al
            add esp, 4
            mov ecx, dword ptr [esp + 0x10]
            mov dword ptr [edi], ecx
            add edi, 4
            dec ebp
            jne L0052a8ce
            jmp L0052a969
            mov edx, dword ptr [ebx + 0xc]
            push edi
            push edx
            push esi
            call L0052a610
            jmp L0052a969
            xor ebp, ebp
    L0052a927:
            mov eax, dword ptr [esi]
            push eax
            call BrFileGetChar
            add esp, 4
            test eax, eax
            je L0052a948
            cmp eax, -1
            je L0052a948
            mov byte ptr [esp + ebp + 0x1c], al
            inc ebp
            cmp ebp, 0xff
            jl L0052a927
    L0052a948:
            mov eax, dword ptr [esi + 0xc]
            mov byte ptr [esp + ebp + 0x1c], 0
            test eax, eax
            jne L0052a959
            mov eax, dword ptr [fw+0x438]
    L0052a959:
            lea ecx, [esp + 0x1c]
            push ecx
            push eax
            call BrResStrDup
            add esp, 8
    L0052a967:
            mov dword ptr [edi], eax
    L0052a969:
            mov edx, dword ptr [esp + 0x124]
            mov eax, dword ptr [esp + 0x18]
            inc eax
            add ebx, 0x10
            mov ecx, dword ptr [edx + 4]
            mov dword ptr [esp + 0x18], eax
            cmp eax, ecx
            jb L0052a63e
            pop ebp
            pop esi
            pop edi
    L0052a98a:
            mov eax, 1
            pop ebx
            add esp, 0x10c
            ret 0xc
    L0052a999:
            and eax, 0xffff
            add eax, -0xa
            cmp eax, 0xb
            ja L0052a683
            jmp dword ptr [eax*4 + 0x52aac4]
            mov eax, 8
            jmp L0052a685
            mov eax, 0x18
            jmp L0052a685
            mov eax, 0x19
            jmp L0052a685
            mov eax, 0x1d
            jmp L0052a685
            mov eax, 0x1e
            jmp L0052a685
            mov eax, 0x1f
            jmp L0052a685
    L0052a9ed:
            mov ecx, ebp
            and ecx, 0xffff
            lea eax, [ecx - 0xa]
            cmp eax, 0xb
            ja L0052a683
            jmp dword ptr [eax*4 + 0x52aaf4]
            mov eax, 6
            jmp L0052a685
            mov eax, 0x16
            jmp L0052a685
            mov eax, 0x17
            jmp L0052a685
            mov eax, 0x1a
            jmp L0052a685
            mov eax, 0x1b
            jmp L0052a685
            mov eax, 0x1c
            jmp L0052a685
            _emit 0xc4
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0xc4
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x20
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0x20
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0xd6
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x20
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0xcc
            _emit 0xa7
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0xc4
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x20
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x18
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x25
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0xa8
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x69
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x26
            _emit 0xa7
            _emit 0x52
            _emit 0x00
            _emit 0x79
            _emit 0xa7
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x40
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0x47
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0x4e
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0xb3
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0xba
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0xc1
            _emit 0xa8
            _emit 0x52
            _emit 0x00
            _emit 0xb1
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0xbb
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0xc5
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0xcf
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0xd9
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0xe3
            _emit 0xa9
            _emit 0x52
            _emit 0x00
            _emit 0x08
            _emit 0xaa
            _emit 0x52
            _emit 0x00
            _emit 0x12
            _emit 0xaa
            _emit 0x52
            _emit 0x00
            _emit 0x1c
            _emit 0xaa
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x83
            _emit 0xa6
            _emit 0x52
            _emit 0x00
            _emit 0x26
            _emit 0xaa
            _emit 0x52
            _emit 0x00
            _emit 0x30
            _emit 0xaa
            _emit 0x52
            _emit 0x00
            _emit 0x3a
            _emit 0xaa
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
