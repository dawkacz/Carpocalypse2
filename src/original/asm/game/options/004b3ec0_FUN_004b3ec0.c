/* Original assembly of FUN_004b3ec0. options.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004b3ec0
void C2_NAKED C2_HOOK_FASTCALL FUN_004b3ec0(void) {
    __asm {
            mov ecx, dword ptr [gUNK_0065bd80]
            cmp ecx, 2
            jl L004b3ecc
            inc ecx
    L004b3ecc:
            call SetCarSimplificationLevel
            mov eax, dword ptr [gUNK_0065bda0]
            sub eax, 0
            je L004b3eec
            dec eax
            je L004b3ee5
            dec eax
            jne L004b3ef6
            xor ecx, ecx
            jmp L004b3ef1
    L004b3ee5:
            mov ecx, 1
            jmp L004b3ef1
    L004b3eec:
            mov ecx, 2
    L004b3ef1:
            call SetCarTexturingLevel
    L004b3ef6:
            mov eax, dword ptr [gUNK_0065bdc0]
            sub eax, 0
            je L004b3f11
            dec eax
            je L004b3f0a
            dec eax
            jne L004b3f1b
            xor ecx, ecx
            jmp L004b3f16
    L004b3f0a:
            mov ecx, 1
            jmp L004b3f16
    L004b3f11:
            mov ecx, 3
    L004b3f16:
            call SetShadowLevel
    L004b3f1b:
            mov eax, dword ptr [gUNK_0065bde0]
            sub eax, 0
            je L004b3f36
            dec eax
            je L004b3f2f
            dec eax
            jne L004b3f40
            xor ecx, ecx
            jmp L004b3f3b
    L004b3f2f:
            mov ecx, 1
            jmp L004b3f3b
    L004b3f36:
            mov ecx, 2
    L004b3f3b:
            call SetWallTexturingLevel
    L004b3f40:
            mov eax, dword ptr [gUNK_0065be00]
            sub eax, 0
            je L004b3f53
            sub eax, 2
            jne L004b3f5d
            xor ecx, ecx
            jmp L004b3f58
    L004b3f53:
            mov ecx, 1
    L004b3f58:
            call SetRoadTexturingLevel
    L004b3f5d:
            fild dword ptr [gUNK_0065be20]
            push ecx
            fmul dword ptr [gUNK_0058a6f4]
            fsubr dword ptr [gUNK_0058a6e0]
            _emit 0xd9
        _emit 0x1c
        _emit 0x24
            call SetYon
            mov eax, dword ptr [gUNK_0065be40]
            cmp eax, 3
            ja L004b3fa8
            jmp dword ptr [eax*4 + 0x4b4004]
            push 0x3f800000
            jmp L004b3fa3
            push 0x3f000000
            jmp L004b3fa3
            push 0x3e800000
            jmp L004b3fa3
            push 0x3e000000
    L004b3fa3:
            call SetYonFactor
    L004b3fa8:
            mov eax, dword ptr [gUNK_0065be60]
            mov ecx, 1
            sub ecx, eax
            call SetSkyTextureOn
            mov edx, dword ptr [gUNK_0065be80]
            mov ecx, 1
            sub ecx, edx
            call SetDepthCueingOn
            mov eax, dword ptr [gUNK_0065bea0]
            mov ecx, 1
            sub ecx, eax
            call SetAccessoryRendering
            mov edx, dword ptr [gUNK_0065bec0]
            mov ecx, 1
            sub ecx, edx
            call SetSmokeOn
            mov eax, dword ptr [gUNK_0065bee0]
            mov ecx, 2
            sub ecx, eax
            call SetSoundDetailLevel
            jmp SaveOptions
            _emit 0x89
            _emit 0x3f
            _emit 0x4b
            _emit 0x00
            _emit 0x90
            _emit 0x3f
            _emit 0x4b
            _emit 0x00
            _emit 0x97
            _emit 0x3f
            _emit 0x4b
            _emit 0x00
            _emit 0x9e
            _emit 0x3f
            _emit 0x4b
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
