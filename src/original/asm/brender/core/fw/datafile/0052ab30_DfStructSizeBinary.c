/* Original assembly of DfStructSizeBinary. datafile.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052ab30
int C2_NAKED C2_HOOK_STDCALL DfStructSizeBinary(br_datafile* df, br_file_struct* str, void* base) {
    __asm {
    L0052ab30:
            push ecx
            mov eax, dword ptr [esp + 0xc]
            push ebx
            xor ebx, ebx
            push edi
            mov ecx, dword ptr [eax + 4]
            mov edi, dword ptr [eax + 8]
            cmp ecx, ebx
            mov dword ptr [esp + 8], ebx
            jbe L0052ac16
            push esi
            push ebp
            mov ebp, dword ptr [esp + 0x20]
    L0052ab51:
            mov eax, dword ptr [esp + 0x18]
            mov si, word ptr [edi]
            mov eax, dword ptr [eax + 8]
            sub eax, 0xb
            je L0052ac75
            dec eax
            je L0052ac1e
            mov eax, esi
            and eax, 0xffff
            cmp eax, 0xa
            je L0052ab81
            cmp eax, 0x12
            jle L0052ab8e
            cmp eax, 0x15
            jg L0052ab8e
    L0052ab81:
            push offset gMatchFloat_00667718
            call BrFailure
            add esp, 4
    L0052ab8e:
            mov eax, esi
    L0052ab90:
            and eax, 0xffff
            cmp eax, 0x1f
            ja L0052abf9
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x52ad1c]
            jmp dword ptr [ecx*4 + 0x52accc]
            add ebx, 2
            jmp L0052abf9
            add ebx, 4
            jmp L0052abf9
            add ebx, 8
            jmp L0052abf9
            add ebx, 0xc
            jmp L0052abf9
            add ebx, 0x10
            jmp L0052abf9
            test ebp, ebp
            je L0052abcd
            mov eax, dword ptr [edi + 4]
            add eax, ebp
            jmp L0052abcf
    L0052abcd:
            xor eax, eax
    L0052abcf:
            mov edx, dword ptr [edi + 0xc]
            push eax
            mov eax, dword ptr [esp + 0x1c]
            push edx
            push eax
            call L0052ab30
            add ebx, eax
            jmp L0052abf9
            mov eax, dword ptr [edi + 4]
            add eax, ebp
            mov eax, dword ptr [eax]
            test eax, eax
            je L0052abf8
            push eax
            call BrStrLen
            add esp, 4
            add ebx, eax
    L0052abf8:
            inc ebx
    L0052abf9:
            mov ecx, dword ptr [esp + 0x1c]
            mov eax, dword ptr [esp + 0x10]
            inc eax
            add edi, 0x10
            mov edx, dword ptr [ecx + 4]
            mov dword ptr [esp + 0x10], eax
            cmp eax, edx
            jb L0052ab51
            pop ebp
            pop esi
    L0052ac16:
            mov eax, ebx
            pop edi
            pop ebx
            pop ecx
            ret 0xc
    L0052ac1e:
            mov ecx, esi
            and ecx, 0xffff
            lea eax, [ecx - 0xa]
            cmp eax, 0xb
            ja L0052ab8e
            jmp dword ptr [eax*4 + 0x52ad3c]
            mov eax, 8
            jmp L0052ab90
            mov eax, 0x18
            jmp L0052ab90
            mov eax, 0x19
            jmp L0052ab90
            mov eax, 0x1d
            jmp L0052ab90
            mov eax, 0x1e
            jmp L0052ab90
            mov eax, 0x1f
            jmp L0052ab90
    L0052ac75:
            mov edx, esi
            and edx, 0xffff
            lea eax, [edx - 0xa]
            cmp eax, 0xb
            ja L0052ab8e
            jmp dword ptr [eax*4 + 0x52ad6c]
            mov eax, 6
            jmp L0052ab90
            mov eax, 0x16
            jmp L0052ab90
            mov eax, 0x17
            jmp L0052ab90
            mov eax, 0x1a
            jmp L0052ab90
            mov eax, 0x1b
            jmp L0052ab90
            mov eax, 0x1c
            jmp L0052ab90
            _emit 0xf8
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xa9
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xae
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xa9
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xae
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xb3
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xf8
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xa9
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xae
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xc2
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xe2
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xae
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xae
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xb3
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xb8
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xbd
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xb3
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xb8
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xbd
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xf9
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x01
            _emit 0x02
            _emit 0x02
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x05
            _emit 0x13
            _emit 0x13
            _emit 0x13
            _emit 0x06
            _emit 0x07
            _emit 0x08
            _emit 0x09
            _emit 0x0a
            _emit 0x0b
            _emit 0x13
            _emit 0x13
            _emit 0x13
            _emit 0x0c
            _emit 0x0c
            _emit 0x0c
            _emit 0x0c
            _emit 0x0d
            _emit 0x0e
            _emit 0x0f
            _emit 0x10
            _emit 0x11
            _emit 0x12
            _emit 0x39
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x43
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x4d
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x57
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x61
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x6b
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x9a
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0xa4
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0x8e
            _emit 0xab
            _emit 0x52
            _emit 0x00
            _emit 0xae
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0xb8
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0xc2
            _emit 0xac
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
