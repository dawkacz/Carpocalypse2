/* Original assembly of KevKeyService. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00482f10
C2_NAKED tU32* C2_HOOK_FASTCALL KevKeyService(void) {
    __asm {
            push esi
            mov esi, dword ptr [gKeys_pressed]
            push edi
            xor edi, edi
            cmp esi, 0x6b
            _emit 0x89
        _emit 0x3d
        _emit 0xe0
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            mov dword ptr [gMatchData_0068c1e4], edi
            jb L00482f75
            cmp esi, 0x6b00
            ja L00482f61
            _emit 0x8b
        _emit 0x0d
        _emit 0x14
        _emit 0x72
        _emit 0x65
        _emit 0x00
            mov eax, esi
            and eax, 0xff
            cmp ecx, eax
            je L00482f51
            mov edx, esi
            shr edx, 8
            cmp ecx, edx
            jne L00482f61
            cmp ecx, eax
            jne L00482f56
    L00482f51:
            shr esi, 8
            jmp L00482f7b
    L00482f56:
            shr esi, 8
            cmp ecx, esi
            jne L00482f61
            mov esi, eax
            jmp L00482f7b
    L00482f61:
            _emit 0x89
        _emit 0x3d
        _emit 0xd4
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0x89
        _emit 0x3d
        _emit 0xd8
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            mov eax, 0x68c1e0
            pop edi
            pop esi
            ret
    L00482f75:
            _emit 0x89
        _emit 0x35
        _emit 0x14
        _emit 0x72
        _emit 0x65
        _emit 0x00
    L00482f7b:
            _emit 0x3b
        _emit 0x35
        _emit 0x10
        _emit 0x72
        _emit 0x65
        _emit 0x00
            je L00482fdf
            cmp esi, edi
            jbe L00482fdf
            _emit 0xa1
        _emit 0xd4
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            mov ecx, esi
            add eax, esi
            _emit 0xa3
        _emit 0xd4
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0xa1
        _emit 0xd8
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            shl ecx, 0xb
            add eax, ecx
            mov ecx, esi
            imul ecx, esi
            mov edx, eax
            shl edx, 4
            shr eax, 0x11
            add edx, eax
            _emit 0xa1
        _emit 0xdc
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0x89
        _emit 0x15
        _emit 0xd8
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            lea edx, [ecx + eax*8]
            shr eax, 0x1d
            add edx, eax
            _emit 0x89
        _emit 0x15
        _emit 0xdc
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            call PDGetTotalTime
            _emit 0xa3
        _emit 0x8c
        _emit 0xbe
        _emit 0x68
        _emit 0x00
            _emit 0x89
        _emit 0x35
        _emit 0x10
        _emit 0x72
        _emit 0x65
        _emit 0x00
            mov eax, 0x68c1e0
            pop edi
            pop esi
            ret
    L00482fdf:
            call PDGetTotalTime
            _emit 0x8b
        _emit 0x0d
        _emit 0x8c
        _emit 0xbe
        _emit 0x68
        _emit 0x00
            add ecx, 0x3e8
            cmp eax, ecx
            jbe L0048302b
            _emit 0x8b
        _emit 0x15
        _emit 0xd4
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0xa1
        _emit 0xd8
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0x8b
        _emit 0x0d
        _emit 0xdc
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0x89
        _emit 0x3d
        _emit 0xd8
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            shl edx, 0x15
            shr eax, 0xb
            add edx, eax
            mov dword ptr [gMatchData_0068c1e4], ecx
            _emit 0x89
        _emit 0x15
        _emit 0xe0
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0x89
        _emit 0x3d
        _emit 0xdc
        _emit 0xc1
        _emit 0x68
        _emit 0x00
            _emit 0x89
        _emit 0x3d
        _emit 0xd4
        _emit 0xc1
        _emit 0x68
        _emit 0x00
    L0048302b:
            _emit 0x89
        _emit 0x35
        _emit 0x10
        _emit 0x72
        _emit 0x65
        _emit 0x00
            pop edi
            mov eax, 0x68c1e0
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
