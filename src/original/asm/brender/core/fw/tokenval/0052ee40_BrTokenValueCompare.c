/* Original assembly of BrTokenValueCompare. tokenval.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0052ee40
br_boolean C2_NAKED C2_HOOK_CDECL BrTokenValueCompare(br_token_value* tv1, br_token_value* tv2) {
    __asm {
            push esi
            mov esi, dword ptr [esp + 8]
            push edi
            mov edi, dword ptr [esp + 0x10]
            test esi, esi
            jne L0052ee5a
            test edi, edi
            jne L0052ee5a
            mov eax, 1
            pop edi
            pop esi
            ret
    L0052ee5a:
            test esi, esi
            je L0052ef8b
            test edi, edi
            je L0052ef8b
            mov eax, dword ptr [esi]
            mov ecx, dword ptr [edi]
            cmp eax, ecx
            jne L0052ef8b
    L0052ee76:
            test eax, eax
            je L0052ef83
            push eax
            call BrTokenType
            add esp, 4
            dec eax
            cmp eax, 0x22
            ja L0052ef60
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x52efe8]
            jmp dword ptr [ecx*4 + 0x52ef90]
            mov edx, dword ptr [edi + 4]
            mov eax, dword ptr [esi + 4]
            push edx
            push eax
            call BrStrCmp
            add esp, 8
            test eax, eax
            jne L0052ef8b
            jmp L0052ef6a
            mov eax, dword ptr [esi + 4]
    L0052eec0:
            cmp dword ptr [eax], 0
            je L0052ef6a
            add eax, 4
            jmp L0052eec0
            mov ecx, dword ptr [edi + 4]
            mov edx, dword ptr [esi + 4]
            push 8
            push ecx
            push edx
            jmp L0052ef0c
            mov eax, dword ptr [edi + 4]
            mov ecx, dword ptr [esi + 4]
            push 0xc
            push eax
            push ecx
            jmp L0052ef0c
            push 0x10
            jmp L0052ef04
            mov ecx, dword ptr [edi + 4]
            mov edx, dword ptr [esi + 4]
            push 0x18
            push ecx
            push edx
            jmp L0052ef0c
            mov eax, dword ptr [edi + 4]
            mov ecx, dword ptr [esi + 4]
            push 0x30
            push eax
            push ecx
            jmp L0052ef0c
            push 0x40
    L0052ef04:
            mov edx, dword ptr [edi + 4]
            mov eax, dword ptr [esi + 4]
            push edx
            push eax
    L0052ef0c:
            call BrMemCmp
            add esp, 0xc
            test eax, eax
            jne L0052ef8b
            jmp L0052ef6a
            mov edx, dword ptr [esi + 4]
            mov eax, dword ptr [edi + 4]
            xor ecx, ecx
            test edx, edx
            sete cl
            xor edx, edx
            test eax, eax
            sete dl
            cmp ecx, edx
            jne L0052ef8b
            mov cl, byte ptr [esi + 4]
            mov dl, byte ptr [edi + 4]
            xor eax, eax
            test cl, cl
            sete al
            xor ecx, ecx
            test dl, dl
            sete cl
            cmp eax, ecx
            jne L0052ef8b
            xor edx, edx
            cmp word ptr [esi + 4], dx
            sete dl
            xor eax, eax
            cmp word ptr [edi + 4], ax
            sete al
            cmp edx, eax
            jne L0052ef8b
    L0052ef60:
            mov ecx, dword ptr [esi + 4]
            mov eax, dword ptr [edi + 4]
            cmp ecx, eax
            jne L0052ef8b
    L0052ef6a:
            mov eax, dword ptr [esi + 8]
            mov ecx, dword ptr [edi + 8]
            add esi, 8
            add edi, 8
            cmp eax, ecx
            je L0052ee76
            xor eax, eax
            pop edi
            pop esi
            ret
    L0052ef83:
            mov eax, 1
            pop edi
            pop esi
            ret
    L0052ef8b:
            pop edi
            xor eax, eax
            pop esi
            ret
            _emit 0x6a
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0x1a
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0x32
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0x4a
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0xce
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xda
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xe6
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xce
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xda
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xe6
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xce
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xda
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xe6
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xea
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xf6
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0x02
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0xea
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xf6
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0x02
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0xa0
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0xbd
            _emit 0xee
            _emit 0x52
            _emit 0x00
            _emit 0x60
            _emit 0xef
            _emit 0x52
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x15
            _emit 0x15
            _emit 0x02
            _emit 0x02
            _emit 0x03
            _emit 0x03
            _emit 0x15
            _emit 0x15
            _emit 0x15
            _emit 0x15
            _emit 0x15
            _emit 0x15
            _emit 0x15
            _emit 0x04
            _emit 0x05
            _emit 0x06
            _emit 0x07
            _emit 0x08
            _emit 0x09
            _emit 0x0a
            _emit 0x0b
            _emit 0x0c
            _emit 0x0d
            _emit 0x0e
            _emit 0x0f
            _emit 0x10
            _emit 0x11
            _emit 0x12
            _emit 0x13
            _emit 0x13
            _emit 0x14
            _emit 0x14
            _emit 0x14
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x8b
            _emit 0x44
            _emit 0x24
            _emit 0x08
            _emit 0x83
            _emit 0x38
            _emit 0x00
            _emit 0x74
            _emit 0x0a
            _emit 0x8b
            _emit 0x48
            _emit 0x08
            _emit 0x83
            _emit 0xc0
            _emit 0x08
            _emit 0x85
            _emit 0xc9
            _emit 0x75
            _emit 0xf6
            _emit 0x33
            _emit 0xc0
            _emit 0xc2
            _emit 0x08
            _emit 0x00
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
