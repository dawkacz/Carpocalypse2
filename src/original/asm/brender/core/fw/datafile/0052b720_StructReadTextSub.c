/* Original assembly of StructReadTextSub. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052b720
br_uint_32 C2_NAKED C2_HOOK_STDCALL StructReadTextSub(br_datafile* df, br_file_struct* str, void* base) {
    __asm {
    L0052b720:
            sub esp, 0x14
            mov eax, dword ptr [esp + 0x1c]
            push ebx
            mov dword ptr [esp + 0x14], 0
            mov ecx, dword ptr [eax + 4]
            mov ebx, dword ptr [eax + 8]
            test ecx, ecx
            mov dword ptr [esp + 8], ebx
            jbe L0052bcbb
            push edi
            push esi
            push ebp
    L0052b745:
            mov edi, dword ptr [esp + 0x28]
            mov ebp, dword ptr [ebx + 4]
            mov edx, dword ptr [esp + 0x30]
            lea eax, [esp + 0x10]
            lea ecx, [esp + 0x1c]
            push eax
            push ecx
            push edi
            add ebp, edx
            call TextReadLine
            test eax, eax
            jne L0052b773
            push offset gMatchData_00667860
            call BrFailure
            add esp, 4
    L0052b773:
            mov ecx, dword ptr [esp + 0x1c]
            xor edx, edx
            mov dx, word ptr [ebx]
            mov eax, dword ptr [edx*4 + member_type_names]
            push eax
            push ecx
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052b7a3
            mov edx, dword ptr [esp + 0x1c]
            push edx
            push offset gMatchFloat_00667880
            call BrFailure
            add esp, 8
    L0052b7a3:
            mov eax, dword ptr [edi + 8]
            mov si, word ptr [ebx]
            sub eax, 0xb
            je L0052bd1b
            dec eax
            mov eax, esi
            je L0052bcc7
            and eax, 0xffff
            cmp eax, 0xa
            je L0052b7cf
            cmp eax, 0x12
            jle L0052b7dc
            cmp eax, 0x15
            jg L0052b7dc
    L0052b7cf:
            push offset gMatchFloat_00667718
            call BrFailure
            add esp, 4
    L0052b7dc:
            mov eax, esi
    L0052b7de:
            and eax, 0xffff
            cmp eax, 0x1f
            ja L0052bc99
            jmp dword ptr [eax*4 + 0x52bd74]
            mov edx, dword ptr [esp + 0x10]
            push 0
            push 0
            push edx
            call BrStrToL
            add esp, 0xc
            mov byte ptr [ebp], al
            jmp L0052bc99
            mov eax, dword ptr [esp + 0x10]
            push 0
            push 0
            push eax
            call BrStrToUL
            add esp, 0xc
            mov byte ptr [ebp], al
            jmp L0052bc99
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push 0
            push ecx
            call BrStrToL
            add esp, 0xc
            mov word ptr [ebp], ax
            jmp L0052bc99
            mov edx, dword ptr [esp + 0x10]
            push 0
            push 0
            push edx
            call BrStrToUL
            add esp, 0xc
            mov word ptr [ebp], ax
            jmp L0052bc99
            mov ecx, dword ptr [esp + 0x10]
            lea eax, [esp + 0x18]
            push 0
            push eax
            push ecx
            call BrStrToUL
            mov edx, dword ptr [esp + 0x24]
            mov esi, eax
            add esp, 0xc
            cmp byte ptr [edx], 0x2c
            je L0052b885
            push offset gMatchFloat_006678a0
            call BrFailure
            add esp, 4
    L0052b885:
            mov ecx, dword ptr [esp + 0x18]
            lea eax, [esp + 0x18]
            push 0
            inc ecx
            push eax
            push ecx
            call BrStrToUL
            mov edx, dword ptr [esp + 0x24]
            mov edi, eax
            add esp, 0xc
            cmp byte ptr [edx], 0x2c
            je L0052b8b2
            push offset gMatchFloat_006678b4
            call BrFailure
            add esp, 4
    L0052b8b2:
            mov ecx, dword ptr [esp + 0x18]
            lea eax, [esp + 0x18]
            push 0
            inc ecx
            push eax
            push ecx
            call BrStrToUL
            shl esi, 8
            or esi, edi
            add esp, 0xc
            shl esi, 8
            or esi, eax
            mov dword ptr [ebp], esi
            jmp L0052bc99
            mov edx, dword ptr [esp + 0x10]
            push 0
            push 0
            push edx
            call BrStrToL
            add esp, 0xc
            mov dword ptr [ebp], eax
            jmp L0052bc99
            mov eax, dword ptr [esp + 0x10]
            push 0
            push 0
            push eax
            call BrStrToUL
            add esp, 0xc
            mov dword ptr [ebp], eax
            jmp L0052bc99
            mov ecx, dword ptr [esp + 0x10]
            push 0
            push ecx
            call BrStrToD
            fmul qword ptr [gMatchDouble_0058b858]
            add esp, 8
            call _ftol
            mov dword ptr [ebp], eax
            jmp L0052bc99
            mov edx, dword ptr [esp + 0x10]
            push 0
            push edx
            call BrStrToD
            fmul qword ptr [gMatchDouble_0058b860]
            add esp, 8
            call _ftol
            mov word ptr [ebp], ax
            jmp L0052bc99
            mov eax, dword ptr [esp + 0x10]
            push 0
            push eax
            call BrStrToD
            fmul qword ptr [gMatchDouble_0058b858]
            add esp, 8
            call _ftol
            mov word ptr [ebp], ax
            jmp L0052bc99
            mov ecx, dword ptr [esp + 0x10]
            push 0x1680000
            push 0x10000
            push 0
            push ecx
            call BrStrToF
            fmul dword ptr [gMatchFloat_0058b848]
            add esp, 8
            call _ftol
            push eax
            call BrFixedMulDiv
            add esp, 0xc
            mov word ptr [ebp], ax
            jmp L0052bc99
            mov edx, dword ptr [esp + 0x10]
            push 0
            push edx
            call BrStrToF
            _emit 0xd9
        _emit 0x5d
        _emit 0x00
            add esp, 8
            jmp L0052bc99
            mov eax, dword ptr [esp + 0x10]
            push 0
            push eax
            call BrStrToD
            _emit 0xdd
        _emit 0x5d
        _emit 0x00
            add esp, 8
            jmp L0052bc99
            mov ecx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x10]
            xor edi, edi
            mov esi, dword ptr [ecx + 0xc]
            cmp dword ptr [esi], 0
            jbe L0052ba21
    L0052b9e9:
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + edi*8 + 4]
            mov dl, byte ptr [ebx]
            mov cl, byte ptr [eax]
            cmp cl, dl
            jne L0052ba06
            push ebx
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052ba0f
    L0052ba06:
            mov eax, dword ptr [esi]
            inc edi
            cmp edi, eax
            jb L0052b9e9
            jmp L0052ba21
    L0052ba0f:
            mov edx, dword ptr [esi + 4]
            mov ebx, dword ptr [esp + 0x14]
            mov eax, dword ptr [edx + edi*8]
            mov byte ptr [ebp], al
            jmp L0052bc99
    L0052ba21:
            push ebx
            push offset gMatchFloat_00667730
            call BrFailure
            mov ebx, dword ptr [esp + 0x1c]
            add esp, 8
            xor eax, eax
            mov byte ptr [ebp], al
            jmp L0052bc99
            mov eax, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x10]
            xor edi, edi
            mov esi, dword ptr [eax + 0xc]
            cmp dword ptr [esi], 0
            jbe L0052ba88
    L0052ba4f:
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [ecx + edi*8 + 4]
            mov cl, byte ptr [ebx]
            mov dl, byte ptr [eax]
            cmp dl, cl
            jne L0052ba6c
            push ebx
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052ba75
    L0052ba6c:
            mov eax, dword ptr [esi]
            inc edi
            cmp edi, eax
            jb L0052ba4f
            jmp L0052ba88
    L0052ba75:
            mov eax, dword ptr [esi + 4]
            mov ebx, dword ptr [esp + 0x14]
            mov edi, dword ptr [eax + edi*8]
            mov word ptr [ebp], di
            jmp L0052bc99
    L0052ba88:
            push ebx
            push offset gMatchFloat_00667730
            call BrFailure
            mov ebx, dword ptr [esp + 0x1c]
            add esp, 8
            xor edi, edi
            mov word ptr [ebp], di
            jmp L0052bc99
            mov ecx, dword ptr [esp + 0x14]
            mov ebx, dword ptr [esp + 0x10]
            xor edi, edi
            mov esi, dword ptr [ecx + 0xc]
            cmp dword ptr [esi], 0
            jbe L0052baef
    L0052bab7:
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edx + edi*8 + 4]
            mov dl, byte ptr [ebx]
            mov cl, byte ptr [eax]
            cmp cl, dl
            jne L0052bad4
            push ebx
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052badd
    L0052bad4:
            mov eax, dword ptr [esi]
            inc edi
            cmp edi, eax
            jb L0052bab7
            jmp L0052baef
    L0052badd:
            mov edx, dword ptr [esi + 4]
            mov ebx, dword ptr [esp + 0x14]
            mov edi, dword ptr [edx + edi*8]
            mov dword ptr [ebp], edi
            jmp L0052bc99
    L0052baef:
            push ebx
            push offset gMatchFloat_00667730
            call BrFailure
            mov ebx, dword ptr [esp + 0x1c]
            add esp, 8
            xor edi, edi
            mov dword ptr [ebp], edi
            jmp L0052bc99
            mov eax, 2
            jmp L0052bb1e
            mov eax, 3
            jmp L0052bb1e
            mov eax, 4
    L0052bb1e:
            test eax, eax
            jle L0052bc99
            mov ecx, dword ptr [esp + 0x10]
            mov esi, ebp
            mov edi, eax
    L0052bb2e:
            mov al, byte ptr [ecx]
            cmp al, 0x2c
            je L0052bb3c
            cmp al, 0x20
            je L0052bb3c
            cmp al, 9
            jne L0052bb43
    L0052bb3c:
            inc ecx
            mov dword ptr [esp + 0x10], ecx
            jmp L0052bb2e
    L0052bb43:
            cmp byte ptr [ecx], 0
            jne L0052bb59
            push offset gMatchFloat_006678c8
            call BrFailure
            mov ecx, dword ptr [esp + 0x14]
            add esp, 4
    L0052bb59:
            push 0
            push ecx
            call BrStrToF
            fmul dword ptr [gMatchFloat_0058b848]
            add esp, 8
            call _ftol
            mov dword ptr [esi], eax
            mov ecx, dword ptr [esp + 0x10]
            mov al, byte ptr [ecx]
            test al, al
            je L0052bb92
    L0052bb7b:
            cmp al, 0x2c
            je L0052bb92
            cmp al, 0x20
            je L0052bb92
            cmp al, 9
            je L0052bb92
            inc ecx
            mov dword ptr [esp + 0x10], ecx
            mov al, byte ptr [ecx]
            test al, al
            jne L0052bb7b
    L0052bb92:
            add esi, 4
            dec edi
            jne L0052bb2e
            jmp L0052bc99
            mov eax, 2
            jmp L0052bbb0
            mov eax, 3
            jmp L0052bbb0
            mov eax, 4
    L0052bbb0:
            test eax, eax
            jle L0052bc99
            mov ecx, dword ptr [esp + 0x10]
            mov esi, ebp
            mov edi, eax
    L0052bbc0:
            mov al, byte ptr [ecx]
            cmp al, 0x2c
            je L0052bbce
            cmp al, 0x20
            je L0052bbce
            cmp al, 9
            jne L0052bbd5
    L0052bbce:
            inc ecx
            mov dword ptr [esp + 0x10], ecx
            jmp L0052bbc0
    L0052bbd5:
            cmp byte ptr [ecx], 0
            jne L0052bbeb
            push offset gMatchFloat_006678dc
            call BrFailure
            mov ecx, dword ptr [esp + 0x14]
            add esp, 4
    L0052bbeb:
            push 0
            push ecx
            call BrStrToF
            _emit 0xd9
        _emit 0x1e
            mov ecx, dword ptr [esp + 0x18]
            add esp, 8
            mov al, byte ptr [ecx]
            test al, al
            je L0052bc19
    L0052bc02:
            cmp al, 0x2c
            je L0052bc19
            cmp al, 0x20
            je L0052bc19
            cmp al, 9
            je L0052bc19
            inc ecx
            mov dword ptr [esp + 0x10], ecx
            mov al, byte ptr [ecx]
            test al, al
            jne L0052bc02
    L0052bc19:
            add esi, 4
            dec edi
            jne L0052bbc0
            jmp L0052bc99
            mov eax, dword ptr [ebx + 0xc]
            mov edx, dword ptr [esp + 0x10]
            mov ecx, dword ptr [eax]
            push ecx
            push edx
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052bc4a
            mov eax, dword ptr [esp + 0x10]
            push eax
            push offset gMatchFloat_006678f0
            call BrFailure
            add esp, 8
    L0052bc4a:
            mov ecx, dword ptr [ebx + 0xc]
            push ebp
            push ecx
            push edi
            call L0052b720
            jmp L0052bc99
            mov edx, dword ptr [esp + 0x10]
            push offset gMatchString_00667910
            push edx
            call BrStrCmp
            add esp, 8
            test eax, eax
            je L0052bc92
            mov ecx, dword ptr [esp + 0x10]
            cmp byte ptr [ecx], 0x22
            jne L0052bc92
            mov eax, dword ptr [edi + 0xc]
            test eax, eax
            jne L0052bc82
            mov eax, dword ptr [fw+0x438]
    L0052bc82:
            inc ecx
            push ecx
            push eax
            call BrResStrDup
            add esp, 8
            mov dword ptr [ebp], eax
            jmp L0052bc99
    L0052bc92:
            mov dword ptr [ebp], 0
    L0052bc99:
            mov ecx, dword ptr [esp + 0x2c]
            mov eax, dword ptr [esp + 0x20]
            inc eax
            add ebx, 0x10
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x20], eax
            cmp eax, edx
            mov dword ptr [esp + 0x14], ebx
            jb L0052b745
            pop ebp
            pop esi
            pop edi
    L0052bcbb:
            mov eax, 1
            pop ebx
            add esp, 0x14
            ret 0xc
    L0052bcc7:
            and eax, 0xffff
            add eax, -0xa
            cmp eax, 0xb
            ja L0052b7dc
            jmp dword ptr [eax*4 + 0x52bdf4]
            mov eax, 8
            jmp L0052b7de
            mov eax, 0x18
            jmp L0052b7de
            mov eax, 0x19
            jmp L0052b7de
            mov eax, 0x1d
            jmp L0052b7de
            mov eax, 0x1e
            jmp L0052b7de
            mov eax, 0x1f
            jmp L0052b7de
    L0052bd1b:
            mov ecx, esi
            and ecx, 0xffff
            lea eax, [ecx - 0xa]
            cmp eax, 0xb
            ja L0052b7dc
            jmp dword ptr [eax*4 + 0x52be24]
            mov eax, 6
            jmp L0052b7de
            mov eax, 0x16
            jmp L0052b7de
            mov eax, 0x17
            jmp L0052b7de
            mov eax, 0x1a
            jmp L0052b7de
            mov eax, 0x1b
            jmp L0052b7de
            mov eax, 0x1c
            jmp L0052b7de
            mov edi, edi
            _emit 0xf3
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0x0c
            _emit 0xb8
            _emit 0x52
            _emit 0x00
            _emit 0x25
            _emit 0xb8
            _emit 0x52
            _emit 0x00
            _emit 0x3f
            _emit 0xb8
            _emit 0x52
            _emit 0x00
            _emit 0xd9
            _emit 0xb8
            _emit 0x52
            _emit 0x00
            _emit 0xf2
            _emit 0xb8
            _emit 0x52
            _emit 0x00
            _emit 0x0b
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0x73
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0xa9
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0xc0
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0xd7
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0x3d
            _emit 0xba
            _emit 0x52
            _emit 0x00
            _emit 0xa5
            _emit 0xba
            _emit 0x52
            _emit 0x00
            _emit 0x21
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x57
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x59
            _emit 0xb8
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x99
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x2d
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0x50
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0xa9
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0xa9
            _emit 0xb9
            _emit 0x52
            _emit 0x00
            _emit 0x0b
            _emit 0xbb
            _emit 0x52
            _emit 0x00
            _emit 0x12
            _emit 0xbb
            _emit 0x52
            _emit 0x00
            _emit 0x19
            _emit 0xbb
            _emit 0x52
            _emit 0x00
            _emit 0x9d
            _emit 0xbb
            _emit 0x52
            _emit 0x00
            _emit 0xa4
            _emit 0xbb
            _emit 0x52
            _emit 0x00
            _emit 0xab
            _emit 0xbb
            _emit 0x52
            _emit 0x00
            _emit 0xdf
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0xe9
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0xf3
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xfd
            _emit 0xbc
            _emit 0x52
            _emit 0x00
            _emit 0x07
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0x11
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0x36
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0x40
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0x4a
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0xdc
            _emit 0xb7
            _emit 0x52
            _emit 0x00
            _emit 0x54
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0x5e
            _emit 0xbd
            _emit 0x52
            _emit 0x00
            _emit 0x68
            _emit 0xbd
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
