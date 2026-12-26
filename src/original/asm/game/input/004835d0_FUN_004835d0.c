/* Original assembly of FUN_004835d0. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x004835d0
void C2_NAKED C2_HOOK_FASTCALL FUN_004835d0(void) {
    __asm {
            sub esp, 0x30
            push esi
            push edi
    L004835d5:
            call CheckQuit
            call PDGetTotalTime
            sub eax, dword ptr [gLast_poll_keys]
            cmp eax, 0x1f4
            jbe L00483649
            mov ecx, 0x97
            xor eax, eax
            mov edi, offset gKey_array
            rep stosd
            mov ecx, 8
            or eax, 0xffffffff
            mov edi, offset gJoy_array
            rep stosd
            call CyclePollKeys
            mov edx, dword ptr [gKey_poll_counter]
            mov ecx, offset gKey_array
            inc edx
            mov dword ptr [gKey_poll_counter], edx
            call PDSetKeyArray
            mov edx, dword ptr [gKey_poll_counter]
            mov ecx, offset gKey_array
            call SetJoystickArrays
            mov ecx, offset gKey_array
            call PDSetKeysFromJoystick
            call PDGetTotalTime
            mov dword ptr [gLast_poll_keys], eax
    L00483649:
            mov edi, 0x8e
            mov esi, offset gKey_array+0x238
    L00483653:
            cmp dword ptr [esi], 0
            je L0048367e
            cmp esi, offset gKey_array+0x10
            je L0048367e
            mov eax, dword ptr [gEdge_trigger_mode]
            test eax, eax
            je L004836a2
            xor edx, edx
            mov ecx, edi
            call EdgeTriggeryKey
            cmp eax, 3
            ja L0048367e
            jmp dword ptr [eax*4 + 0x483950]
    L0048367e:
            sub esi, 4
            dec edi
            cmp esi, offset gKey_array
            jge L00483653
            mov eax, dword ptr [gEdge_trigger_mode]
            test eax, eax
            je L0048369f
            mov edx, 1
            xor ecx, ecx
            call EdgeTriggeryKey
    L0048369f:
            or edi, 0xffffffff
    L004836a2:
            cmp edi, -1
            je L004836b0
            cmp edi, 4
            jne L0048379f
    L004836b0:
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 0xc]
            lea ecx, [esp + 8]
            call GetMousePosition
            cmp esi, dword ptr [esp + 8]
            jne L00483702
            cmp edi, dword ptr [esp + 0xc]
            jne L00483702
            lea edx, [esp + 0x1c]
            lea ecx, [esp + 0x18]
            call PDGetMouseClickPosition
            test eax, eax
            je L00483702
            mov eax, dword ptr [esp + 8]
            mov ecx, dword ptr [esp + 0x18]
            cmp eax, ecx
            jne L00483702
            mov ecx, dword ptr [esp + 0xc]
            mov eax, dword ptr [esp + 0x1c]
            cmp ecx, eax
            je L0048379f
    L00483702:
            lea edx, [esp + 0x24]
            lea ecx, [esp + 0x20]
            call PDMouseButtons
            mov eax, dword ptr [esp + 0x20]
            test eax, eax
            jne L0048379f
            mov eax, dword ptr [esp + 0x24]
            test eax, eax
            jne L0048379f
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 0x14]
            lea ecx, [esp + 0x10]
            call GetMousePosition
            cmp esi, dword ptr [esp + 0x10]
            jne L00483771
            cmp edi, dword ptr [esp + 0x14]
            jne L00483771
            lea edx, [esp + 0x2c]
            lea ecx, [esp + 0x28]
            call PDGetMouseClickPosition
            test eax, eax
            je L00483771
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x28]
            cmp edx, eax
            jne L00483771
            mov eax, dword ptr [esp + 0x14]
            mov ecx, dword ptr [esp + 0x2c]
            cmp eax, ecx
            je L0048379f
    L00483771:
            lea edx, [esp + 0x34]
            lea ecx, [esp + 0x30]
            call PDMouseButtons
            mov eax, dword ptr [esp + 0x30]
            test eax, eax
            jne L00483792
            mov eax, dword ptr [esp + 0x34]
            test eax, eax
            je L004835d5
    L00483792:
            mov eax, 1
            test eax, eax
            je L004835d5
    L0048379f:
            call CheckQuit
    L004837a4:
            call CheckQuit
            call PDGetTotalTime
            sub eax, dword ptr [gLast_poll_keys]
            cmp eax, 0x1f4
            jbe L004837e2
            mov ecx, 0x97
            xor eax, eax
            mov edi, offset gKey_array
            rep stosd
            mov ecx, 8
            or eax, 0xffffffff
            mov edi, offset gJoy_array
            rep stosd
            call CyclePollKeys
            call PollKeys
    L004837e2:
            mov edi, 0x8e
            mov esi, offset gKey_array+0x238
    L004837ec:
            cmp dword ptr [esi], 0
            je L00483817
            cmp esi, offset gKey_array+0x10
            je L00483817
            mov eax, dword ptr [gEdge_trigger_mode]
            test eax, eax
            je L0048383b
            xor edx, edx
            mov ecx, edi
            call EdgeTriggeryKey
            cmp eax, 3
            ja L00483817
            jmp dword ptr [eax*4 + 0x483960]
    L00483817:
            sub esi, 4
            dec edi
            cmp esi, offset gKey_array
            jge L004837ec
            mov eax, dword ptr [gEdge_trigger_mode]
            test eax, eax
            je L00483838
            mov edx, 1
            xor ecx, ecx
            call EdgeTriggeryKey
    L00483838:
            or edi, 0xffffffff
    L0048383b:
            cmp edi, -1
            je L00483845
            cmp edi, 4
            jne L004838b4
    L00483845:
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 0x10]
            lea ecx, [esp + 0x14]
            call GetMousePosition
            cmp esi, dword ptr [esp + 0x14]
            jne L00483893
            cmp edi, dword ptr [esp + 0x10]
            jne L00483893
            lea edx, [esp + 0x30]
            lea ecx, [esp + 0x34]
            call PDGetMouseClickPosition
            test eax, eax
            je L00483893
            mov ecx, dword ptr [esp + 0x14]
            mov eax, dword ptr [esp + 0x34]
            cmp ecx, eax
            jne L00483893
            mov edx, dword ptr [esp + 0x10]
            mov eax, dword ptr [esp + 0x30]
            cmp edx, eax
            je L004838b4
    L00483893:
            lea edx, [esp + 0x28]
            lea ecx, [esp + 0x2c]
            call PDMouseButtons
            mov eax, dword ptr [esp + 0x2c]
            test eax, eax
            jne L004838b4
            mov eax, dword ptr [esp + 0x28]
            test eax, eax
            jne L004838b4
            xor eax, eax
            jmp L004838b9
    L004838b4:
            mov eax, 1
    L004838b9:
            test eax, eax
            jne L004837a4
            mov esi, dword ptr [gCurrent_mouse_position]
            mov edi, dword ptr [gCurrent_mouse_position + 4]
            lea edx, [esp + 8]
            lea ecx, [esp + 0xc]
            call GetMousePosition
            cmp esi, dword ptr [esp + 0xc]
            jne L00483916
            cmp edi, dword ptr [esp + 8]
            jne L00483916
            lea edx, [esp + 0x20]
            lea ecx, [esp + 0x24]
            call PDGetMouseClickPosition
            test eax, eax
            je L00483916
            mov eax, dword ptr [esp + 0xc]
            mov ecx, dword ptr [esp + 0x24]
            cmp eax, ecx
            jne L00483916
            mov ecx, dword ptr [esp + 8]
            mov eax, dword ptr [esp + 0x20]
            cmp ecx, eax
            jne L00483916
            mov eax, 2
            jmp L0048393c
    L00483916:
            lea edx, [esp + 0x18]
            lea ecx, [esp + 0x1c]
            call PDMouseButtons
            mov eax, dword ptr [esp + 0x1c]
            test eax, eax
            jne L00483937
            mov eax, dword ptr [esp + 0x18]
            test eax, eax
            jne L00483937
            xor eax, eax
            jmp L0048393c
    L00483937:
            mov eax, 1
    L0048393c:
            test eax, eax
            jne L004837a4
            call CheckQuit
            pop edi
            pop esi
            add esp, 0x30
            ret
            nop
            _emit 0x9f
            _emit 0x36
            _emit 0x48
            _emit 0x00
            _emit 0xa2
            _emit 0x36
            _emit 0x48
            _emit 0x00
            _emit 0x9f
            _emit 0x36
            _emit 0x48
            _emit 0x00
            _emit 0xa2
            _emit 0x36
            _emit 0x48
            _emit 0x00
            _emit 0x38
            _emit 0x38
            _emit 0x48
            _emit 0x00
            _emit 0x3b
            _emit 0x38
            _emit 0x48
            _emit 0x00
            _emit 0x38
            _emit 0x38
            _emit 0x48
            _emit 0x00
            _emit 0x3b
            _emit 0x38
            _emit 0x48
            _emit 0x00
            _emit 0x51
            _emit 0x53
            _emit 0x55
            _emit 0x56
            _emit 0x57
            _emit 0x89
            _emit 0x54
            _emit 0x24
            _emit 0x10
            _emit 0x8b
            _emit 0xf1
            _emit 0xe8
            _emit 0x90
            _emit 0x9a
            _emit 0x09
            _emit 0x00
            _emit 0x8b
            _emit 0x15
            _emit 0xc8
            _emit 0xc1
            _emit 0x68
            _emit 0x00
            _emit 0x83
            _emit 0xcd
            _emit 0xff
            _emit 0x2b
            _emit 0xc2
            _emit 0x33
            _emit 0xdb
            _emit 0x3d
            _emit 0xf4
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x0f
            _emit 0x86
            _emit 0x82
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0x97
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x33
            _emit 0xc0
            _emit 0xbf
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xf3
            _emit 0xab
            _emit 0xb9
            _emit 0x08
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0xc5
            _emit 0xbf
            _emit 0xc0
            _emit 0xb5
            _emit 0x74
            _emit 0x00
            _emit 0xf3
            _emit 0xab
            _emit 0x8b
            _emit 0x0d
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x33
            _emit 0xc0
            _emit 0x39
            _emit 0x88
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x7e
            _emit 0x13
            _emit 0x3d
            _emit 0x3c
            _emit 0x02
            _emit 0x00
            _emit 0x00
            _emit 0x89
            _emit 0x98
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x7e
            _emit 0x06
            _emit 0x89
            _emit 0xa8
            _emit 0x84
            _emit 0xb3
            _emit 0x74
            _emit 0x00
            _emit 0x83
            _emit 0xc0
            _emit 0x04
            _emit 0x3d
            _emit 0x5c
            _emit 0x02
            _emit 0x00
            _emit 0x00
            _emit 0x7c
            _emit 0xdb
            _emit 0xba
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x89
            _emit 0x15
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0xfa
            _emit 0x94
            _emit 0x09
            _emit 0x00
            _emit 0x8b
            _emit 0x15
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0x6a
            _emit 0xed
            _emit 0xff
            _emit 0xff
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0x50
            _emit 0x79
            _emit 0xfd
            _emit 0xff
            _emit 0xe8
            _emit 0xfb
            _emit 0x99
            _emit 0x09
            _emit 0x00
            _emit 0xa3
            _emit 0xc8
            _emit 0xc1
            _emit 0x68
            _emit 0x00
            _emit 0x83
            _emit 0xfe
            _emit 0xfe
            _emit 0x75
            _emit 0x07
            _emit 0xb8
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xeb
            _emit 0x37
            _emit 0x3b
            _emit 0xf5
            _emit 0x75
            _emit 0x25
            _emit 0xb8
            _emit 0x00
            _emit 0x72
            _emit 0x65
            _emit 0x00
            _emit 0x8b
            _emit 0x08
            _emit 0x39
            _emit 0x1c
            _emit 0x8d
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x75
            _emit 0x0e
            _emit 0x83
            _emit 0xc0
            _emit 0x04
            _emit 0x3d
            _emit 0x0c
            _emit 0x72
            _emit 0x65
            _emit 0x00
            _emit 0x72
            _emit 0xeb
            _emit 0x33
            _emit 0xc0
            _emit 0xeb
            _emit 0x15
            _emit 0xb8
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xeb
            _emit 0x0e
            _emit 0x8b
            _emit 0x14
            _emit 0xb5
            _emit 0xe0
            _emit 0xb5
            _emit 0x74
            _emit 0x00
            _emit 0x8b
            _emit 0x04
            _emit 0x95
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x3b
            _emit 0xc3
            _emit 0x0f
            _emit 0x85
            _emit 0x95
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0xe8
            _emit 0xa6
            _emit 0x99
            _emit 0x09
            _emit 0x00
            _emit 0x2b
            _emit 0x05
            _emit 0xc8
            _emit 0xc1
            _emit 0x68
            _emit 0x00
            _emit 0x3d
            _emit 0xf4
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x0f
            _emit 0x86
            _emit 0x82
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0x97
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x33
            _emit 0xc0
            _emit 0xbf
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xf3
            _emit 0xab
            _emit 0xb9
            _emit 0x08
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0xc5
            _emit 0xbf
            _emit 0xc0
            _emit 0xb5
            _emit 0x74
            _emit 0x00
            _emit 0xf3
            _emit 0xab
            _emit 0x8b
            _emit 0x0d
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x33
            _emit 0xc0
            _emit 0x39
            _emit 0x88
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x7e
            _emit 0x13
            _emit 0x3d
            _emit 0x3c
            _emit 0x02
            _emit 0x00
            _emit 0x00
            _emit 0x89
            _emit 0x98
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x7e
            _emit 0x06
            _emit 0x89
            _emit 0xa8
            _emit 0x84
            _emit 0xb3
            _emit 0x74
            _emit 0x00
            _emit 0x83
            _emit 0xc0
            _emit 0x04
            _emit 0x3d
            _emit 0x5c
            _emit 0x02
            _emit 0x00
            _emit 0x00
            _emit 0x7c
            _emit 0xdb
            _emit 0xba
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x89
            _emit 0x15
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0x17
            _emit 0x94
            _emit 0x09
            _emit 0x00
            _emit 0x8b
            _emit 0x15
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0x87
            _emit 0xec
            _emit 0xff
            _emit 0xff
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0x6d
            _emit 0x78
            _emit 0xfd
            _emit 0xff
            _emit 0xe8
            _emit 0x18
            _emit 0x99
            _emit 0x09
            _emit 0x00
            _emit 0xa3
            _emit 0xc8
            _emit 0xc1
            _emit 0x68
            _emit 0x00
            _emit 0xa1
            _emit 0xfc
            _emit 0xb5
            _emit 0x74
            _emit 0x00
            _emit 0x39
            _emit 0x1c
            _emit 0x85
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x0f
            _emit 0x84
            _emit 0xe3
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xe8
            _emit 0xfc
            _emit 0x98
            _emit 0x09
            _emit 0x00
            _emit 0x2b
            _emit 0x05
            _emit 0xc8
            _emit 0xc1
            _emit 0x68
            _emit 0x00
            _emit 0x3d
            _emit 0xf4
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x0f
            _emit 0x86
            _emit 0x82
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0x97
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x33
            _emit 0xc0
            _emit 0xbf
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xf3
            _emit 0xab
            _emit 0xb9
            _emit 0x08
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x8b
            _emit 0xc5
            _emit 0xbf
            _emit 0xc0
            _emit 0xb5
            _emit 0x74
            _emit 0x00
            _emit 0xf3
            _emit 0xab
            _emit 0x8b
            _emit 0x0d
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x33
            _emit 0xc0
            _emit 0x39
            _emit 0x88
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x7e
            _emit 0x13
            _emit 0x3d
            _emit 0x3c
            _emit 0x02
            _emit 0x00
            _emit 0x00
            _emit 0x89
            _emit 0x98
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x7e
            _emit 0x06
            _emit 0x89
            _emit 0xa8
            _emit 0x84
            _emit 0xb3
            _emit 0x74
            _emit 0x00
            _emit 0x83
            _emit 0xc0
            _emit 0x04
            _emit 0x3d
            _emit 0x5c
            _emit 0x02
            _emit 0x00
            _emit 0x00
            _emit 0x7c
            _emit 0xdb
            _emit 0xba
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x89
            _emit 0x15
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0x6d
            _emit 0x93
            _emit 0x09
            _emit 0x00
            _emit 0x8b
            _emit 0x15
            _emit 0xd4
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0xdd
            _emit 0xeb
            _emit 0xff
            _emit 0xff
            _emit 0xb9
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0xe8
            _emit 0xc3
            _emit 0x77
            _emit 0xfd
            _emit 0xff
            _emit 0xe8
            _emit 0x6e
            _emit 0x98
            _emit 0x09
            _emit 0x00
            _emit 0xa3
            _emit 0xc8
            _emit 0xc1
            _emit 0x68
            _emit 0x00
            _emit 0x8b
            _emit 0x44
            _emit 0x24
            _emit 0x10
            _emit 0x83
            _emit 0xf8
            _emit 0xfe
            _emit 0x75
            _emit 0x07
            _emit 0xb8
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xeb
            _emit 0x37
            _emit 0x3b
            _emit 0xc5
            _emit 0x75
            _emit 0x25
            _emit 0xb8
            _emit 0x00
            _emit 0x72
            _emit 0x65
            _emit 0x00
            _emit 0x8b
            _emit 0x08
            _emit 0x39
            _emit 0x1c
            _emit 0x8d
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x75
            _emit 0x0e
            _emit 0x83
            _emit 0xc0
            _emit 0x04
            _emit 0x3d
            _emit 0x0c
            _emit 0x72
            _emit 0x65
            _emit 0x00
            _emit 0x72
            _emit 0xeb
            _emit 0x33
            _emit 0xc0
            _emit 0xeb
            _emit 0x15
            _emit 0xb8
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0xeb
            _emit 0x0e
            _emit 0x8b
            _emit 0x14
            _emit 0x85
            _emit 0xe0
            _emit 0xb5
            _emit 0x74
            _emit 0x00
            _emit 0x8b
            _emit 0x04
            _emit 0x95
            _emit 0xe0
            _emit 0xbe
            _emit 0x68
            _emit 0x00
            _emit 0x3b
            _emit 0xc3
            _emit 0x75
            _emit 0x08
            _emit 0x33
            _emit 0xc0
            _emit 0x5f
            _emit 0x5e
            _emit 0x5d
            _emit 0x5b
            _emit 0x59
            _emit 0xc3
            _emit 0x5f
            _emit 0x5e
            _emit 0x5d
            _emit 0xb8
            _emit 0x01
            _emit 0x00
            _emit 0x00
            _emit 0x00
            _emit 0x5b
            _emit 0x59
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
