/* Original assembly of KeyBegin. win32_dinput.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x0051ba10
void C2_NAKED C2_HOOK_FASTCALL KeyBegin(void) {
    __asm {
            push esi
            push edi
            mov ecx, 0x97
            xor eax, eax
            mov edi, offset gASCII_table
            mov esi, offset gASCII_table
            rep stosd
            mov ecx, 0x97
            mov edi, offset gASCII_shift_table
            rep stosd
            mov eax, 0xd
            mov ecx, 0x97
            mov edi, offset gASCII_shift_table
            mov dword ptr [gASCII_table+0x2c], 0x30
            mov dword ptr [gASCII_table+0x30], 0x31
            mov dword ptr [gASCII_table+0x34], 0x32
            mov dword ptr [gASCII_table+0x38], 0x33
            mov dword ptr [gASCII_table+0x3c], 0x34
            mov dword ptr [gASCII_table+0x40], 0x35
            mov dword ptr [gASCII_table+0x44], 0x36
            mov dword ptr [gASCII_table+0x48], 0x37
            mov dword ptr [gASCII_table+0x4c], 0x38
            mov dword ptr [gASCII_table+0x50], 0x39
            mov dword ptr [gASCII_table+0x54], 0x61
            mov dword ptr [gASCII_table+0x58], 0x62
            mov dword ptr [gASCII_table+0x5c], 0x63
            mov dword ptr [gASCII_table+0x60], 0x64
            mov dword ptr [gASCII_table+0x64], 0x65
            mov dword ptr [gASCII_table+0x68], 0x66
            mov dword ptr [gASCII_table+0x6c], 0x67
            mov dword ptr [gASCII_table+0x70], 0x68
            mov dword ptr [gASCII_table+0x74], 0x69
            mov dword ptr [gASCII_table+0x78], 0x6a
            mov dword ptr [gASCII_table+0x7c], 0x6b
            mov dword ptr [gASCII_table+0x80], 0x6c
            mov dword ptr [gASCII_table+0x84], 0x6d
            mov dword ptr [gASCII_table+0x88], 0x6e
            mov dword ptr [gASCII_table+0x8c], 0x6f
            mov dword ptr [gASCII_table+0x90], 0x70
            mov dword ptr [gASCII_table+0x94], 0x71
            mov dword ptr [gASCII_table+0x98], 0x72
            mov dword ptr [gASCII_table+0x9c], 0x73
            mov dword ptr [gASCII_table+0xa0], 0x74
            mov dword ptr [gASCII_table+0xa4], 0x75
            mov dword ptr [gASCII_table+0xa8], 0x76
            mov dword ptr [gASCII_table+0xac], 0x77
            mov dword ptr [gASCII_table+0xb0], 0x78
            mov dword ptr [gASCII_table+0xb4], 0x79
            mov dword ptr [gASCII_table+0xb8], 0x7a
            mov dword ptr [gASCII_table+0xc0], 0x2d
            mov dword ptr [gASCII_table+0xc4], 0x3d
            mov dword ptr [gASCII_table+0xc8], 0x7f
            mov dword ptr [gASCII_table+0xcc], eax
            mov dword ptr [gASCII_table+0xd0], eax
            mov dword ptr [gASCII_table+0xd4], 9
            mov dword ptr [gASCII_table+0xe8], 0x2e
            mov dword ptr [gASCII_table+0xec], 0x2c
            mov dword ptr [gASCII_table+0xfc], 0x1b
            mov dword ptr [gASCII_table+0x1a8], 0x20
            rep movsd
            mov edi, 0x52
            mov esi, 0x53
            mov dword ptr [gASCII_shift_table+0x54], 0x41
            mov dword ptr [gASCII_shift_table+0x58], 0x42
            mov dword ptr [gASCII_shift_table+0x5c], 0x43
            mov dword ptr [gASCII_shift_table+0x60], 0x44
            mov dword ptr [gASCII_shift_table+0x64], 0x45
            mov dword ptr [gASCII_shift_table+0x68], 0x46
            mov dword ptr [gASCII_shift_table+0x6c], 0x47
            mov dword ptr [gASCII_shift_table+0x70], 0x48
            mov dword ptr [gASCII_shift_table+0x74], 0x49
            mov dword ptr [gASCII_shift_table+0x7c], 0x4b
            mov dword ptr [gASCII_shift_table+0x80], 0x4c
            mov dword ptr [gASCII_shift_table+0x84], 0x4d
            mov dword ptr [gASCII_shift_table+0x88], 0x4e
            mov dword ptr [gASCII_shift_table+0x8c], 0x4f
            mov dword ptr [gASCII_shift_table+0x90], 0x50
            mov dword ptr [gASCII_shift_table+0x94], 0x51
            mov dword ptr [gASCII_shift_table+0x98], edi
            mov dword ptr [gASCII_shift_table+0x9c], esi
            mov dword ptr [gASCII_shift_table+0xa0], 0x54
            mov edx, 0x57
            mov ecx, 0x58
            mov dword ptr [gASCII_shift_table+0xa4], 0x55
            mov dword ptr [gASCII_shift_table+0xa8], 0x56
            mov dword ptr [gASCII_shift_table+0xac], edx
            mov dword ptr [gASCII_shift_table+0xb0], ecx
            mov dword ptr [gASCII_shift_table+0xb4], 0x59
            mov dword ptr [gASCII_shift_table+0xb8], 0x5a
            mov dword ptr [gScan_code+0x5c], 0xb
            mov dword ptr [gScan_code+0x60], 2
            mov dword ptr [gScan_code+0x64], 3
            mov dword ptr [gScan_code+0x68], 4
            mov dword ptr [gScan_code+0x6c], 5
            mov dword ptr [gScan_code+0x70], 6
            mov dword ptr [gScan_code+0x74], 7
            mov dword ptr [gScan_code+0x78], 8
            mov dword ptr [gScan_code+0x7c], 9
            mov dword ptr [gScan_code+0x80], 0xa
            mov dword ptr [gScan_code+0x84], 0x1e
            mov dword ptr [gScan_code+0x88], 0x30
            mov dword ptr [gScan_code+0x8c], 0x2e
            mov dword ptr [gScan_code+0x90], 0x20
            mov dword ptr [gScan_code+0x94], 0x12
            mov dword ptr [gScan_code+0x98], 0x21
            mov dword ptr [gScan_code+0x9c], 0x22
            mov dword ptr [gScan_code+0xa0], 0x23
            mov dword ptr [gScan_code+0xa4], 0x17
            mov dword ptr [gScan_code+0xa8], 0x24
            mov dword ptr [gScan_code+0xac], 0x25
            mov dword ptr [gScan_code+0xb0], 0x26
            mov dword ptr [gScan_code+0xb4], 0x32
            mov dword ptr [gScan_code+0xb8], 0x31
            mov dword ptr [gScan_code+0xbc], 0x18
            mov dword ptr [gScan_code+0xc0], 0x19
            mov dword ptr [gScan_code+0xc4], 0x10
            mov dword ptr [gScan_code+0xc8], 0x13
            mov dword ptr [gScan_code+0xcc], 0x1f
            mov dword ptr [gScan_code+0xd0], 0x14
            mov dword ptr [gScan_code+0xd4], 0x16
            mov dword ptr [gScan_code+0xd8], 0x2f
            mov dword ptr [gScan_code+0xdc], 0x11
            mov dword ptr [gScan_code+0xe0], 0x2d
            mov dword ptr [gScan_code+0xe4], 0x15
            mov dword ptr [gScan_code+0xe8], 0x2c
            mov dword ptr [gScan_code+0xec], 0x29
            mov dword ptr [gScan_code+0xf0], 0xc
            mov dword ptr [gScan_code+0xf4], eax
            mov dword ptr [gScan_code+0xf8], 0xe
            mov dword ptr [gScan_code+0xfc], 0x1c
            mov dword ptr [gScan_code+0x100], 0x9c
            mov dword ptr [gScan_code+0x40], 0x3a
            mov dword ptr [gScan_code+0x104], 0xf
            mov dword ptr [gScan_code+0x108], 0x35
            mov dword ptr [gScan_code+0x10c], 0x2b
            mov dword ptr [gScan_code+0x110], 0x27
            mov dword ptr [gScan_code+0x114], 0x28
            mov dword ptr [gScan_code+0x118], 0x34
            mov dword ptr [gScan_code+0x11c], 0x33
            mov dword ptr [gScan_code+0x120], 0x1a
            mov dword ptr [gScan_code+0x124], 0x1b
            mov dword ptr [gScan_code+0x12c], 1
            mov dword ptr [gScan_code+0x130], 0xd2
            mov dword ptr [gScan_code+0x134], 0xd3
            mov dword ptr [gScan_code+0x138], 0xc7
            mov dword ptr [gScan_code+0x13c], 0xcf
            mov dword ptr [gScan_code+0x140], 0xc9
            mov dword ptr [gScan_code+0x144], 0xd1
            mov dword ptr [gScan_code+0x148], 0xcb
            mov dword ptr [gScan_code+0x14c], 0xcd
            mov dword ptr [gScan_code+0x150], 0xc8
            mov dword ptr [gScan_code+0x154], 0xd0
            mov dword ptr [gScan_code+0x158], 0x45
            mov dword ptr [gScan_code+0x15c], 0xb5
            mov dword ptr [gScan_code+0x160], 0x37
            mov dword ptr [gScan_code+0x164], 0x4a
            mov dword ptr [gScan_code+0x168], 0x4e
            mov dword ptr [gScan_code+0x16c], esi
            mov dword ptr [gScan_code+0x174], edi
            mov dword ptr [gScan_code+0x178], 0x4f
            mov dword ptr [gScan_code+0x17c], 0x50
            mov dword ptr [gScan_code+0x180], 0x51
            xor eax, eax
            pop edi
            mov dword ptr [gScan_code+0x170], eax
            mov dword ptr [gScan_code+0x128], eax
            mov eax, 0xff
            mov dword ptr [gScan_code+0x184], 0x4b
            mov dword ptr [gScan_code+0x188], 0x4c
            mov dword ptr [gScan_code+0x18c], 0x4d
            mov dword ptr [gScan_code+0x190], 0x47
            mov dword ptr [gScan_code+0x194], 0x48
            mov dword ptr [gScan_code+0x198], 0x49
            mov dword ptr [gScan_code+0x19c], 0x3b
            mov dword ptr [gScan_code+0x1a0], 0x3c
            mov dword ptr [gScan_code+0x1a4], 0x3d
            mov dword ptr [gScan_code+0x1a8], 0x3e
            mov dword ptr [gScan_code+0x1ac], 0x3f
            mov dword ptr [gScan_code+0x1b0], 0x40
            mov dword ptr [gScan_code+0x1b4], 0x41
            mov dword ptr [gScan_code+0x1b8], 0x42
            mov dword ptr [gScan_code+0x1bc], 0x43
            mov dword ptr [gScan_code+0x1c0], 0x44
            mov dword ptr [gScan_code+0x1c4], edx
            mov dword ptr [gScan_code+0x1c8], ecx
            mov dword ptr [gScan_code+0x1cc], 0xb7
            mov dword ptr [gScan_code+0x1d0], 0x46
            mov dword ptr [gScan_code+0x1d8], 0x39
            mov dword ptr [gScan_code+0x44], 0x36
            mov dword ptr [gScan_code+0x48], 0xb8
            mov dword ptr [gScan_code+0x4c], 0x9d
            mov dword ptr [gScan_code+0x50], 0x2a
            mov dword ptr [gScan_code+0x54], 0x38
            mov dword ptr [gScan_code+0x58], 0x1d
            mov dword ptr [gScan_code+0x3c], eax
            mov dword ptr [gScan_code+0x1d4], eax
            mov dword ptr [gScan_code+0x30], eax
            mov dword ptr [gScan_code+0x34], eax
            mov dword ptr [gScan_code+0x38], eax
            pop esi
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
}
