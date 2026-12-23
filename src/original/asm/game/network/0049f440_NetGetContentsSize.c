/* Original assembly of NetGetContentsSize. network.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0049f440
int C2_NAKED C2_HOOK_FASTCALL NetGetContentsSize(tU8 pType, int pOption) {
    __asm {
            sub esp, 0x104
            mov byte ptr [esp], cl
            push esi
            mov eax, dword ptr [esp + 4]
            and eax, 0xff
            cmp eax, 0x33
            ja L0049f53a
            jmp dword ptr [eax*4 + 0x49f580]
            mov esi, 0x7c
            jmp L0049f545
            mov esi, 0xd8
            jmp L0049f545
            mov esi, 0xe4
            jmp L0049f545
            mov esi, 0xf6
            jmp L0049f545
            lea esi, [edx + 4]
            jmp L0049f545
            mov esi, 0x82
            jmp L0049f545
            sub edx, 0
            je L0049f4c1
            dec edx
            je L0049f4b7
            dec edx
            jne L0049f541
            mov esi, 0x3c
            jmp L0049f545
    L0049f4b7:
            mov esi, 0x24
            jmp L0049f545
    L0049f4c1:
            mov esi, 0x18
            jmp L0049f545
            mov esi, 0x40
            jmp L0049f545
            mov esi, 0x68
            jmp L0049f545
            mov esi, 2
            jmp L0049f545
            mov esi, 0xf8
            jmp L0049f545
            mov esi, 0x94
            jmp L0049f545
            mov esi, 0x38
            jmp L0049f545
            mov esi, 0x64
            jmp L0049f545
            mov esi, 0x1c
            jmp L0049f545
            mov esi, 0x30
            jmp L0049f545
            mov esi, 0x10
            jmp L0049f545
            mov esi, 0x3c
            jmp L0049f545
            mov esi, 0xc
            jmp L0049f545
            mov esi, 0x14
            jmp L0049f545
            lea esi, [edx + 0xc]
            jmp L0049f545
            mov esi, 8
            jmp L0049f545
            mov esi, edx
            jmp L0049f545
            mov esi, 0x20
            jmp L0049f545
    L0049f53a:
            mov esi, 4
            jmp L0049f545
    L0049f541:
            mov esi, dword ptr [esp + 4]
    L0049f545:
            mov ecx, esi
            and ecx, 1
            add esi, ecx
            cmp esi, 0xff
            jbe L0049f576
            push eax
            lea edx, [esp + 0xc]
            push offset gMatchString_0065a2bc
            push edx
            call sprintf
            add esp, 0xc
            lea eax, [esp + 8]
            push eax
            push 0x72
            call FatalError
            add esp, 8
    L0049f576:
            mov eax, esi
            pop esi
            add esp, 0x104
            ret
            _emit 0xd6
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x64
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x6e
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x78
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x3a
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x8c
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xd6
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xdd
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xd6
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xd6
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x3a
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x82
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x94
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xd6
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x07
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x2f
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x2f
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x1c
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x15
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0xeb
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x15
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x9e
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xc1
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xc8
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xcf
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xe4
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x1c
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x00
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0xeb
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0xf2
            _emit 0xf4
            _emit 0x49
            _emit 0x00
            _emit 0x15
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x00
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x00
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x07
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x2f
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x0e
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x2f
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x2f
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x15
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x1c
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x23
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x28
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x3a
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x2f
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0x33
            _emit 0xf5
            _emit 0x49
            _emit 0x00
            _emit 0xf9
            _emit 0xf4
            _emit 0x49
            _emit 0x00
    }
}
