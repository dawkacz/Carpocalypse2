/* Original assembly of BrStringToTokenValue. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052e9f0
br_error C2_NAKED C2_HOOK_CDECL BrStringToTokenValue(br_token_value* buffer, br_size_t buffer_size, char* str) {
    __asm {
            sub esp, 0x28
            push ebx
            push ebp
            push esi
            push edi
            push 4
            push 0x667e60
            call BrLexerAllocate
            mov edi, eax
            xor ebx, ebx
            add esp, 8
            cmp edi, ebx
            jne L0052ea1b
            mov eax, 0x1003
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret
    L0052ea1b:
            mov eax, dword ptr [esp + 0x44]
            push ebx
            push eax
            push edi
            call BrLexerPushString
            add esp, 0xc
            mov esi, eax
            cmp esi, ebx
            push edi
            je L0052ea43
            call BrLexerFree
            add esp, 4
            mov eax, esi
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret
    L0052ea43:
            call dword ptr [edi + 0x18]
            mov eax, dword ptr [esp + 0x40]
            mov esi, dword ptr [esp + 0x3c]
            cmp eax, 8
            jb L0052ed64
            lea ebp, [eax - 8]
            mov eax, dword ptr [edi + 4]
            cmp eax, ebx
            je L0052ed5f
    L0052ea65:
            cmp eax, 0x2c
            jne L0052ea74
    L0052ea6a:
            push edi
            call dword ptr [edi + 0x18]
            cmp dword ptr [edi + 4], 0x2c
            je L0052ea6a
    L0052ea74:
            cmp dword ptr [edi + 4], 2
            jne L0052ed5f
            cmp ebp, 8
            jbe L0052ed5f
            mov ecx, dword ptr [edi + 8]
            push 0x27
            lea edx, [esp + 0x14]
            push ecx
            push edx
            mov byte ptr [esp + 0x43], bl
            call BrStrNCpy
            add esp, 0xc
            push edi
            call dword ptr [edi + 0x18]
            cmp byte ptr [esp + 0x11], bl
            jne L0052eafd
            mov al, byte ptr [esp + 0x10]
            cmp al, 0x77
            je L0052eaeb
            cmp al, 0x57
            je L0052eaeb
            cmp al, 0x68
            je L0052eadf
            cmp al, 0x48
            je L0052eadf
            cmp al, 0x62
            je L0052ead3
            cmp al, 0x42
            je L0052ead3
            cmp al, 0x6d
            je L0052eacc
            cmp al, 0x4d
            jne L0052eafd
    L0052eacc:
            push offset gMatchString_00667f1c
            jmp L0052eaf0
    L0052ead3:
            lea ecx, [esp + 0x10]
            push offset gMatchString_00667f10
            push ecx
            jmp L0052eaf5
    L0052eadf:
            lea edx, [esp + 0x10]
            push offset gMatchString_00667f08
            push edx
            jmp L0052eaf5
    L0052eaeb:
            push offset gMatchString_00667f00
    L0052eaf0:
            lea eax, [esp + 0x14]
            push eax
    L0052eaf5:
            call BrStrCpy
            add esp, 8
    L0052eafd:
            mov dword ptr [esi], ebx
            mov eax, dword ptr [edi + 4]
            cmp eax, 0x3a
            je L0052eb43
            cmp eax, 0x3d
            je L0052eb43
            push 2
            lea ecx, [esp + 0x14]
            push 0x667ee0
            lea edx, [esp + 0x4c]
            push ecx
            push edx
            call BrTokenFindType
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L0052ed3c
            cmp dword ptr [esp + 0x44], 2
            jne L0052ed3c
            mov dword ptr [esi + 4], 0x81
            jmp L0052ed3c
    L0052eb43:
            push edi
            call dword ptr [edi + 0x18]
            mov eax, dword ptr [edi + 4]
            add eax, -2
            cmp eax, 0x7f
            ja L0052ed2c
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x52ed90]
            jmp dword ptr [ecx*4 + 0x52ed78]
            push 2
            lea edx, [esp + 0x14]
            push 0x667e88
            lea eax, [esp + 0x4c]
            push edx
            push eax
            call BrTokenFindType
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L0052ed38
            mov eax, dword ptr [esp + 0x44]
            sub eax, 0xb
            je L0052eba0
            dec eax
            jne L0052ed38
            fld dword ptr [edi + 8]
            fstp dword ptr [esi + 4]
            jmp L0052ed38
    L0052eba0:
            fld dword ptr [edi + 8]
            fmul dword ptr [gMatchFloat_0058b868]
            call _ftol
            mov dword ptr [esi + 4], eax
            jmp L0052ed38
            cmp dword ptr [edi + 8], ebx
            jl L0052ebce
            push 9
            lea ecx, [esp + 0x14]
            push 0x667e90
            lea edx, [esp + 0x4c]
            push ecx
            push edx
            jmp L0052ebdf
    L0052ebce:
            push 6
            lea eax, [esp + 0x14]
            push 0x667eb8
            lea ecx, [esp + 0x4c]
            push eax
            push ecx
    L0052ebdf:
            call BrTokenFindType
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L0052ed38
            mov edx, dword ptr [esp + 0x44]
            lea eax, [edx - 2]
            cmp eax, 0xa
            ja L0052ed38
            jmp dword ptr [eax*4 + 0x52ee10]
            mov eax, dword ptr [edi + 8]
            mov dword ptr [esi + 4], eax
            jmp L0052ed38
            mov ecx, dword ptr [edi + 8]
            mov dword ptr [esi + 4], ecx
            jmp L0052ed38
            mov dx, word ptr [edi + 8]
            mov word ptr [esi + 4], dx
            jmp L0052ed38
            mov ax, word ptr [edi + 8]
            mov word ptr [esi + 4], ax
            jmp L0052ed38
            mov cl, byte ptr [edi + 8]
            mov byte ptr [esi + 4], cl
            jmp L0052ed38
            mov dl, byte ptr [edi + 8]
            mov byte ptr [esi + 4], dl
            jmp L0052ed38
            fild dword ptr [edi + 8]
            fstp dword ptr [esi + 4]
            jmp L0052ed38
            mov eax, dword ptr [edi + 8]
            shl eax, 0x10
            mov dword ptr [esi + 4], eax
            jmp L0052ed38
            mov eax, dword ptr [edi + 8]
            xor ecx, ecx
            cmp eax, ebx
            setne cl
            mov dword ptr [esi + 4], ecx
            jmp L0052ed38
            push 1
            lea edx, [esp + 0x14]
            push 0x667ed0
            lea eax, [esp + 0x4c]
            push edx
            push eax
            call BrTokenFindType
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L0052ed38
            mov ecx, dword ptr [edi + 8]
            push ecx
            call BrTokenFind
            add esp, 4
            cmp eax, ebx
            mov dword ptr [esi + 4], eax
            jne L0052ed38
            mov dword ptr [esi], ebx
            jmp L0052ed38
            push 1
            lea edx, [esp + 0x14]
            push 0x667ed4
            lea eax, [esp + 0x4c]
            push edx
            push eax
            call BrTokenFindType
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L0052ed38
            mov eax, dword ptr [edi + 4]
            xor ecx, ecx
            cmp eax, 0x81
            sete cl
            mov dword ptr [esi + 4], ecx
            jmp L0052ed38
            push 2
            lea edx, [esp + 0x14]
            push 0x667ed8
            lea eax, [esp + 0x4c]
            push edx
            push eax
            call BrTokenFindType
            cmp eax, ebx
            mov dword ptr [esi], eax
            je L0052ed38
            mov ecx, dword ptr [edi + 8]
            push ecx
            call BrStrLen
            add esp, 4
            inc eax
            cmp eax, ebp
            jle L0052ed13
            mov dword ptr [esi], ebx
            jmp L0052ed38
    L0052ed13:
            sub ebp, eax
            push eax
            lea ecx, [ebp + esi]
            mov dword ptr [esi + 4], ecx
            mov edx, dword ptr [edi + 8]
            push edx
            push ecx
            call BrMemCpy
            add esp, 0xc
            jmp L0052ed38
    L0052ed2c:
            push offset gMatchFloat_00667f24
            push edi
            call dword ptr [edi + 0x2c]
            add esp, 8
    L0052ed38:
            push edi
            call dword ptr [edi + 0x18]
    L0052ed3c:
            cmp dword ptr [esi], ebx
            je L0052ed48
            add esi, 8
            sub ebp, 8
            jmp L0052ed54
    L0052ed48:
            push offset gMatchString_00667f38
            push edi
            call dword ptr [edi + 0x2c]
            add esp, 8
    L0052ed54:
            mov eax, dword ptr [edi + 4]
            cmp eax, ebx
            jne L0052ea65
    L0052ed5f:
            mov dword ptr [esi], ebx
            mov dword ptr [esi + 4], ebx
    L0052ed64:
            push edi
            call BrLexerFree
            add esp, 4
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x28
            ret
            nop
            _emit 0x76
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0xe2
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0xb6
            _emit 0xeb
            _emit 0x52
            _emit 0x00
            _emit 0x65
            _emit 0xeb
            _emit 0x52
            _emit 0x00
            _emit 0xb4
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x2c
            _emit 0xed
            _emit 0x52
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x02
            _emit 0x03
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x05
            _emit 0x04
            _emit 0x04
            _emit 0x64
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x38
            _emit 0xed
            _emit 0x52
            _emit 0x00
            _emit 0x38
            _emit 0xed
            _emit 0x52
            _emit 0x00
            _emit 0x35
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x40
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x1b
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x28
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x05
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x10
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x56
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x4b
            _emit 0xec
            _emit 0x52
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
}
