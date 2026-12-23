/* Original assembly of FUN_00438e50. flap.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00438e50
void C2_NAKED C2_HOOK_FASTCALL FUN_00438e50(void) {
    __asm {
            mov eax, dword ptr [gINT_0067be8c]
            mov ecx, 5
            cdq
            idiv ecx
            sub esp, 0xc
            push esi
            cmp edx, 4
            ja L00438fd5
            jmp dword ptr [edx*4 + 0x438fe8]
            mov ecx, dword ptr [gCar_to_view]
            mov dword ptr [esp + 4], 0
            push 0
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x34]
            fstp dword ptr [esp + 0xc]
            mov eax, dword ptr [ecx + 0x18d4]
            fld dword ptr [eax + 0x14c]
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx + 0x38]
            lea edx, [esp + 8]
            push eax
            push edx
            push 0
            push 0
            mov edx, 0xe002
            jmp L00438fd0
            mov ecx, dword ptr [gCar_to_view]
            mov dword ptr [esp + 4], 0
            push 0
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x28]
            fstp dword ptr [esp + 0xc]
            mov edx, dword ptr [ecx + 0x18d4]
            fld dword ptr [edx + 0x14c]
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x38]
            lea eax, [esp + 8]
            push edx
            push eax
            push 0
            push 0
            mov edx, 0x1ffe
            jmp L00438fd0
            mov ecx, dword ptr [gCar_to_view]
            push 0
            mov edx, dword ptr [ecx + 8]
            fld dword ptr [edx + 0x24]
            fstp dword ptr [esp + 8]
            mov dword ptr [esp + 0xc], 0
            mov eax, dword ptr [ecx + 0x18d4]
            fld dword ptr [eax + 0x14c]
            fstp dword ptr [esp + 0x10]
            mov edx, dword ptr [ecx + 8]
            mov eax, dword ptr [edx + 0x38]
            lea edx, [esp + 8]
            push eax
            push edx
            push 0
            push 0xe002
            xor edx, edx
            jmp L00438fd0
            mov ecx, dword ptr [gCar_to_view]
            push 0
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x30]
            fstp dword ptr [esp + 8]
            mov dword ptr [esp + 0xc], 0
            mov edx, dword ptr [ecx + 0x18d4]
            fld dword ptr [edx + 0x14c]
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 8]
            mov edx, dword ptr [eax + 0x38]
            lea eax, [esp + 8]
            push edx
            push eax
            push 0
            push 0x1ffe
            xor edx, edx
            jmp L00438fd0
            mov ecx, dword ptr [gCar_to_view]
            push 0
            lea esi, [esp + 8]
            xor edx, edx
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x30]
            fadd dword ptr [eax + 0x24]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 8]
            mov eax, dword ptr [ecx + 8]
            fld dword ptr [eax + 0x34]
            fadd dword ptr [eax + 0x28]
            fmul dword ptr [gFLOAT_00589a2c]
            fstp dword ptr [esp + 0xc]
            mov eax, dword ptr [ecx + 0x18d4]
            fld dword ptr [eax + 0x150]
            fstp dword ptr [esp + 0x10]
            mov eax, dword ptr [ecx + 8]
            mov eax, dword ptr [eax + 0x2c]
            push eax
            push esi
            push 0x1ffe
            push edx
    L00438fd0:
            call BendCar
    L00438fd5:
            mov eax, dword ptr [gINT_0067be8c]
            pop esi
            inc eax
            mov dword ptr [gINT_0067be8c], eax
            add esp, 0xc
            ret
            lea ecx, [ecx]
            _emit 0x71
            _emit 0x8e
            _emit 0x43
            _emit 0x00
            _emit 0xb5
            _emit 0x8e
            _emit 0x43
            _emit 0x00
            _emit 0xf9
            _emit 0x8e
            _emit 0x43
            _emit 0x00
            _emit 0x3d
            _emit 0x8f
            _emit 0x43
            _emit 0x00
            _emit 0x7e
            _emit 0x8f
            _emit 0x43
            _emit 0x00
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x83
            _emit 0xec
            _emit 0x20
            _emit 0x53
            _emit 0x56
            _emit 0x57
            _emit 0x8b
            _emit 0x3d
            _emit 0x54
            _emit 0x5f
            _emit 0x65
            _emit 0x00
            _emit 0xbe
            _emit 0xa0
            _emit 0xba
            _emit 0x67
            _emit 0x00
            _emit 0x8b
            _emit 0x87
            _emit 0xd4
            _emit 0x18
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0x90
            _emit 0x78
            _emit 0x05
            _emit 0x00
            _emit 0x00
            _emit 0xe8
            _emit 0xf9
            _emit 0xa4
            _emit 0x0d
            _emit 0x00
            _emit 0x89
            _emit 0x06
            _emit 0x83
            _emit 0xc6
            _emit 0x04
            _emit 0x81
            _emit 0xfe
            _emit 0xc8
            _emit 0xba
            _emit 0x67
            _emit 0x00
            _emit 0x7c
            _emit 0xdd
            _emit 0x8b
            _emit 0x87
            _emit 0x0c
            _emit 0x0e
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0xd8
            _emit 0x8b
            _emit 0x48
            _emit 0x08
            _emit 0x85
            _emit 0xc9
            _emit 0x74
            _emit 0x1b
            _emit 0x8b
            _emit 0x31
            _emit 0x57
            _emit 0xba
            _emit 0x10
            _emit 0x5e
            _emit 0x43
            _emit 0x00
            _emit 0xe8
            _emit 0x80
            _emit 0xcd
            _emit 0xff
            _emit 0xff
            _emit 0x85
            _emit 0xc0
            _emit 0x0f
            _emit 0x85
            _emit 0x70
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x85
            _emit 0xf6
            _emit 0x8b
            _emit 0xce
            _emit 0x75
            _emit 0xe5
            _emit 0x8b
            _emit 0x43
            _emit 0x60
            _emit 0x85
            _emit 0xc0
            _emit 0x0f
            _emit 0x84
            _emit 0x5f
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0x40
            _emit 0x08
            _emit 0x85
            _emit 0xc0
            _emit 0x0f
            _emit 0x84
            _emit 0x54
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0x48
            _emit 0x34
            _emit 0x85
            _emit 0xc9
            _emit 0x0f
            _emit 0x84
            _emit 0x49
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x33
            _emit 0xc9
            _emit 0x33
            _emit 0xd2
            _emit 0x8a
            _emit 0x48
            _emit 0x20
            _emit 0xb8
            _emit 0xa0
            _emit 0xba
            _emit 0x67
            _emit 0x00
            _emit 0x39
            _emit 0x08
            _emit 0x74
            _emit 0x0c
            _emit 0x83
            _emit 0xc0
            _emit 0x04
            _emit 0x3d
            _emit 0xc8
            _emit 0xba
            _emit 0x67
            _emit 0x00
            _emit 0x7c
            _emit 0xf2
            _emit 0xeb
            _emit 0x05
            _emit 0xba
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x85
            _emit 0xd2
            _emit 0x0f
            _emit 0x84
            _emit 0x20
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x6a
            _emit 0x00
            _emit 0x8b
            _emit 0xd3
            _emit 0x8b
            _emit 0xcf
            _emit 0xe8
            _emit 0x9d
            _emit 0xa2
            _emit 0xff
            _emit 0xff
            _emit 0x8b
            _emit 0xf0
            _emit 0x85
            _emit 0xf6
            _emit 0x0f
            _emit 0x84
            _emit 0x0b
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0x47
            _emit 0x08
            _emit 0x8d
            _emit 0x4c
            _emit 0x24
            _emit 0x20
            _emit 0x8b
            _emit 0x10
            _emit 0x83
            _emit 0xc0
            _emit 0x14
            _emit 0x83
            _emit 0xc2
            _emit 0x2c
            _emit 0x52
            _emit 0x50
            _emit 0x51
            _emit 0xe8
            _emit 0xcc
            _emit 0xa3
            _emit 0x0f
            _emit 0x00
            _emit 0x8b
            _emit 0x06
            _emit 0x83
            _emit 0xc4
            _emit 0x0c
            _emit 0x83
            _emit 0xc0
            _emit 0x2c
            _emit 0x8d
            _emit 0x4e
            _emit 0x14
            _emit 0x50
            _emit 0x8d
            _emit 0x54
            _emit 0x24
            _emit 0x18
            _emit 0x51
            _emit 0x52
            _emit 0xe8
            _emit 0xb5
            _emit 0xa3
            _emit 0x0f
            _emit 0x00
            _emit 0xd9
            _emit 0x44
            _emit 0x24
            _emit 0x24
            _emit 0xd9
            _emit 0x44
            _emit 0x24
            _emit 0x20
            _emit 0xd8
            _emit 0x64
            _emit 0x24
            _emit 0x2c
            _emit 0xd9
            _emit 0xc9
            _emit 0xd8
            _emit 0x64
            _emit 0x24
            _emit 0x30
            _emit 0xd9
            _emit 0x44
            _emit 0x24
            _emit 0x28
            _emit 0xd8
            _emit 0x64
            _emit 0x24
            _emit 0x34
            _emit 0x83
            _emit 0xc4
            _emit 0x0c
            _emit 0xd9
            _emit 0xc2
            _emit 0xd9
            _emit 0xc2
            _emit 0xd9
            _emit 0xc9
            _emit 0xd8
            _emit 0xcc
            _emit 0xd9
            _emit 0xc9
            _emit 0xd8
            _emit 0xcb
            _emit 0xd9
            _emit 0xc2
            _emit 0xd8
            _emit 0xcb
            _emit 0xd9
            _emit 0xc9
            _emit 0xde
            _emit 0xc2
            _emit 0xde
            _emit 0xc1
            _emit 0xd9
            _emit 0xfa
            _emit 0xd8
            _emit 0x15
            _emit 0x5c
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xdf
            _emit 0xe0
            _emit 0xf6
            _emit 0xc4
            _emit 0x41
            _emit 0x75
            _emit 0x14
            _emit 0xdc
            _emit 0x3d
            _emit 0x60
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0xc0
            _emit 0xd9
            _emit 0xc1
            _emit 0xd9
            _emit 0xc9
            _emit 0xde
            _emit 0xcd
            _emit 0xde
            _emit 0xcb
            _emit 0xde
            _emit 0xc9
            _emit 0xeb
            _emit 0x1a
            _emit 0xdd
            _emit 0xd8
            _emit 0xdd
            _emit 0xd8
            _emit 0xdd
            _emit 0xd8
            _emit 0xdd
            _emit 0xd8
            _emit 0xd9
            _emit 0x05
            _emit 0x54
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0x05
            _emit 0x40
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0x05
            _emit 0x40
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0xc0
            _emit 0xd9
            _emit 0xcb
            _emit 0xd8
            _emit 0x0d
            _emit 0xc0
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0xca
            _emit 0xd8
            _emit 0x0d
            _emit 0xc0
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0xcb
            _emit 0xd8
            _emit 0x0d
            _emit 0xc0
            _emit 0x9a
            _emit 0x58
            _emit 0x00
            _emit 0xd9
            _emit 0xca
            _emit 0xd8
            _emit 0x46
            _emit 0x68
            _emit 0xd9
            _emit 0xcb
            _emit 0xd8
            _emit 0x46
            _emit 0x6c
            _emit 0xd9
            _emit 0xca
            _emit 0xd8
            _emit 0x46
            _emit 0x70
            _emit 0xd9
            _emit 0xc3
            _emit 0xd9
            _emit 0xcb
            _emit 0xd9
            _emit 0x54
            _emit 0x24
            _emit 0x0c
            _emit 0xd9
            _emit 0xc9
            _emit 0xd9
            _emit 0x54
            _emit 0x24
            _emit 0x10
            _emit 0xd9
            _emit 0xcb
            _emit 0xd9
            _emit 0x5e
            _emit 0x68
            _emit 0xd9
            _emit 0x5e
            _emit 0x6c
            _emit 0xd9
            _emit 0xc9
            _emit 0xd9
            _emit 0x5e
            _emit 0x70
            _emit 0x8b
            _emit 0x47
            _emit 0x08
            _emit 0xdd
            _emit 0xd8
            _emit 0xd9
            _emit 0x40
            _emit 0x68
            _emit 0xd8
            _emit 0xc1
            _emit 0xd9
            _emit 0x5e
            _emit 0x68
            _emit 0x8b
            _emit 0x4f
            _emit 0x08
            _emit 0xdd
            _emit 0xd8
            _emit 0xd9
            _emit 0x41
            _emit 0x6c
            _emit 0xd8
            _emit 0x44
            _emit 0x24
            _emit 0x0c
            _emit 0xd9
            _emit 0x5e
            _emit 0x6c
            _emit 0x8b
            _emit 0x57
            _emit 0x08
            _emit 0xd9
            _emit 0x42
            _emit 0x70
            _emit 0xd8
            _emit 0x44
            _emit 0x24
            _emit 0x10
            _emit 0xd9
            _emit 0x5e
            _emit 0x70
            _emit 0x5f
            _emit 0x5e
            _emit 0x5b
            _emit 0x83
            _emit 0xc4
            _emit 0x20
            _emit 0xc3
            _emit 0x90
    }
}
