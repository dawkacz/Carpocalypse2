/* Original assembly of PDAnyKeyDown. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00482a00
int C2_NAKED C2_HOOK_FASTCALL PDAnyKeyDown(void) {
    __asm {
            push ebx
            push ebp
            push esi
            push edi
            call PDGetTotalTime
            mov edx, dword ptr [gLast_poll_keys]
            xor ebp, ebp
            sub eax, edx
            cmp eax, 0x1f4
            jbe L00482cfb
            mov ecx, 0x97
            xor eax, eax
            mov edi, offset gKey_array
            or ebx, 0xffffffff
            rep stosd
            mov ecx, 8
            mov eax, ebx
            mov edi, offset gJoy_array
            rep stosd
            mov ecx, dword ptr [gKey_poll_counter]
            xor eax, eax
    L00482a45:
            cmp dword ptr [eax + gKey_array], ecx
            jle L00482a60
            cmp eax, 0x23c
            mov dword ptr [eax + gKey_array], ebp
            jle L00482a60
            mov dword ptr [eax + gMatchData_0074b384], ebx
    L00482a60:
            add eax, 4
            cmp eax, 0x25c
            jl L00482a45
            mov edx, 1
            mov ecx, offset gKey_array
            mov dword ptr [gKey_poll_counter], edx
            call PDSetKeyArray
            mov esi, dword ptr [gKey_poll_counter]
            mov ecx, 0x2c
            xor eax, eax
            mov edi, offset gKey_array+0x1ac
            rep stosd
            call PDReadJoysticks
            mov ecx, 8
            mov eax, ebx
            mov edi, offset gJoy_array
            rep stosd
            mov ecx, 0x24
            xor eax, eax
            mov edi, offset gKey_array+0x1ac
            rep stosd
            cmp dword ptr [gINT_006621e4], ebp
            jne L00482ac4
            cmp dword ptr [gINT_006621e8], ebp
            je L00482b00
    L00482ac4:
            call PDGetJoy1Button1
            test eax, eax
            je L00482ad3
            mov dword ptr [gKey_array+0x1ac], esi
    L00482ad3:
            call PDGetJoy1Button2
            test eax, eax
            je L00482ae2
            mov dword ptr [gKey_array+0x1b0], esi
    L00482ae2:
            call PDGetJoy1Button3
            test eax, eax
            je L00482af1
            mov dword ptr [gKey_array+0x1b4], esi
    L00482af1:
            call PDGetJoy1Button4
            test eax, eax
            je L00482b00
            mov dword ptr [gKey_array+0x1b8], esi
    L00482b00:
            cmp dword ptr [gINT_006621ec], ebp
            jne L00482b10
            cmp dword ptr [gINT_006621f0], ebp
            je L00482b4c
    L00482b10:
            call PDGetJoy2Button1
            test eax, eax
            je L00482b1f
            mov dword ptr [gKey_array+0x22c], esi
    L00482b1f:
            call PDGetJoy2Button2
            test eax, eax
            je L00482b2e
            mov dword ptr [gKey_array+0x230], esi
    L00482b2e:
            call PDGetJoy2Button3
            test eax, eax
            je L00482b3d
            mov dword ptr [gKey_array+0x234], esi
    L00482b3d:
            call PDGetJoy2Button4
            test eax, eax
            je L00482b4c
            mov dword ptr [gKey_array+0x238], esi
    L00482b4c:
            mov eax, dword ptr [gINT_006621e4]
            mov edi, 0x4000
            cmp eax, ebp
            mov ebx, 0xc000
            je L00482bb7
            call PDGetJoy1X
            cmp eax, -1
            je L00482bb2
            cmp eax, 0x8000
            jge L00482b93
            cmp eax, edi
            jge L00482b82
            cmp dword ptr [gJoy1_x], edi
            jl L00482b82
            mov dword ptr [gKey_array+0x23c], esi
    L00482b82:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array], ecx
            jmp L00482bb2
    L00482b93:
            cmp eax, ebx
            jle L00482ba5
            cmp dword ptr [gJoy1_x], ebx
            jg L00482ba5
            mov dword ptr [gKey_array+0x240], esi
    L00482ba5:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x4], edx
    L00482bb2:
            mov dword ptr [gJoy1_x], eax
    L00482bb7:
            cmp dword ptr [gINT_006621e8], ebp
            je L00482c17
            call PDGetJoy1Y
            cmp eax, -1
            je L00482c12
            cmp eax, 0x8000
            jge L00482bf3
            cmp eax, edi
            jge L00482be2
            cmp dword ptr [gJoy1_y], edi
            jl L00482be2
            mov dword ptr [gKey_array+0x244], esi
    L00482be2:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x8], ecx
            jmp L00482c12
    L00482bf3:
            cmp eax, ebx
            jle L00482c05
            cmp dword ptr [gJoy1_y], ebx
            jg L00482c05
            mov dword ptr [gKey_array+0x248], esi
    L00482c05:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0xc], edx
    L00482c12:
            mov dword ptr [gJoy1_y], eax
    L00482c17:
            cmp dword ptr [gINT_006621ec], ebp
            je L00482c77
            call PDGetJoy2X
            cmp eax, -1
            je L00482c72
            cmp eax, 0x8000
            jge L00482c53
            cmp eax, edi
            jge L00482c42
            cmp dword ptr [gJoy2_x], edi
            jl L00482c42
            mov dword ptr [gKey_array+0x24c], esi
    L00482c42:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x10], ecx
            jmp L00482c72
    L00482c53:
            cmp eax, ebx
            jle L00482c65
            cmp dword ptr [gJoy2_x], ebx
            jg L00482c65
            mov dword ptr [gKey_array+0x250], esi
    L00482c65:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x14], edx
    L00482c72:
            mov dword ptr [gJoy2_x], eax
    L00482c77:
            cmp dword ptr [gINT_006621f0], ebp
            je L00482ce7
            call PDGetJoy2Y
            cmp eax, -1
            je L00482ce2
            cmp eax, 0x8000
            jge L00482cb3
            cmp eax, edi
            jge L00482ca2
            cmp dword ptr [gJoy2_y], edi
            jl L00482ca2
            mov dword ptr [gKey_array+0x254], esi
    L00482ca2:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x18], ecx
            jmp L00482ce2
    L00482cb3:
            mov edx, dword ptr [gJoystick_deadzone]
            add edx, 0x8000
            cmp eax, edx
            jle L00482ce2
            cmp eax, ebx
            jle L00482cd5
            cmp dword ptr [gJoy2_y], ebx
            jg L00482cd5
            mov dword ptr [gKey_array+0x258], esi
    L00482cd5:
            lea ecx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x1c], ecx
    L00482ce2:
            mov dword ptr [gJoy2_y], eax
    L00482ce7:
            mov ecx, offset gKey_array
            call PDSetKeysFromJoystick
            call PDGetTotalTime
            mov dword ptr [gLast_poll_keys], eax
    L00482cfb:
            mov edi, 0x8e
            mov esi, offset gKey_array+0x238
    L00482d05:
            cmp dword ptr [esi], ebp
            je L00482d2e
            cmp esi, offset gKey_array+0x10
            je L00482d2e
            cmp dword ptr [gEdge_trigger_mode], ebp
            je L00482d56
            xor edx, edx
            mov ecx, edi
            call EdgeTriggeryKey
            cmp eax, 3
            ja L00482d2e
            jmp dword ptr [eax*4 + 0x482d60]
    L00482d2e:
            sub esi, 4
            dec edi
            cmp esi, offset gKey_array
            jge L00482d05
            cmp dword ptr [gEdge_trigger_mode], ebp
            je L00482d4e
            mov edx, 1
            xor ecx, ecx
            call EdgeTriggeryKey
    L00482d4e:
            or eax, 0xffffffff
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
    L00482d56:
            mov eax, edi
            pop edi
            pop esi
            pop ebp
            pop ebx
            ret
            lea ecx, [ecx]
            _emit 0x4e
            _emit 0x2d
            _emit 0x48
            _emit 0x00
            _emit 0x56
            _emit 0x2d
            _emit 0x48
            _emit 0x00
            _emit 0x4e
            _emit 0x2d
            _emit 0x48
            _emit 0x00
            _emit 0x56
            _emit 0x2d
            _emit 0x48
            _emit 0x00
    }
}
