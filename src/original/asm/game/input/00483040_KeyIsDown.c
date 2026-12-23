/* Original assembly of KeyIsDown. input.c includes this file in place of the C body when C2_USE_ASM is set
 * (the exact build); it is not compiled on its own. */
// FUNCTION: CARMA2_HW 0x00483040
int C2_NAKED C2_HOOK_FASTCALL KeyIsDown(int pKey_index) {
    __asm {
            push ecx
            push ebx
            push ebp
            push esi
            mov esi, ecx
            push edi
            mov dword ptr [esp + 0x10], esi
            call PDGetTotalTime
            mov edx, dword ptr [gLast_poll_keys]
            xor ebp, ebp
            sub eax, edx
            cmp eax, 0x1f4
            jbe L00483346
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
    L0048308c:
            cmp dword ptr [eax + gKey_array], ecx
            jle L004830a7
            cmp eax, 0x23c
            mov dword ptr [eax + gKey_array], ebp
            jle L004830a7
            mov dword ptr [eax + gMatchData_0074b384], ebx
    L004830a7:
            add eax, 4
            cmp eax, 0x25c
            jl L0048308c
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
            jne L0048310b
            cmp dword ptr [gINT_006621e8], ebp
            je L00483147
    L0048310b:
            call PDGetJoy1Button1
            test eax, eax
            je L0048311a
            mov dword ptr [gKey_array+0x1ac], esi
    L0048311a:
            call PDGetJoy1Button2
            test eax, eax
            je L00483129
            mov dword ptr [gKey_array+0x1b0], esi
    L00483129:
            call PDGetJoy1Button3
            test eax, eax
            je L00483138
            mov dword ptr [gKey_array+0x1b4], esi
    L00483138:
            call PDGetJoy1Button4
            test eax, eax
            je L00483147
            mov dword ptr [gKey_array+0x1b8], esi
    L00483147:
            cmp dword ptr [gINT_006621ec], ebp
            jne L00483157
            cmp dword ptr [gINT_006621f0], ebp
            je L00483193
    L00483157:
            call PDGetJoy2Button1
            test eax, eax
            je L00483166
            mov dword ptr [gKey_array+0x22c], esi
    L00483166:
            call PDGetJoy2Button2
            test eax, eax
            je L00483175
            mov dword ptr [gKey_array+0x230], esi
    L00483175:
            call PDGetJoy2Button3
            test eax, eax
            je L00483184
            mov dword ptr [gKey_array+0x234], esi
    L00483184:
            call PDGetJoy2Button4
            test eax, eax
            je L00483193
            mov dword ptr [gKey_array+0x238], esi
    L00483193:
            mov eax, dword ptr [gINT_006621e4]
            mov edi, 0x4000
            cmp eax, ebp
            mov ebx, 0xc000
            je L004831fe
            call PDGetJoy1X
            cmp eax, -1
            je L004831f9
            cmp eax, 0x8000
            jge L004831da
            cmp eax, edi
            jge L004831c9
            cmp dword ptr [gJoy1_x], edi
            jl L004831c9
            mov dword ptr [gKey_array+0x23c], esi
    L004831c9:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array], ecx
            jmp L004831f9
    L004831da:
            cmp eax, ebx
            jle L004831ec
            cmp dword ptr [gJoy1_x], ebx
            jg L004831ec
            mov dword ptr [gKey_array+0x240], esi
    L004831ec:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x4], edx
    L004831f9:
            mov dword ptr [gJoy1_x], eax
    L004831fe:
            cmp dword ptr [gINT_006621e8], ebp
            je L0048325e
            call PDGetJoy1Y
            cmp eax, -1
            je L00483259
            cmp eax, 0x8000
            jge L0048323a
            cmp eax, edi
            jge L00483229
            cmp dword ptr [gJoy1_y], edi
            jl L00483229
            mov dword ptr [gKey_array+0x244], esi
    L00483229:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x8], ecx
            jmp L00483259
    L0048323a:
            cmp eax, ebx
            jle L0048324c
            cmp dword ptr [gJoy1_y], ebx
            jg L0048324c
            mov dword ptr [gKey_array+0x248], esi
    L0048324c:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0xc], edx
    L00483259:
            mov dword ptr [gJoy1_y], eax
    L0048325e:
            cmp dword ptr [gINT_006621ec], ebp
            je L004832be
            call PDGetJoy2X
            cmp eax, -1
            je L004832b9
            cmp eax, 0x8000
            jge L0048329a
            cmp eax, edi
            jge L00483289
            cmp dword ptr [gJoy2_x], edi
            jl L00483289
            mov dword ptr [gKey_array+0x24c], esi
    L00483289:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x10], ecx
            jmp L004832b9
    L0048329a:
            cmp eax, ebx
            jle L004832ac
            cmp dword ptr [gJoy2_x], ebx
            jg L004832ac
            mov dword ptr [gKey_array+0x250], esi
    L004832ac:
            lea edx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x14], edx
    L004832b9:
            mov dword ptr [gJoy2_x], eax
    L004832be:
            cmp dword ptr [gINT_006621f0], ebp
            je L0048332e
            call PDGetJoy2Y
            cmp eax, -1
            je L00483329
            cmp eax, 0x8000
            jge L004832fa
            cmp eax, edi
            jge L004832e9
            cmp dword ptr [gJoy2_y], edi
            jl L004832e9
            mov dword ptr [gKey_array+0x254], esi
    L004832e9:
            mov ecx, 0x8000
            sub ecx, eax
            shl ecx, 1
            mov dword ptr [gJoy_array+0x18], ecx
            jmp L00483329
    L004832fa:
            mov edx, dword ptr [gJoystick_deadzone]
            add edx, 0x8000
            cmp eax, edx
            jle L00483329
            cmp eax, ebx
            jle L0048331c
            cmp dword ptr [gJoy2_y], ebx
            jg L0048331c
            mov dword ptr [gKey_array+0x258], esi
    L0048331c:
            lea ecx, [eax + eax - 0x10000]
            mov dword ptr [gJoy_array+0x1c], ecx
    L00483329:
            mov dword ptr [gJoy2_y], eax
    L0048332e:
            mov ecx, offset gKey_array
            call PDSetKeysFromJoystick
            call PDGetTotalTime
            mov esi, dword ptr [esp + 0x10]
            mov dword ptr [gLast_poll_keys], eax
    L00483346:
            cmp esi, -2
            jne L00483356
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00483356:
            cmp esi, -1
            jne L00483388
            mov eax, offset gGo_ahead_keys
    L00483360:
            mov edx, dword ptr [eax]
            cmp dword ptr [edx*4 + gKey_array], ebp
            jne L0048337d
            add eax, 4
            cmp eax, offset gLast_key_down
            jb L00483360
            xor eax, eax
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L0048337d:
            mov eax, 1
            pop edi
            pop esi
            pop ebp
            pop ebx
            pop ecx
            ret
    L00483388:
            mov eax, dword ptr [esi*4 + gKey_mapping]
            pop edi
            pop esi
            pop ebp
            mov eax, dword ptr [eax*4 + gKey_array]
            pop ebx
            pop ecx
            ret
            nop
            nop
            nop
            nop
    }
}
