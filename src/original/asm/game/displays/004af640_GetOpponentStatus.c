/* Original assembly of GetOpponentStatus. displays.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004af640
tOpponent_Status C2_NAKED C2_HOOK_FASTCALL GetOpponentStatus(tCar_spec* pCar) {
    __asm {
            xor eax, eax
            push esi
            mov ax, word ptr [ecx + 0x80]
            and al, 0
            cmp eax, 0x200
            jne L004af687
            mov esi, dword ptr [gProgram_state+0x1c20]
            xor eax, eax
            mov edx, offset gProgram_state+0x1d28
    L004af660:
            cmp eax, esi
            jge L004af6c2
            cmp dword ptr [edx], ecx
            je L004af671
            inc eax
            add edx, 0x1a4
            jmp L004af660
    L004af671:
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea eax, [edx + edx*2]
            lea eax, [eax + eax*4]
            lea eax, [eax*4 + gProgram_state+0x1d20]
            jmp L004af6c4
    L004af687:
            cmp eax, 0x300
            jne L004af6c2
            mov esi, dword ptr [gNumber_of_cops_before_faffage]
            xor eax, eax
            mov edx, offset gProgram_state+0x4e60
    L004af69b:
            cmp eax, esi
            jge L004af6c2
            cmp dword ptr [edx], ecx
            je L004af6ac
            inc eax
            add edx, 0x1a4
            jmp L004af69b
    L004af6ac:
            mov edx, eax
            shl edx, 3
            sub edx, eax
            lea eax, [edx + edx*2]
            lea edx, [eax + eax*4]
            lea eax, [edx*4 + gProgram_state+0x4e58]
            jmp L004af6c4
    L004af6c2:
            xor eax, eax
    L004af6c4:
            mov edx, dword ptr [ecx + 0x1d4]
            test edx, edx
            je L004af6d5
            mov eax, 8
            pop esi
            ret
    L004af6d5:
            mov ecx, dword ptr [gCountdown]
            test ecx, ecx
            je L004af6e6
            mov eax, 6
            pop esi
            ret
    L004af6e6:
            mov ecx, dword ptr [gTime_stamp_for_this_munging]
            mov edx, dword ptr [eax + 0x5c]
            cmp ecx, edx
            jae L004af6fa
            mov eax, 7
            pop esi
            ret
    L004af6fa:
            mov ecx, dword ptr [eax + 0xbc]
            test ecx, ecx
            je L004af711
            cmp dword ptr [eax + 4], 4
            je L004af711
            mov eax, 5
            pop esi
            ret
    L004af711:
            mov eax, dword ptr [eax + 4]
            dec eax
            cmp eax, 6
            ja L004af73a
            jmp dword ptr [eax*4 + 0x4af744]
            xor eax, eax
            pop esi
            ret
            mov eax, 1
            pop esi
            ret
            mov eax, 2
            pop esi
            ret
            mov eax, 4
            pop esi
            ret
    L004af73a:
            mov eax, 3
            pop esi
            ret
            lea ecx, [ecx]
            _emit 0x21
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0x25
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0x2c
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0x3a
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0x3a
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0x3a
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0x33
            _emit 0xf7
            _emit 0x4a
            _emit 0x00
            _emit 0xc3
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
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0xc3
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
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x83
            _emit 0xec
            _emit 0x08
            _emit 0x53
            _emit 0x56
            _emit 0x57
            _emit 0x8b
            _emit 0xf9
            _emit 0x8b
            _emit 0x0d
            _emit 0x90
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0xf6
            _emit 0xc5
            _emit 0x04
            _emit 0x74
            _emit 0x3e
            _emit 0x0f
            _emit 0xbf
            _emit 0x15
            _emit 0x88
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0xb9
            _emit 0xa0
            _emit 0xd8
            _emit 0x75
            _emit 0x00
            _emit 0xe8
            _emit 0x3c
            _emit 0xf2
            _emit 0xff
            _emit 0xff
            _emit 0x8b
            _emit 0x0d
            _emit 0xa8
            _emit 0xd8
            _emit 0x75
            _emit 0x00
            _emit 0x50
            _emit 0x81
            _emit 0xc1
            _emit 0xec
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x0f
            _emit 0xbf
            _emit 0x05
            _emit 0x88
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0x50
            _emit 0x51
            _emit 0x68
            _emit 0x1c
            _emit 0xba
            _emit 0x65
            _emit 0x00
            _emit 0x57
            _emit 0xe8
            _emit 0x1b
            _emit 0x66
            _emit 0x0c
            _emit 0x00
            _emit 0x83
            _emit 0xc4
            _emit 0x14
            _emit 0x33
            _emit 0xc0
            _emit 0x5f
            _emit 0x5e
            _emit 0x5b
            _emit 0x83
            _emit 0xc4
            _emit 0x08
            _emit 0xc3
            _emit 0xa1
            _emit 0x5c
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0x33
            _emit 0xd2
            _emit 0x3b
            _emit 0xc2
            _emit 0x0f
            _emit 0x84
            _emit 0xb9
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0x1d
            _emit 0xb8
            _emit 0xef
            _emit 0x79
            _emit 0x00
            _emit 0x89
            _emit 0x54
            _emit 0x24
            _emit 0x10
            _emit 0x89
            _emit 0x5c
            _emit 0x24
            _emit 0x0c
            _emit 0x81
            _emit 0xe1
            _emit 0xff
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xdf
            _emit 0x6c
            _emit 0x24
            _emit 0x0c
            _emit 0x05
            _emit 0xd0
            _emit 0x07
            _emit 0x00
            _emit 0x00
            _emit 0x89
            _emit 0x54
            _emit 0x24
            _emit 0x10
            _emit 0x89
            _emit 0x44
            _emit 0x24
            _emit 0x0c
            _emit 0x8d
            _emit 0x04
            _emit 0x49
            _emit 0xdf
            _emit 0x6c
            _emit 0x24
            _emit 0x0c
            _emit 0x8d
            _emit 0x04
            _emit 0x80
            _emit 0x89
            _emit 0x54
            _emit 0x24
            _emit 0x10
            _emit 0x33
            _emit 0xf6
            _emit 0x8d
            _emit 0x04
            _emit 0x80
            _emit 0x8d
            _emit 0x04
            _emit 0x80
            _emit 0x8d
            _emit 0x84
            _emit 0x00
            _emit 0x12
            _emit 0xfd
            _emit 0xff
            _emit 0xff
            _emit 0x89
            _emit 0x44
            _emit 0x24
            _emit 0x0c
            _emit 0xa1
            _emit 0xa8
            _emit 0xd8
            _emit 0x75
            _emit 0x00
            _emit 0xda
            _emit 0x44
            _emit 0x24
            _emit 0x0c
            _emit 0x8b
            _emit 0x40
            _emit 0x08
            _emit 0xd9
            _emit 0x40
            _emit 0x04
            _emit 0xd8
            _emit 0x0d
            _emit 0xf0
            _emit 0xa5
            _emit 0x58
            _emit 0x00
            _emit 0xde
            _emit 0xe9
            _emit 0xde
            _emit 0xd9
            _emit 0xdf
            _emit 0xe0
            _emit 0xf6
            _emit 0xc4
            _emit 0x01
            _emit 0x74
            _emit 0x05
            _emit 0xbe
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x3b
            _emit 0xf2
            _emit 0xb8
            _emit 0x14
            _emit 0xba
            _emit 0x65
            _emit 0x00
            _emit 0x75
            _emit 0x05
            _emit 0xb8
            _emit 0x08
            _emit 0xba
            _emit 0x65
            _emit 0x00
            _emit 0x0f
            _emit 0xbf
            _emit 0x15
            _emit 0x88
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0x51
            _emit 0x50
            _emit 0xb9
            _emit 0xa0
            _emit 0xd8
            _emit 0x75
            _emit 0x00
            _emit 0xe8
            _emit 0x74
            _emit 0xf1
            _emit 0xff
            _emit 0xff
            _emit 0x0f
            _emit 0xbf
            _emit 0x0d
            _emit 0x88
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0x8b
            _emit 0x15
            _emit 0xa8
            _emit 0xd8
            _emit 0x75
            _emit 0x00
            _emit 0x50
            _emit 0x81
            _emit 0xc2
            _emit 0xec
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x51
            _emit 0x52
            _emit 0x68
            _emit 0xe0
            _emit 0xb9
            _emit 0x65
            _emit 0x00
            _emit 0x57
            _emit 0xe8
            _emit 0x53
            _emit 0x65
            _emit 0x0c
            _emit 0x00
            _emit 0x83
            _emit 0xc4
            _emit 0x1c
            _emit 0x33
            _emit 0xc0
            _emit 0x5f
            _emit 0x5e
            _emit 0x5b
            _emit 0x83
            _emit 0xc4
            _emit 0x08
            _emit 0xc3
            _emit 0x0f
            _emit 0xbf
            _emit 0x05
            _emit 0x88
            _emit 0xd9
            _emit 0x75
            _emit 0x00
            _emit 0x8b
            _emit 0x0d
            _emit 0xa8
            _emit 0xd8
            _emit 0x75
            _emit 0x00
            _emit 0x50
            _emit 0x81
            _emit 0xc1
            _emit 0xec
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x51
            _emit 0x68
            _emit 0xcc
            _emit 0xb9
            _emit 0x65
            _emit 0x00
            _emit 0x57
            _emit 0xe8
            _emit 0x27
            _emit 0x65
            _emit 0x0c
            _emit 0x00
            _emit 0x83
            _emit 0xc4
            _emit 0x10
            _emit 0x33
            _emit 0xc0
            _emit 0x5f
            _emit 0x5e
            _emit 0x5b
            _emit 0x83
            _emit 0xc4
            _emit 0x08
            _emit 0xc3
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
